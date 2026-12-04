#pragma once

#include <gmock/gmock.h>

#include <vector>

#include "csv/reader.h"
#include "models/Property.h"

class MockReader : public csv::Reader {
 public:
  MOCK_METHOD(std::vector<Property>, getAllProperties, (), (const));
};
