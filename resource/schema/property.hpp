/*****************************************************************************\
 * Copyright 2026 Lawrence Livermore National Security, LLC
 * (c.f. AUTHORS, NOTICE.LLNS, LICENSE)
 *
 * This file is part of the Flux resource manager framework.
 * For details, see https://github.com/flux-framework.
 *
 * SPDX-License-Identifier: LGPL-3.0
\*****************************************************************************/

#ifndef PROPERTY_HPP
#define PROPERTY_HPP

#include <charconv>
#include <cmath>
#include <optional>
#include <string>
#include <utility>

namespace Flux {
namespace resource_model {

//! The number written in s, or nothing if s as a whole is not a finite number.
inline std::optional<double> parse_number (const std::string &s)
{
    double value = 0.0;
    auto [ptr, ec] = std::from_chars (s.data (), s.data () + s.size (), value);
    if (ec != std::errc{} || ptr != s.data () + s.size () || !std::isfinite (value))
        return std::nullopt;
    return value;
}

//! True if s contains a character that RFC 20 forbids in a property value.
inline bool has_illegal_property_char (const std::string &s)
{
    return s.find_first_of ("!&'\"^`|()") != std::string::npos;
}

//! A property value: the string as written and, if it is a finite number,
//  that number. Converted once, on construction.
class property_t {
   public:
    property_t () = default;
    property_t (std::string s) : m_str (std::move (s)), m_num (parse_number (m_str))
    {
    }
    const std::string &str () const
    {
        return m_str;
    }
    const char *c_str () const
    {
        return m_str.c_str ();
    }
    const std::optional<double> &num () const
    {
        return m_num;
    }
    bool operator== (const property_t &o) const
    {
        return m_str == o.m_str;
    }

   private:
    std::string m_str;
    std::optional<double> m_num;
};

}  // namespace resource_model
}  // namespace Flux

#endif  // PROPERTY_HPP

/*
 * vi:tabstop=4 shiftwidth=4 expandtab
 */
