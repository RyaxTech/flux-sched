/*****************************************************************************\
 * Copyright 2023 Lawrence Livermore National Security, LLC
 * (c.f. AUTHORS, NOTICE.LLNS, LICENSE)
 *
 * This file is part of the Flux resource manager framework.
 * For details, see https://github.com/flux-framework.
 *
 * SPDX-License-Identifier: LGPL-3.0
\*****************************************************************************/

#ifndef RESOURCE_BASE_HPP
#define RESOURCE_BASE_HPP

#include <charconv>
#include <cmath>
#include <optional>
#include <string>
#include <map>

#include "resource/schema/data_std.hpp"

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

//! Base resource type.
//  Allows derived resource types for testing
struct resource_t {
    resource_type_t type;
    std::string basename;
    std::string name;
    std::map<std::string, std::string> properties;
    //! Numeric value of each property that is a finite number. Change properties
    //  only through set_property () and erase_property (), which keep both in sync.
    std::map<std::string, double> numeric_properties;
    int64_t id = -1;
    int rank = -1;

    void set_property (const std::string &key, const std::string &value)
    {
        properties[key] = value;
        if (auto number = parse_number (value))
            numeric_properties[key] = *number;
        else
            numeric_properties.erase (key);
    }
    void erase_property (const std::string &key)
    {
        properties.erase (key);
        numeric_properties.erase (key);
    }
};

}  // namespace resource_model
}  // namespace Flux

#endif  // RESOURCE_BASE_HPP

/*
 * vi:tabstop=4 shiftwidth=4 expandtab
 */
