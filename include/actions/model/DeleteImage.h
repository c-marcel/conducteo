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

#ifndef _DELETE_IMAGE_H
#define _DELETE_IMAGE_H

#include <actions/UserAction.h>
#include <model/Image.h>

class Image;
class Model;

class DeleteImage: public UserAction
{

public:

    DeleteImage(Model *model, Image *image);
    virtual ~DeleteImage();

    void exec();
    void undo();
    
private:

    Model      *_model;
    std::string _imageId;
    Image       _oldImage;
    int         _stackPosition;

};

#endif
