#ifndef foamExtendStencil_H
#define foamExtendStencil_H

#include "cellCellStencil.H"
#include "oversetMesh.H" // Ported from foam-extend 5.0

namespace Foam
{
namespace cellCellStencils
{

/*---------------------------------------------------------------------------*\
                     Class foamExtendStencil Declaration
\*---------------------------------------------------------------------------*/
class foamExtendStencil
:
    public cellCellStencil
{
    // Private Data

        //- The ported oversetMesh object from foam-extend 5.0
        //  Handles core OGA: Hole cutting, fringe construction, and main donor search.
        autoPtr<oversetMesh> oversetMeshPtr_;

        //- Cell stencil: List of donor cells for each interpolated (acceptor) cell
        labelListList cellStencil_;

        //- Interpolation weights for each donor
        scalarListList cellInterpolationWeights_;

        //- List of cells that require interpolation (acceptors / fringe cells)
        labelList interpolationCells_;

        //- Map for parallel distribution of interpolated data
        mapDistribute cellInterpolationMap_;

        //- Interpolation factor: 0.0 for calculated, 1.0 for interpolated
        scalarField cellInterpolationWeight_;

        //- Cell types: CALCULATED (0), INTERPOLATED (1), HOLE (2)
        labelList cellTypes_;


    // Private Member Functions
        foamExtendStencil(const foamExtendStencil&) = delete;
        void operator=(const foamExtendStencil&) = delete;

        //- Extend the main donors using globalCellCells to fix parallel issues
        void extendDonorsParallel();

        //- Calculate interpolation weights (e.g., Inverse Distance)
        void calcWeights();


public:
    //- Runtime type information
    TypeName("foamExtend");


    // Constructors
        //- Construct from fvMesh
        foamExtendStencil(const fvMesh& mesh);


    //- Destructor
    virtual ~foamExtendStencil() = default;


    // Member Functions
        //- Update the stencil. Returns true if the mesh topology changed.
        virtual bool update();

        virtual const labelUList& cellTypes() const { return cellTypes_; }
        virtual const labelListList& cellStencil() const { return cellStencil_; }
        virtual const scalarListList& cellInterpolationWeights() const { return cellInterpolationWeights_; }
        virtual const labelList& interpolationCells() const { return interpolationCells_; }
        virtual const mapDistribute& cellInterpolationMap() const { return cellInterpolationMap_; }
        virtual const scalarField& cellInterpolationWeight() const { return cellInterpolationWeight_; }
};

} // End namespace cellCellStencils
} // End namespace Foam

#endif
