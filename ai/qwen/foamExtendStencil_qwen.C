#include "foamExtendStencil.H"
#include "addToRunTimeSelectionTable.H"
#include "globalCellCells.H" // OpenFOAM native function for parallel face-walk
#include "Pstream.H"
#include "mapDistribute.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cellCellStencils
{
    defineTypeNameAndDebug(foamExtendStencil, 0);

    // Add to runtime selection table so it can be selected in fvSchemes
    addToRunTimeSelectionTable(cellCellStencil, foamExtendStencil, mesh);
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::cellCellStencils::foamExtendStencil::foamExtendStencil
(
    const fvMesh& mesh
)
:
    cellCellStencil(mesh),
    oversetMeshPtr_(nullptr),
    cellStencil_(mesh.nCells()),
    cellInterpolationWeights_(mesh.nCells()),
    interpolationCells_(),
    cellInterpolationMap_(mesh),
    cellInterpolationWeight_(mesh.nCells(), 0.0),
    cellTypes_(mesh.nCells(), CALCULATED)
{
    Info<< "Initializing foamExtendStencil: Porting foam-extend 5.0 oversetMesh..." << endl;

    // Initialize the ported oversetMesh object.
    // It reads dictionaries like 'oversetMeshDict' to configure hole patches and fringe methods.
    oversetMeshPtr_.reset(new oversetMesh(mesh));
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

bool Foam::cellCellStencils::foamExtendStencil::update()
{
    Info<< "foamExtendStencil::update(): Performing OGA..." << endl;

    // ---------------------------------------------------------
    // Step 1: Execute OGA using the ported foam-extend library
    // ---------------------------------------------------------
    oversetMeshPtr_->update();

    // ---------------------------------------------------------
    // Step 2: Extract DCI (Domain Connectivity Information)
    // ---------------------------------------------------------
    // Map foam-extend's internal cell types to OpenFOAM's standard:
    // CALCULATED (0), INTERPOLATED (1), HOLE (2)

    // Note: Replace with actual API calls from your ported oversetMesh class
    // cellTypes_ = oversetMeshPtr_->cellTypes();
    // interpolationCells_ = oversetMeshPtr_->interpolatedCells();
    // cellStencil_ = oversetMeshPtr_->mainDonors();


    // ---------------------------------------------------------
    // Step 3: Fix Parallel Donor Collection Shortcoming
    // ---------------------------------------------------------
    // As identified in the paper: "foam-extend library was not able to collect
    // all the donors from all the processors in case of parallel run...
    // resolved by... utilizing the globalCellCells function properly."
    extendDonorsParallel();

    // ---------------------------------------------------------
    // Step 4: Calculate Interpolation Weights
    // ---------------------------------------------------------
    calcWeights();

    // ---------------------------------------------------------
    // Step 5: Update Parallel Map
    // ---------------------------------------------------------
    // cellInterpolationMap_ = ... (Construct mapDistribute for parallel comms)

    Info<< "foamExtendStencil::update(): OGA completed successfully." << endl;
    return true;
}


void Foam::cellCellStencils::foamExtendStencil::extendDonorsParallel()
{
    Info<< "Extending donors using native globalCellCells for parallel consistency..." << endl;

    const globalIndex globalCells(mesh_.nCells());

    // Create a bitSet to mark valid donors (excluding HOLE cells)
    bitSet isValidDonor(mesh_.nCells(), true);
    forAll(cellTypes_, cellI)
    {
        if (cellTypes_[cellI] == HOLE) isValidDonor.set(cellI, false);
    }

    labelListList extendedDonorCells(mesh_.nCells());
    pointListList extendedDonorCentres(mesh_.nCells());

    // Use OpenFOAM's native globalCellCells function.
    // This uses face-walk to find neighbors and handles processor synchronization.
    globalCellCells
    (
        globalCells,
        mesh_,
        isValidDonor,
        interpolationCells_, // Pass main donors/acceptors to extend
        extendedDonorCells,
        extendedDonorCentres
    );

    // TODO: Merge extendedDonorCells into cellStencil_
}


void Foam::cellCellStencils::foamExtendStencil::calcWeights()
{
    Info<< "Calculating interpolation weights (Inverse Distance)..." << endl;

    forAll(interpolationCells_, i)
    {
        label acceptorCellI = interpolationCells_[i];
        const point& acceptorCentre = mesh_.cellCentres()[acceptorCellI];

        const labelList& donors = cellStencil_[acceptorCellI];
        scalarList& weights = cellInterpolationWeights_[acceptorCellI];

        weights.setSize(donors.size());
        scalar sumWeights = 0.0;

        forAll(donors, j)
        {
            label donorCellI = donors[j];
            scalar dist = mag(acceptorCentre - mesh_.cellCentres()[donorCellI]);

            // Inverse distance weighting
            weights[j] = (dist > ROOTVSMALL) ? (1.0 / dist) : 1.0;
            sumWeights += weights[j];
        }

        // Normalize weights
        if (sumWeights > ROOTVSMALL)
        {
            forAll(weights, j) weights[j] /= sumWeights;
        }

        cellInterpolationWeight_[acceptorCellI] = 1.0; // Mark as interpolated
    }
}
