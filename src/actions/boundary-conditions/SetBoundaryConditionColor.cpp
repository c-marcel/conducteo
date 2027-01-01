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

#include <actions/boundary-conditions/SetBoundaryConditionColor.h>
#include <databases/BoundaryConditions.h>
#include <physics/BoundaryCondition.h>

SetBoundaryConditionColor::SetBoundaryConditionColor(BoundaryCondition *bc, unsigned int red, unsigned int green, unsigned int blue)
{
    _alterResults = false;

    _bcId=bc->id();
    _newRed=red;
    _newGreen=green;
    _newBlue=blue;
    _oldRed=bc->red();
    _oldGreen=bc->green();
    _oldBlue=bc->blue();
}

SetBoundaryConditionColor::~SetBoundaryConditionColor()
{
}

void SetBoundaryConditionColor::exec()
{
    BoundaryCondition *bc=BoundaryConditions::instance()->bcFromId(_bcId);
    if (!bc)
        return;
    
    bc->setColor(_newRed, _newGreen, _newBlue);
}

void SetBoundaryConditionColor::undo()
{
    BoundaryCondition *bc=BoundaryConditions::instance()->bcFromId(_bcId);
    if (!bc)
        return;
    
    bc->setColor(_oldRed, _oldGreen, _oldBlue);
}
