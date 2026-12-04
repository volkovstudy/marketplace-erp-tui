#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "csv/writer.h"
#include "models/Property.h"

namespace csv {

class FileWriter : public Writer {
 public:
  explicit FileWriter(std::string_view file_path);

  void write(const std::vector<Property>& properties) override;
  void eraseAndWrite(const std::vector<Property>& properties) override;

 private:
  std::string file_path_;
};

}  // namespace csv
