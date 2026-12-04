#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "models/Property.h"

namespace csv::utils {

static constexpr std::string_view kDelimiter = ",";

std::vector<std::string> SplitLine(std::string_view str,
                                   std::string_view delimiter);

std::vector<Property> MakePropsWithNames(const std::vector<std::string>& names);

}  // namespace csv::utils
