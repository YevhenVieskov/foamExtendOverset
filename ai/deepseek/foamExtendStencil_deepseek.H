/*---------------------------------------------------------------------------*\
  Class foamExtendStencil Declaration
\*---------------------------------------------------------------------------*/

#ifndef foamExtendStencil_H
#define foamExtendStencil_H

#include "cellCellStencil.H"
#include "oversetMesh.H"   // ported foam-extend class
#include "fvMesh.H"

namespace Foam
{

/*---------------------------------------------------------------------------*\
                     Class foamExtendStencil Declaration
\*---------------------------------------------------------------------------*/

class foamExtendStencil
:
    public cellCellStencil
{
    // Private data
        mutable autoPtr<oversetMesh> oversetPtr_;   // ported overset engine
        mutable labelListList cellStencil_;         // cached donor lists
        mutable scalarListList cellWeights_;        // cached interpolation weights
        mutable labelList cellTypes_;               // HOLE, CALCULATED, INTERPOLATED
        mutable bool valid_;

    // Private member functions
        void buildStencil() const;   // builds cellStencil_, cellWeights_, cellTypes_

public:

    //- Runtime type information
    TypeName("foamExtendInverseDistance");  // name used in fvSchemes

    // Constructors
        foamExtendStencil(const fvMesh& mesh);

    //- Destructor
    virtual ~foamExtendStencil() = default;

    // Member functions

        //- Return list of donor cells for each acceptor cell
        virtual const labelListList& cellStencil() const;

        //- Return cell classification (CALCULATED, INTERPOLATED, HOLE)
        virtual const labelUList& cellTypes() const;

        //- Return interpolation weights for each acceptor cell
        virtual const scalarListList& cellInterpolationWeights() const;

        //- Update the stencil (called every time step if mesh moves)
        virtual bool update();

        //- List of fields that should NOT be interpolated
        virtual wordHashSet nonInterpolatedFields() const;
};

} // End namespace Foam

#endif
