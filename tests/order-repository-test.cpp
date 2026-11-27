#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <memory>
#include <utility>
#include <vector>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "file-services/ConfigurationService.h"
#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"
#include "repositories/ClientRepository.h"
#include "repositories/OrderRepository.h"
#include "repositories/ProductsRepository.h"

namespace {

namespace fs = std::filesystem;

using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

class OrderRepositoryTests : public ::testing::Test {
 public:
  std::unique_ptr<ClientRepository> client_repo_;
  std::unique_ptr<ProductsRepository> products_repo_;
  std::unique_ptr<ConfigurationService> config_service_;

 protected:
  static inline fs::path dir_;
  static inline std::string client_file_;
  static inline std::string product_file_;
  static inline std::string config_file_;

  static void SetUpTestSuite() {
    dir_ = fs::path(::testing::TempDir()) / "marketplace_erp_tui_tests";

    std::error_code ec;
    fs::create_directories(dir_, ec);
    ASSERT_FALSE(ec) << "Cannot create " << dir_ << ": " << ec.message();

    client_file_ = dir_ / "clients-test.csv";
    product_file_ = dir_ / "products-test.csv";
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

    client_repo_ = std::make_unique<ClientRepository>(
        std::make_unique<csv::FileReader>(client_file_),
        std::make_unique<csv::FileWriter>(client_file_), *config_service_);

    products_repo_ = std::make_unique<ProductsRepository>(
        std::make_unique<csv::FileReader>(product_file_),
        std::make_unique<csv::FileWriter>(product_file_));
  }

  void TearDown() override {
    client_repo_.reset();
    products_repo_.reset();
    config_service_.reset();
  }

  OrderRepository MakeRepository(const std::vector<Property>& stored,
                                 const std::vector<Property>& out,
                                 int write_attempts = 1) {
    auto reader = std::make_unique<StrictMock<MockReader>>();
    EXPECT_CALL(*reader, getAllProperties()).WillOnce(Return(stored));

    auto writer = std::make_unique<StrictMock<MockWriter>>();
    EXPECT_CALL(*writer, write(ElementsAreArray(out))).Times(write_attempts);

    return OrderRepository{std::move(reader), std::move(writer), *client_repo_,
                           *products_repo_, *config_service_};
  }
};

}  // namespace

TEST_F(OrderRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const std::vector<Property> kExpectedOut = {{"id", {"200"}},
                                              {"client_id", {"100"}}};

  OrderRepository order_repo = MakeRepository({}, kExpectedOut);

  const Client client(100, "Foo", "foo@example.com");
  const std::vector<Product> products = {{"playstation", 1}, {"tv", 1}};

  Order order{200, client, products};

  OrderRepository::OrderId id = order_repo.save(order);

  ASSERT_EQ(id, 200);
}

TEST_F(OrderRepositoryTests, Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const std::vector<Property> kExpectedOut = {{"id", {"1"}},
                                              {"client_id", {"100"}}};

  OrderRepository order_repo = MakeRepository({}, kExpectedOut);

  const Client client(100, "Foo", "foo@example.com");
  const std::vector<Product> products = {{"playstation", 1}, {"tv", 1}};

  Order order{client, products};

  OrderRepository::OrderId id = order_repo.save(order);

  ASSERT_EQ(id, 1);
}
