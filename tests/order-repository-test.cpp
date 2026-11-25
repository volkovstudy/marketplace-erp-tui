#include <gtest/gtest.h>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "file-services/ConfigurationService.h"
#include "repositories/ClientRepository.h"
#include "repositories/OrderRepository.h"
#include "repositories/ProductsRepository.h"

namespace {

namespace fs = std::filesystem;

class OrderRepositoryTests : public ::testing::Test {
 public:
  std::unique_ptr<ClientRepository> client_repo_;
  std::unique_ptr<ProductsRepository> products_repo_;
  std::unique_ptr<ConfigurationService> config_service_;

 protected:
  static inline fs::path dir_;
  static inline std::string order_file_;
  static inline std::string client_file_;
  static inline std::string product_file_;
  static inline std::string config_file_;

  static void SetUpTestSuite() {
    dir_ = fs::path(::testing::TempDir()) / "marketplace_erp_tui_tests";

    std::error_code ec;
    fs::create_directories(dir_, ec);
    ASSERT_FALSE(ec) << "Cannot create " << dir_ << ": " << ec.message();

    order_file_ = dir_ / "orders-test.csv";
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
};

}  // namespace

TEST_F(OrderRepositoryTests, writeOrderToFile) {
  OrderRepository order_repo(std::make_unique<csv::FileReader>(order_file_),
                             std::make_unique<csv::FileWriter>(order_file_),
                             *client_repo_, *products_repo_, *config_service_);

  Client client(2, "client for order testing", "order.testing@example.com");
  client_repo_->save(client);

  std::vector<Product> products;
  products.emplace_back("playstation", 1);
  products.emplace_back("tv", 1);

  Order order(2, client, products);

  order_repo.save(order);
}

TEST_F(OrderRepositoryTests, getAllOrdersFromFile) {
  OrderRepository order_repo(std::make_unique<csv::FileReader>(order_file_),
                             std::make_unique<csv::FileWriter>(order_file_),
                             *client_repo_, *products_repo_, *config_service_);

  const std::vector<Order>& orders = order_repo.getAll();

  ASSERT_FALSE(orders.empty());
}
