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

#ifndef CELLGRID_H
#define CELLGRID_H

#include <algorithm>
#include <cmath>
#include <map>
#include <utility>
#include <vector>

#include "numeric/Cell.h"

// Sort cells into square boxes, to quickly find the cells close to another one.
class CellGrid
{
public:
    explicit CellGrid(const std::vector<Cell*> &cells)
    {
        // Box size: mean cell size.
        double sum=0.0;
        for (unsigned int i=0 ; i<cells.size() ; i++)
            sum+=std::max(cells.at(i)->xMax()-cells.at(i)->xMin(), cells.at(i)->yMax()-cells.at(i)->yMin());
        if (sum>0.0)
            _step=sum/cells.size();

        // Put each cell into all the boxes it covers.
        for (unsigned int i=0 ; i<cells.size() ; i++)
        {
            const Cell *cell=cells.at(i);
            for (long x=box(cell->xMin()) ; x<=box(cell->xMax()) ; x++)
                for (long y=box(cell->yMin()) ; y<=box(cell->yMax()) ; y++)
                    _boxes[std::make_pair(x, y)].push_back(i);
        }
    }

    // Get indexes of cells that may touch the given cell, in increasing order.
    std::vector<unsigned int> closeCells(const Cell *cell) const
    {
        const double margin=2.0e-4;
        std::vector<unsigned int> indexes;
        for (long x=box(cell->xMin()-margin) ; x<=box(cell->xMax()+margin) ; x++)
        {
            for (long y=box(cell->yMin()-margin) ; y<=box(cell->yMax()+margin) ; y++)
            {
                std::map<std::pair<long, long>, std::vector<unsigned int> >::const_iterator it=_boxes.find(std::make_pair(x, y));
                if (it!=_boxes.end())
                    indexes.insert(indexes.end(), it->second.begin(), it->second.end());
            }
        }

        // A cell can be in several boxes.
        std::sort(indexes.begin(), indexes.end());
        indexes.erase(std::unique(indexes.begin(), indexes.end()), indexes.end());
        return indexes;
    }

private:
    long box(double v) const
    {
        return long(std::floor(v/_step));
    }

    double _step=1.0;
    std::map<std::pair<long, long>, std::vector<unsigned int> > _boxes;
};

#endif

