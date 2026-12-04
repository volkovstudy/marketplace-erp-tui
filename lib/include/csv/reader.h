#pragma once

#include <vector>

#include "models/Property.h"

namespace csv {

class Reader {
 public:
  virtual std::vector<Property> getAllProperties() const = 0;

  virtual ~Reader() = default;
};

}  // namespace csv
