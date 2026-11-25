#include "csv/utils.h"

#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#include "models/Property.h"

namespace csv::utils {

std::vector<std::string> SplitLine(std::string_view str,
                                   std::string_view delimiter) {
  return std::views::split(str, delimiter) |
         std::views::transform([](const auto& sub) {
           return std::string{sub.begin(), sub.end()};
         }) |
         std::ranges::to<std::vector>();
}

std::vector<Property> MakePropsWithNames(
    const std::vector<std::string>& names) {
  return names |
         std::views::transform([](auto& name) { return Property{name, {}}; }) |
         std::ranges::to<std::vector>();
}

}  // namespace csv::utils
