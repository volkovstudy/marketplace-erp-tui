#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <string_view>

#include "file-services/ConfigurationService.h"
#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"

namespace {

using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

constexpr std::string_view kIdField = "current_id";

class ConfigurationServiceTests : public ::testing::Test {
 protected:
  ConfigurationService MakeService(const std::vector<Property>& stored,
                                   const std::vector<Property>& output,
                                   int write_attempts = 1) const {
    StrictMock<MockReader> reader;
    EXPECT_CALL(reader, getAllProperties()).WillOnce(Return(stored));

    auto writer = std::make_unique<StrictMock<MockWriter>>();
    EXPECT_CALL(*writer, eraseAndWrite(ElementsAreArray(output)))
        .Times(write_attempts);

    return ConfigurationService{reader, std::move(writer)};
  }
};

}  // namespace

TEST_F(ConfigurationServiceTests, GetNextId_EmptyFile_ReturnsDefault) {
  const std::vector<Property> kExpectedOut = {{kIdField, {"1"}}};

  ConfigurationService config_service = MakeService({}, kExpectedOut);

  int actual = config_service.getNextId();

  ASSERT_EQ(actual, 1);
}

TEST_F(ConfigurationServiceTests, GetNextId_StoredId_ReturnsPlusOne) {
  const std::vector<Property> kStored = {{kIdField, {"100"}}};
  const std::vector<Property> kExpectedOut = {{kIdField, {"101"}}};

  ConfigurationService config_service = MakeService(kStored, kExpectedOut);

  int actual = config_service.getNextId();

  ASSERT_EQ(actual, 101);
}

TEST_F(ConfigurationServiceTests, Save_EmptyStorage_WritesDefault) {
  const std::vector<Property> kExpectedOut = {{kIdField, {"0"}}};

  ConfigurationService config_service = MakeService({}, kExpectedOut, 2);

  config_service.save();
}

TEST_F(ConfigurationServiceTests, Save_StoredId_WritesStored) {
  const std::vector<Property> kSameId = {{kIdField, {"100"}}};

  ConfigurationService config_service = MakeService(kSameId, kSameId, 2);

  config_service.save();
}
