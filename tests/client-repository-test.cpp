#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "csv/reader.h"
#include "file-services/ConfigurationService.h"
#include "models/Property.h"
#include "repositories/ClientRepository.h"

namespace {

namespace fs = std::filesystem;

using ::testing::ElementsAre;
using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

class MockReader : public csv::Reader {
 public:
  MOCK_METHOD(std::vector<Property>, getAllProperties, (), (const));
};

class MockWriter : public csv::Writer {
 public:
  MOCK_METHOD(void, write, (const std::vector<Property>&));
  MOCK_METHOD(void, eraseAndWrite, (const std::vector<Property>&));
};

class ClientRepositoryTests : public ::testing::Test {
 public:
  std::unique_ptr<ConfigurationService> config_service_;

 protected:
  static inline fs::path dir_;
  static inline std::string config_file_;

  static void SetUpTestSuite() {
    dir_ = fs::path(::testing::TempDir()) / "marketplace_erp_tui_tests";

    std::error_code ec;
    fs::create_directories(dir_, ec);
    ASSERT_FALSE(ec) << "Cannot create " << dir_ << ": " << ec.message();

    config_file_ = dir_ / "config-test.csv";
  }

  static void TearDownTestSuite() {
    std::error_code ec;
    fs::remove_all(dir_, ec);
  }

  void SetUp() override {
    config_service_ = std::make_unique<ConfigurationService>(
        csv::FileReader{config_file_},
        std::make_unique<csv::FileWriter>(config_file_));
  }

  void TearDown() override { config_service_.reset(); }

  ClientRepository MakeReadOnlyRepository(
      const std::vector<Property>& stored) const {
    auto reader = std::make_unique<StrictMock<MockReader>>();
    EXPECT_CALL(*reader, getAllProperties).WillOnce(Return(stored));

    return ClientRepository{std::move(reader),
                            std::make_unique<StrictMock<MockWriter>>(),
                            *config_service_};
  }
};

std::vector<Property> MakeProperties(const Client& client) {
  return {{"id", {std::to_string(client.getId())}},
          {"fullName", {client.getFullName()}},
          {"email", {client.getEmail()}}};
}

}  // namespace

TEST_F(ClientRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kExpectedOutput = MakeProperties(kClient);

  auto reader = std::make_unique<StrictMock<MockReader>>();
  EXPECT_CALL(*reader, getAllProperties());

  auto writer = std::make_unique<StrictMock<MockWriter>>();
  EXPECT_CALL(*writer, write(ElementsAreArray(kExpectedOutput)));

  ClientRepository client_repo{std::move(reader), std::move(writer),
                               *config_service_};

  ClientRepository::ClientId id = client_repo.save(kClient);

  EXPECT_EQ(id, 1);
}

TEST_F(ClientRepositoryTests, Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const std::vector<Property> kExpectedOutput =
      MakeProperties({1, "Foo", "foo@example.com"});

  auto reader = std::make_unique<StrictMock<MockReader>>();
  EXPECT_CALL(*reader, getAllProperties());

  auto writer = std::make_unique<StrictMock<MockWriter>>();
  EXPECT_CALL(*writer, write(ElementsAreArray(kExpectedOutput)));

  ClientRepository client_repo{std::move(reader), std::move(writer),
                               *config_service_};

  const Client kClient{"Foo", "foo@example.com"};
  ClientRepository::ClientId id = client_repo.save(kClient);

  EXPECT_EQ(id, 1);
}

TEST_F(ClientRepositoryTests, GetAll_OneClientInStorage_ReturnsThatClient) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kStoredProperties = MakeProperties(kClient);

  ClientRepository client_repo = MakeReadOnlyRepository(kStoredProperties);

  const std::vector<Client>& clients = client_repo.getAll();

  EXPECT_THAT(clients, ElementsAre(kClient));
}

TEST_F(ClientRepositoryTests, GetById_OneClientInStorage_ReturnsThatClient) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kStoredProperties = MakeProperties(kClient);

  ClientRepository client_repo = MakeReadOnlyRepository(kStoredProperties);

  std::optional<Client> client = client_repo.getById(1);

  ASSERT_TRUE(client.has_value());
  ASSERT_EQ(client.value(), kClient);
}

TEST_F(ClientRepositoryTests, GetById_EmptyStorage_ReturnsEmptyOptional) {
  ClientRepository client_repo = MakeReadOnlyRepository({});

  std::optional<Client> client = client_repo.getById(1);

  ASSERT_FALSE(client.has_value());
}
