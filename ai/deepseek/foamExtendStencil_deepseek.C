#include "foamExtendStencil.H"
#include "oversetFringe.H"   // for fringe selection
#include "syncTools.H"
#include "Time.H"

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::foamExtendStencil::foamExtendStencil(const fvMesh& mesh)
:
    cellCellStencil(mesh),
    oversetPtr_(nullptr),
    valid_(false)
{
    // Read overset configuration from system/oversetDict (foam-extend style)
    // or reuse standard OpenFOAM overset settings.
    IOdictionary oversetDict
    (
        IOobject
        (
            "oversetDict",
            mesh.time().system(),
            mesh,
            IOobject::MUST_READ,
            IOobject::NO_WRITE
        )
    );

    // Create the ported oversetMesh object
    oversetPtr_.reset(new oversetMesh(mesh, oversetDict));
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void Foam::foamExtendStencil::buildStencil() const
{
    if (valid_) return;

    // Force the ported oversetMesh to compute hole cutting and donor search
    oversetPtr_->update();

    // Obtain the domain connectivity information from oversetPtr_
    const oversetMesh::DomainConnectivity& dc = oversetPtr_->domainConnectivity();

    // Map foam-extend cell types to OpenFOAM cellCellStencil types
    // foam-extend uses: HOLE, CALCULATED, INTERPOLATED (same names)
    cellTypes_.setSize(mesh_.nCells());
    forAll(dc.cellType(), cellI)
    {
        switch (dc.cellType()[cellI])
        {
            case oversetMesh::HOLE:
                cellTypes_[cellI] = cellCellStencil::HOLE;
                break;
            case oversetMesh::CALCULATED:
                cellTypes_[cellI] = cellCellStencil::CALCULATED;
                break;
            case oversetMesh::INTERPOLATED:
                cellTypes_[cellI] = cellCellStencil::INTERPOLATED;
                break;
        }
    }

    // Build donor lists (stencil) and weights from the foam-extend fringe data
    const oversetMesh::interpolationData& interp = oversetPtr_->interpolation();
    cellStencil_.setSize(interp.acceptorCells().size());
    cellWeights_.setSize(interp.acceptorCells().size());

    forAll(interp.acceptorCells(), accI)
    {
        label cellI = interp.acceptorCells()[accI];
        const oversetMesh::DonorList& donors = interp.donors(accI);

        labelList& stencil = cellStencil_[accI];
        scalarList& weights = cellWeights_[accI];
        stencil.setSize(donors.size());
        weights.setSize(donors.size());

        forAll(donors, dI)
        {
            stencil[dI] = donors[dI].cell();   // donor global cell index
            weights[dI] = donors[dI].weight();
        }
    }

    valid_ = true;
}

const Foam::labelListList& Foam::foamExtendStencil::cellStencil() const
{
    buildStencil();
    return cellStencil_;
}

const Foam::labelUList& Foam::foamExtendStencil::cellTypes() const
{
    buildStencil();
    return cellTypes_;
}

const Foam::scalarListList& Foam::foamExtendStencil::cellInterpolationWeights() const
{
    buildStencil();
    return cellWeights_;
}

bool Foam::foamExtendStencil::update()
{
    // Invalidate cache; next call to cellStencil() will rebuild
    valid_ = false;

    // Optionally call oversetMesh::update() to recompute OGA
    oversetPtr_->update();

    return true;
}

Foam::wordHashSet Foam::foamExtendStencil::nonInterpolatedFields() const
{
    wordHashSet exclude;
    // Do not interpolate fields that are internal to the overset algorithm
    exclude.insert("cellMask");
    exclude.insert("interpolatedCells");
    exclude.insert("zoneID");
    return exclude;
}

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// Add to runtime selection table
namespace Foam
{
    defineTypeNameAndDebug(foamExtendStencil, 0);
    addToRunTimeSelectionTable(cellCellStencil, foamExtendStencil, fvMesh);
}
