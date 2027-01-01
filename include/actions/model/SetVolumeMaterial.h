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

#ifndef _SET_VOLUME_MATERIAL_H
#define _SET_VOLUME_MATERIAL_H

#include <actions/UserAction.h>
#include <string>

class Model;

class SetVolumeMaterial: public UserAction
{

public:

    SetVolumeMaterial(Model *model, const std::string &materialId, double x, double y);
    SetVolumeMaterial(Model *model, const std::string &materialId, Volume *volume);
    virtual ~SetVolumeMaterial();

    void exec();
    void undo();

private:

    Model              *_model;
    std::string         _materialId;
    std::string         _oldMaterialId;
    double              _x;
    double              _y;
    std::string         _volumeId;

};

#endif
