#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "csv/reader.h"
#include "models/Property.h"

namespace csv {

class FileReader : public Reader {
 public:
  explicit FileReader(std::string_view file_path);

  std::vector<Property> getAllProperties() const override;

 private:
  std::string file_path_;
};

}  // namespace csv
