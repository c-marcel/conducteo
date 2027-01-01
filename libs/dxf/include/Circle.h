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

#ifndef _CIRCLE_H
#define _CIRCLE_H

#include <Entity.h>

namespace DxfReader
{

class Circle: public Entity
{

public:

    Circle();
    virtual ~Circle();
    virtual Type getType() const;
    virtual bool containsPoint(double x, double y, double epsilon) const;
    virtual double minimalX() const;
    virtual double minimalY() const;
    virtual double maximalX() const;
    virtual double maximalY() const;

    void setCenter(double x, double y);
    void setRadius(double radius);

    double xCenter() const;
    double yCenter() const;
    double radius() const;

    void setFilled(bool filled);
    bool filled() const;

    virtual std::string toConducteoElement() const;

private:

    double      _xCenter;
    double      _yCenter;
    double      _radius;
    bool        _filled;

};

}

#endif
