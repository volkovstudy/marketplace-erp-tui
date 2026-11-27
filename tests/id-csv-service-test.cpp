#include "services/id-csv-service.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <string_view>

#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"

namespace {

using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

constexpr std::string_view kIdField = "current_id";

class IdCsvServiceTests : public ::testing::Test {
 protected:
  IdCsvService MakeService(const std::vector<Property>& stored,
                           const std::vector<Property>& output,
                           int write_attempts = 1) const {
    StrictMock<MockReader> reader;
    EXPECT_CALL(reader, getAllProperties()).WillOnce(Return(stored));

    auto writer = std::make_unique<StrictMock<MockWriter>>();
    EXPECT_CALL(*writer, eraseAndWrite(ElementsAreArray(output)))
        .Times(write_attempts);

    return IdCsvService{reader, std::move(writer)};
  }
};

}  // namespace

TEST_F(IdCsvServiceTests, GetNextId_EmptyFile_ReturnsDefault) {
  const std::vector<Property> kExpectedOut = {{kIdField, {"1"}}};

  IdCsvService config_service = MakeService({}, kExpectedOut);

  int actual = config_service.getNextId();

  ASSERT_EQ(actual, 1);
}

TEST_F(IdCsvServiceTests, GetNextId_StoredId_ReturnsPlusOne) {
  const std::vector<Property> kStored = {{kIdField, {"100"}}};
  const std::vector<Property> kExpectedOut = {{kIdField, {"101"}}};

  IdCsvService config_service = MakeService(kStored, kExpectedOut);

  int actual = config_service.getNextId();

  ASSERT_EQ(actual, 101);
}

TEST_F(IdCsvServiceTests, Save_EmptyStorage_WritesDefault) {
  const std::vector<Property> kExpectedOut = {{kIdField, {"0"}}};

  IdCsvService config_service = MakeService({}, kExpectedOut, 2);

  config_service.save();
}

TEST_F(IdCsvServiceTests, Save_StoredId_WritesStored) {
  const std::vector<Property> kSameId = {{kIdField, {"100"}}};

  IdCsvService config_service = MakeService(kSameId, kSameId, 2);

  config_service.save();
}
