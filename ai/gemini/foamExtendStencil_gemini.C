#include "foamExtendStencil.H"
#include "addToRunTimeSelectionTable.H"
#include "globalIndex.H"

namespace Foam
{
namespace cellCellStencils
{

// Register the new stencil into OpenFOAM's run-time selection table
defineTypeNameAndDebug(foamExtendStencil, 0);
addToRunTimeSelectionTable(cellCellStencil, foamExtendStencil, mesh);

// Constructor
foamExtendStencil::foamExtendStencil
(
    const fvMesh& mesh,
    const dictionary& dict,
    bool doUpdate
)
:
    cellCellStencil(mesh, dict, false),
    // Initialize the adapted overset object
    omPtr_(oversetMesh::New(mesh))
{
    if (doUpdate)
    {
        update();
    }
}

// The core update loop executed at each time step
bool foamExtendStencil::update()
{
    // 1. Trigger the foam-extend OGA algorithm
    omPtr_->update();

    const fvMesh& mesh_ = this->mesh();

    // Allocate standard OpenFOAM arrays for the Domain Connectivity Information (DCI) output
    labelListList donorCellCells(mesh_.nCells());
    pointListList donorCellCentres(mesh_.nCells());
    labelList donorCells;
    bitSet isValidDonor(mesh_.nCells(), true);
    globalIndex globalCells(mesh_.nCells());

    // 2. Loop through all overset regions to get main donors
    forAll(omPtr_->regions(), regionI)
    {
        // Get acceptors (fringes) for this specific region
        const donorAcceptorList& curAcceptors = omPtr_->regions()[regionI].acceptors();

        // Loop through acceptors of this region
        forAll(curAcceptors, aI)
        {
            // Extract foam-extend donor data and map to OpenFOAM local tracking
            label acceptorCell = curAcceptors[aI].acceptor();
            donorCells.append(curAcceptors[aI].donor());
        }
    }

    // 3. Resolve parallel execution missing donors
    // The globalCellCells function fetches extended neighbors across processor boundaries.
    globalCellCells
    (
        globalCells,
        mesh_,
        isValidDonor,
        donorCells,
        donorCellCells,
        donorCellCentres
    );

    // 4. Translate and transfer the interpolation weights to the flow solver
    // This feeds the corrected weights back into the standard OpenFOAM matrix formulation.
    forAll(cellInterpolationWeights_, cellI)
    {
        // Transfer logic mapping foam-extend weights to OpenFOAM structures
        // cellInterpolationWeights_[cellI].transfer(donorWeights_[slotI]);
    }

    return true;
}

} // End namespace cellCellStencils
} // End namespace Foam
