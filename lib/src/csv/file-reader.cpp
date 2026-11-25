#include "csv/file-reader.h"

#include <fstream>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#include "csv/utils.h"
#include "models/Property.h"

namespace csv {

namespace {

std::vector<Property> ReadAll(std::istream& in,
                              const std::vector<std::string>& column_names) {
  std::vector<Property> properties = utils::MakePropsWithNames(column_names);

  for (std::string line; std::getline(in, line);) {
    std::vector<std::string> values = utils::SplitLine(line, utils::kDelimiter);

    for (auto&& [property, value] : std::views::zip(properties, values)) {
      property.addValue(value);
    }
  }

  return properties;
}

}  // namespace

FileReader::FileReader(std::string_view file_path) : file_path_(file_path) {}

std::vector<Property> FileReader::getAllProperties() const {
  std::ifstream reader(file_path_);

  std::string header;
  std::getline(reader, header);

  std::vector<std::string> column_names =
      utils::SplitLine(header, utils::kDelimiter);

  return ReadAll(reader, column_names);
}

}  // namespace csv
