/* foamExtendStencil.H
 * Ported interface from foam-extend overset to OpenFOAM 2506 ESI.
 * Based on Abuhanieh et al. (2022) strategy.
 * Allows runtime selection of foam-extend OGA for better robustness/speed.
 */

#ifndef foamExtendStencil_H
#define foamExtendStencil_H

#include "cellCellStencil.H"
#include "oversetMesh.H"  // From ported foam-extend

namespace Foam
{

class foamExtendStencil : public cellCellStencil
{
private:
    // Ported foam-extend overset object
    autoPtr<oversetMesh> om_;  // Main foam-extend oversetMesh

    // Cache for efficiency (static or infrequent OGA)
    bool cacheFringe_;
    label oversetFrequency_;

    // Helper to collect extended donors using ESI globalCellCells
    void collectExtendedDonors(...);  // As per paper Listing 5

public:
    //- Runtime type information
    TypeName("foamExtend");

    // Constructors
    foamExtendStencil(const fvMesh& mesh);

    //- Update addressing and interpolation (core OGA call)
    virtual bool update() override;

    //- Return interpolation weights/stencils (adapts to ESI)
    virtual void cellInterpolationWeights(...) const override;

    // ... other overrides for cellTypes, holes, etc.
};

} // End namespace Foam

#endif
