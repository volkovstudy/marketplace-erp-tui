#pragma once

#include <gmock/gmock.h>

#include "services/id-service.hpp"

class MockIdService : public IdService {
 public:
  MOCK_METHOD(int, getNextId, ());
  MOCK_METHOD(void, save, ());
};
