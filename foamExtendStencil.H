
/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2017-2023 OpenCFD Ltd.
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Class
    Foam::cellCellStencil

Description
    Calculation of interpolation stencils.

    Looks up zoneID labelIOList to give the zoning. Wrapped in
    MeshObject as cellCellStencilObject. Kept separate so meshes can
    implement more clever methods (e.g. solid body motion does not require
    full recalculation)

SourceFiles
    cellCellStencil.C
    cellCellStencilObject.C

\*---------------------------------------------------------------------------*/

#ifndef Foam_cellCellStencil_H
#define Foam_cellCellStencil_H

#include "cellCellStencil.H"
#include "scalarList.H"
#include "mapDistribute.H"
#include "pointList.H"
#include "volFields.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //


namespace Foam
{ 

// Forward Declarations
class foamExtendStencil; 

template<>
Ostream& operator<<(Ostream&, const InfoProxy<foamExtendStencil>&); 

/*---------------------------------------------------------------------------*\
                     Class cellCellStencil Declaration
\*---------------------------------------------------------------------------*/

class foamExtendStencil
{
public:  cellCellStencil
protected:
   const oversetMesh& om_; 
private:

    // Private Member Functions

    //- No copy construct
    foamExtendStencil(const foamExtendStencil&) = delete;

    //- No copy assignment
    void operator=(const foamExtendStencil&) = delete; 

public:
    //- Runtime type information
    TypeName("foamExtendStencil");   

    // Declare run-time constructor selection tables

       declareRunTimeSelectionTable
        (
            autoPtr,
            foamExtendStencil,
            mesh,
            (
                const oversetMesh& mesh,
                const dictionary& dict,
                const bool update
            ),
            (mesh, dict, update)
        );                   
    
    // Constructors

        //- Construct from fvMesh
        foamExtendStencil(const oversetMesh&);

        //- New function which constructs and returns pointer to a
        //  foamExtendStencil
        static autoPtr<foamExtendStencil> New
        (
            const oversetMesh&,
            const dictionary& dict,
            const bool update = true
        );


    //- Destructor
    virtual ~foamExtendStencil(); 

    // Member Functions

        //- Update stencils. Return false if nothing changed.
        virtual bool update() = 0; 
};

}

#endif





/*#ifndef foamExtendStencil_H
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
   
    const oversetMesh& om_;
    // Ported foam-extend engine
    //autoPtr<oversetMesh> oversetPtr_;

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
*/

/*


*/
