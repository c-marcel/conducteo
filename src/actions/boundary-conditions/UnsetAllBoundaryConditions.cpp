// conducteo - free software for 2d thermal bridges computation.
// Copyright (C) 2009-2027, C. MARCEL and the conducteo contributors (see AUTHORS).
//
// This file is part of conducteo software.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the  Free Software Foundation,  either version 3 of the License,  or
// (at your option) any later version.
//
// This program is  distributed  in  the  hope that it  will be useful,
// but  WITHOUT ANY WARRANTY ;  without even  the  implied  warranty of
// MERCHANTABILITY  or  FITNESS  FOR  A  PARTICULAR  PURPOSE.  See  the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU  General  Public  License
// along with this program. If not, see <http://www.gnu.org/licenses/>.

#include <actions/boundary-conditions/UnsetAllBoundaryConditions.h>
#include <model/Surface.h>
#include <model/Model.h>

UnsetAllBoundaryConditions::UnsetAllBoundaryConditions(Model *model):
    _model(model)
{
}

UnsetAllBoundaryConditions::~UnsetAllBoundaryConditions()
{
}

void UnsetAllBoundaryConditions::exec()
{
    storePhysics(_model);

    // Clean all boundary conditions.
    for (unsigned int i=0 ; i<_model->std::vector<Surface*>::size() ; i++)
    {
        Surface *surface = _model->std::vector<Surface*>::at(i);
        surface->setBoundaryCondition(0);
    }
}

void UnsetAllBoundaryConditions::undo()
{
    restorePhysics(_model);
}
