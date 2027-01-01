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

#include <actions/boundary-conditions/CreateBoundaryCondition.h>
#include <databases/BoundaryConditions.h>
#include <physics/BoundaryCondition.h>

CreateBoundaryCondition::CreateBoundaryCondition()
{
    _alterModel   = false;
    _alterResults = false;
}

CreateBoundaryCondition::~CreateBoundaryCondition()
{
}

void CreateBoundaryCondition::exec()
{
    BoundaryCondition *bc=new BoundaryCondition;
    _bcId=bc->id();
    BoundaryConditions::instance()->addBcToUserDb(bc);
}

void CreateBoundaryCondition::undo()
{
    BoundaryConditions::instance()->deleteBoundaryConditionById(_bcId);
}

std::string CreateBoundaryCondition::boundaryConditionId() const
{
    return _bcId;
}
