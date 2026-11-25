#pragma once

#include <vector>

#include "models/Property.h"

namespace csv {

class Writer {
 public:
  virtual void write(const std::vector<Property>& properties) = 0;
  virtual void eraseAndWrite(const std::vector<Property>& properties) = 0;

  virtual ~Writer() = default;
};

}  // namespace csv
