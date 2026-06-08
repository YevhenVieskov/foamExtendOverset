#ifndef foamExtendStencil_H
#define foamExtendStencil_H

#include "cellCellStencil.H"
#include "autoPtr.H"

namespace Foam
{

class oversetMesh;

class foamExtendStencil
:
    public cellCellStencil
{
    // Ported foam-extend engine
    autoPtr<oversetMesh> oversetPtr_;

public:

    TypeName("foamExtend");

    foamExtendStencil
    (
        const fvMesh& mesh
    );

    virtual ~foamExtendStencil() = default;

    virtual bool update();

    virtual const labelListList& cellStencil() const;

    virtual const scalarListList& cellInterpolationWeights() const;
};

}

#endif

/*


*/
