#pragma once

#include <gmock/gmock.h>

#include <vector>

#include "csv/writer.h"
#include "models/Property.h"

class MockWriter : public csv::Writer {
 public:
  MOCK_METHOD(void, write, (const std::vector<Property>&));
  MOCK_METHOD(void, eraseAndWrite, (const std::vector<Property>&));
};
