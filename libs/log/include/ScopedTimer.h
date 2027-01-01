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
#ifndef CONDUCTEO_SCOPED_TIMER_H
#define CONDUCTEO_SCOPED_TIMER_H

#include <Log.h>

#include <utility>
#include <chrono>
#include <string>

class ScopedTimer
{
public:
    explicit ScopedTimer(std::string name = "Timer"):
        m_name(std::move(name))
      , m_start(std::chrono::steady_clock::now())
    {
    }

    ~ScopedTimer()
    {
        LOG_INFO(m_name + " - duration: " + std::to_string(elapsed()) + " ms.");
    }

    double elapsed() const
    {
        const auto now = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(now - m_start).count();
    }

    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;

private:
    std::string                           m_name;
    std::chrono::steady_clock::time_point m_start;
};

#endif

