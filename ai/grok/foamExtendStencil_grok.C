/* foamExtendStencil.C
 * Implementation of the port.
 * Explains key adaptations from foam-extend to ESI OpenFOAM 2506.
 */

#include "foamExtendStencil.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{

defineTypeNameAndDebug(foamExtendStencil, 0);

addToRunTimeSelectionTable
(
    cellCellStencil,
    foamExtendStencil,
    mesh
);

foamExtendStencil::foamExtendStencil(const fvMesh& mesh)
:
    cellCellStencil(mesh),
    om_(oversetMesh::New(mesh)),  // Initialize ported oversetMesh
    cacheFringe_(true),           // Option for static cases
    oversetFrequency_(1)
{
    Info << "Using ported foam-extend overset via foamExtendStencil" << endl;
    // Read settings from oversetDict if present
}

// Main update - called by dynamicOversetFvMesh
bool foamExtendStencil::update()
{
    // Only run full OGA every N steps if frequency >1 (optimization)
    if (mesh_.time().timeIndex() % oversetFrequency_ == 0 || !cacheFringe_)
    {
        // Call foam-extend OGA
        om_->update();  // Hole identification, fringe, donors
    }

    // Transfer DCI (Domain Connectivity Info) to ESI structures
    // hole/calculated/interpolated cells
    updateCellTypesFromFoamExtend();

    // Donors and stencils - use globalCellCells for parallel
    computeStencils();  // Paper's Listing 3-5

    return true;
}

// ... interpolationWeights using inverseDistance or extended
// Comments on parallel fix: use face-walk via globalCellCells

} // End namespace Foam
