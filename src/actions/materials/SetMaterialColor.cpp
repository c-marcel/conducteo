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

#include <actions/materials/SetMaterialColor.h>
#include <databases/Materials.h>
#include <physics/Material.h>

SetMaterialColor::SetMaterialColor(Material *material, unsigned int red, unsigned int green, unsigned int blue)
{
    _alterResults = false;

    _materialId=material->id();
    _newRed=red;
    _newGreen=green;
    _newBlue=blue;
    _oldRed=material->red();
    _oldGreen=material->green();
    _oldBlue=material->blue();
}

SetMaterialColor::~SetMaterialColor()
{
}

void SetMaterialColor::exec()
{
    Material *material=Materials::instance()->materialFromId(_materialId);
    if (!material)
        return;
    
    material->setColor(_newRed, _newGreen, _newBlue);
    Materials::instance()->materialModified(_materialId);
}

void SetMaterialColor::undo()
{
    Material *material=Materials::instance()->materialFromId(_materialId);
    if (!material)
        return;
    
    material->setColor(_oldRed, _oldGreen, _oldBlue);
    Materials::instance()->materialModified(_materialId);
}
