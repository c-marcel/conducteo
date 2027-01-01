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

#include <actions/model/SetSurfaceBoundaryCondition.h>
#include <databases/BoundaryConditions.h>
#include <physics/BoundaryCondition.h>
#include <model/Surface.h>
#include <model/Model.h>

SetSurfaceBoundaryCondition::SetSurfaceBoundaryCondition(Model *model, const std::string &boundaryConditionId, double x, double y, double precision):
    _model(model),
    _boundaryConditionId(boundaryConditionId),
    _x(x),
    _y(y),
    _precision(precision)
{
    Surface *surface=model->getSurfaceAtPosition(x, y, precision);
    if (surface && surface->boundaryCondition())
        _oldBoundaryConditionId=surface->boundaryCondition()->id();
}

SetSurfaceBoundaryCondition::~SetSurfaceBoundaryCondition()
{
}

void SetSurfaceBoundaryCondition::exec()
{
    Surface *surface=_model->getSurfaceAtPosition(_x, _y, _precision);
    if (surface)
        surface->setBoundaryCondition(BoundaryConditions::instance()->bcFromId(_boundaryConditionId));
}

void SetSurfaceBoundaryCondition::undo()
{
    Surface *surface=_model->getSurfaceAtPosition(_x, _y, _precision);
    if (surface)
        surface->setBoundaryCondition(BoundaryConditions::instance()->bcFromId(_oldBoundaryConditionId));
}
