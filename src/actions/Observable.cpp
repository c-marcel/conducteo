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

#include <actions/Observable.h>
#include <actions/Observer.h>

Observable::Observable()
{
}

Observable::~Observable()
{
}

void Observable::registerObserver(Observer *observer)
{
    _observers.push_back(observer);
}

void Observable::unregisterObserver(Observer *observer)
{
    for (unsigned int i=0 ; i<_observers.size() ; i++)
    {
        if (_observers.at(i)==observer)
        {
            _observers.erase(_observers.begin()+i);
            return;
        }
    }
}

void Observable::changed()
{
    for (unsigned int i=0 ; i<_observers.size() ; i++)
        _observers.at(i)->changed();
}

void Observable::modelAltered()
{
    for (unsigned int i=0 ; i<_observers.size() ; i++)
        _observers.at(i)->modelAltered();
}

void Observable::modelResultsAltered()
{
    for (unsigned int i=0 ; i<_observers.size() ; i++)
        _observers.at(i)->modelResultsAltered();
}
