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

#ifndef _TRANSLATE_VOLUMES_H
#define _TRANSLATE_VOLUMES_H

#include <actions/boundary-conditions/StorePhysicAction.h>
#include <vector>

class Volume;
class Model;

class TranslateVolumes: public StorePhysicAction
{

public:

    TranslateVolumes(Model *model, double dx, double dy);
    virtual ~TranslateVolumes();

    void exec();
    void undo();

private:

    Model                      *_model;
    std::vector<std::string>    _volumes;
    
    double      _dx;
    double      _dy;

};

#endif
