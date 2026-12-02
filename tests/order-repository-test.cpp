#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <memory>
#include <utility>
#include <vector>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "mocks/mock-id-service.h"
#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"
#include "repositories/OrderRepository.h"
#include "repositories/ProductsRepository.h"
#include "repositories/client-csv-repository.hpp"

namespace {

namespace fs = std::filesystem;

using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

std::vector<Property> MakeProperties(const std::string& id,
                                     const std::string& order_id) {
  return {{"id", {id}}, {"client_id", {order_id}}};
}

class OrderRepositoryTests : public ::testing::Test {
 protected:
  static inline fs::path dir_;
  static inline std::string client_file_;
  static inline std::string product_file_;

  static void SetUpTestSuite() {
    dir_ = fs::path(::testing::TempDir()) / "marketplace_erp_tui_tests";

    std::error_code ec;
    fs::create_directories(dir_, ec);
    ASSERT_FALSE(ec) << "Cannot create " << dir_ << ": " << ec.message();

    client_file_ = dir_ / "clients-test.csv";
    product_file_ = dir_ / "products-test.csv";
  }

  static void TearDownTestSuite() {
    std::error_code ec;
    fs::remove_all(dir_, ec);
  }

  void ExpectEmptyStorage() const { ExpectStorage({}); }

  void ExpectWriteOfOrderWith(const std::string& id,
                              const std::string& order_id) const {
    EXPECT_CALL(*writer_,
                write(ElementsAreArray(MakeProperties(id, order_id))));
  }

  void ExpectNextId(OrderRepository::OrderId id) const {
    EXPECT_CALL(*id_service_, getNextId()).WillOnce(Return(id));
  }

  OrderRepository CreateRepository() {
    return OrderRepository{std::move(reader_), std::move(writer_), client_repo_,
                           *products_repo_, id_service_};
  }

 private:
  void ExpectStorage(std::vector<Property>&& stored) const {
    EXPECT_CALL(*reader_, getAllProperties())
        .WillOnce(Return(std::move(stored)));
  }

  std::unique_ptr<StrictMock<MockReader>> reader_ =
      std::make_unique<StrictMock<MockReader>>();

  std::unique_ptr<StrictMock<MockWriter>> writer_ =
      std::make_unique<StrictMock<MockWriter>>();

  std::shared_ptr<StrictMock<MockIdService>> id_service_ =
      std::make_shared<StrictMock<MockIdService>>();

  std::shared_ptr<ClientCsvRepository> client_repo_ =
      std::make_shared<ClientCsvRepository>(
          std::make_unique<csv::FileReader>(client_file_),
          std::make_unique<csv::FileWriter>(client_file_), id_service_);

  std::unique_ptr<ProductsRepository> products_repo_ =
      std::make_unique<ProductsRepository>(
          std::make_unique<csv::FileReader>(product_file_),
          std::make_unique<csv::FileWriter>(product_file_));
};

}  // namespace

TEST_F(OrderRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  ExpectEmptyStorage();
  ExpectWriteOfOrderWith("200", "100");
  OrderRepository repository = CreateRepository();

  const Client client{100, "Foo", "foo@example.com"};
  const std::vector<Product> products = {{"playstation", 1}, {"tv", 1}};
  const Order order{200, client, products};

  const OrderRepository::OrderId id = repository.save(order);

  ASSERT_EQ(id, 200);
}

TEST_F(OrderRepositoryTests, Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  ExpectEmptyStorage();
  ExpectNextId(1);
  ExpectWriteOfOrderWith("1", "100");
  OrderRepository repository = CreateRepository();

  const Client client{100, "Foo", "foo@example.com"};
  const std::vector<Product> products = {{"playstation", 1}, {"tv", 1}};
  const Order order{client, products};

  const OrderRepository::OrderId id = repository.save(order);

  ASSERT_EQ(id, 1);
}
