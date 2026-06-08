#include "foamExtendStencil.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{

defineTypeNameAndDebug
(
    foamExtendStencil,
    0
);

addToRunTimeSelectionTable
(
    cellCellStencil,
    foamExtendStencil,
    fvMesh
);

}

/*

This allows:

oversetInterpolation
{
    method foamExtend;
}

inside:

system/fvSchemes

6. Parallel Fix from the Paper

The 2022 paper discovered a bug:

foam-extend did not collect all donor cells across processors.

They solved it by:

globalCellCells()

from OpenFOAM.

Implementation:

labelList donorCells =
    oversetPtr_->mainDonors(celli);

labelHashSet extendedDonors;

forAll(donorCells,i)
{
    const label donor = donorCells[i];

    const labelList& nbrs =
        globalCellCells()[donor];

    forAll(nbrs,j)
    {
        extendedDonors.insert(nbrs[j]);
    }
}

This is one of the most important modifications.

7. update()

OpenFOAM calls:

dynamicOversetFvMesh::update()

every time step.

Therefore:

bool foamExtendStencil::update()
{
    oversetPtr_->update();

    donorCells_ =
        oversetPtr_->cellStencil();

    weights_ =
        oversetPtr_->weights();

    return true;
}
8. Support oversetFrequency

The paper added:

oversetFrequency

to avoid rebuilding connectivity every timestep.

Dictionary:

overset
{
    method foamExtend;

    oversetFrequency 10;
}

Implementation:

if
(
    mesh_.time().timeIndex()
    % oversetFrequency_
    == 0
)
{
    oversetPtr_->update();
}

*/
