#ifndef foamExtendStencil_H
#define foamExtendStencil_H

#include "cellCellStencil.H"
// Include the ported foam-extend overset mesh header
#include "oversetMesh.H"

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

        // The foam-extend overset mesh object.
        // Encapsulates the robust OGA algorithm from foam-extend.
        autoPtr<oversetMesh> omPtr_;

    // Private Member Functions

        // Disallow default bitwise copy construct
        foamExtendStencil(const foamExtendStencil&);
        void operator=(const foamExtendStencil&);

public:

    //- Runtime type information
    TypeName("foamExtendStencil");

    // Constructors

        //- Construct from fvMesh and dictionary
        foamExtendStencil(const fvMesh& mesh, const dictionary& dict, bool update = true);

    // Destructor
    virtual ~foamExtendStencil() = default;

    // Member Functions

        //- Update the stencil. Called by the flow solver at each time step.
        virtual bool update();
};

} // End namespace cellCellStencils
} // End namespace Foam

#endif
