#include "csv/file-writer.h"

#include <cstddef>
#include <fstream>
#include <functional>
#include <ios>
#include <ostream>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "csv/utils.h"
#include "models/Property.h"
#include "utils/Utils.h"

namespace csv {

namespace {

constexpr std::string_view kLineBreaker = "\n";
constexpr std::string_view kEmptyValue = "";

std::vector<std::string> ReadColumnNames(const std::string& file_path) {
  std::ifstream reader(file_path);

  if (!reader.is_open()) return {};

  std::string header;
  std::getline(reader, header);

  if (header.empty()) return {};

  return utils::SplitLine(header, utils::kDelimiter);
}

std::vector<std::string> GetColumnNamesFromProps(
    const std::vector<Property>& properties) {
  return properties | std::views::transform(&Property::getFieldName) |
         std::ranges::to<std::vector>();
}

void WriteColumnNames(std::ostream& out,
                      const std::vector<std::string>& column_names) {
  bool is_first = true;

  for (auto& column_name : column_names) {
    if (!is_first) {
      out << utils::kDelimiter;
    }

    out << column_name;
    is_first = false;
  }

  out << kLineBreaker;
}

std::vector<std::reference_wrapper<const Property>> GetOrderedProps(
    const std::vector<Property>& properties,
    const std::vector<std::string>& column_names) {
  std::unordered_map<std::string_view, std::size_t> order;
  order.reserve(column_names.size());
  for (auto [idx, column_name] : std::views::enumerate(column_names)) {
    order.try_emplace(column_name, static_cast<std::size_t>(idx));
  }

  std::vector<const Property*> slots(column_names.size(), nullptr);
  for (const auto& prop : properties) {
    if (auto it = order.find(prop.getFieldName()); it != order.end()) {
      slots[it->second] = &prop;
    }
  }

  return slots |
         std::views::filter([](const Property* p) { return p != nullptr; }) |
         std::views::transform(
             [](const Property* p) { return std::cref(*p); }) |
         std::ranges::to<std::vector>();
}

void WriteValues(std::ostream& out, const auto& ordered_props,
                 std::size_t rows) {
  const auto cell = [](const Property& prop, std::size_t row) {
    const auto& values = prop.getValues();
    return row < values.size() ? std::string_view{values[row]}
                               : std::string_view{kEmptyValue};
  };

  for (std::size_t row = 0; row < rows; ++row) {
    for (auto [column, prop] : std::views::enumerate(ordered_props)) {
      if (column != 0) out << utils::kDelimiter;
      out << cell(prop, row);
    }

    out << kLineBreaker;
  }
}

void WriteInSpecificMode(const std::string& file_path,
                         std::ios_base::openmode mode,
                         const std::vector<Property>& properties) {
  std::ofstream writer(file_path, mode);

  if (!writer.is_open()) return;

  std::vector<std::string> column_names = ReadColumnNames(file_path);

  if (column_names.empty()) {
    column_names = GetColumnNamesFromProps(properties);
    WriteColumnNames(writer, column_names);
  }

  const auto ordered_props = GetOrderedProps(properties, column_names);
  const std::size_t rows = ::utils::FindMaxValuesSize(properties);

  WriteValues(writer, ordered_props, rows);
}

}  // namespace

FileWriter::FileWriter(std::string_view file_path) : file_path_(file_path) {}

void FileWriter::write(const std::vector<Property>& properties) {
  WriteInSpecificMode(file_path_, std::ios::app, properties);
}

void FileWriter::eraseAndWrite(const std::vector<Property>& properties) {
  WriteInSpecificMode(file_path_, std::ios::ate, properties);
}

}  // namespace csv
