#include <gtest/gtest.h>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "repositories/ProductsRepository.h"

namespace {

namespace fs = std::filesystem;

class ProductsRepositoryTests : public ::testing::Test {
 protected:
  static inline std::string file_;

  static void SetUpTestSuite() {
    file_ = fs::path(::testing::TempDir()) / "products-test.csv";
  }

  static void TearDownTestSuite() {
    std::error_code ec;
    fs::remove_all(file_, ec);
  }
};

}  // namespace

TEST_F(ProductsRepositoryTests, writeProductsToFile) {
  ProductsRepository productsRepository(
      std::make_unique<csv::FileReader>(file_),
      std::make_unique<csv::FileWriter>(file_));

  std::vector<Product> products;
  products.emplace_back("tomato", 10);
  products.emplace_back("cucumbers", 3);
  products.emplace_back("tv", 1);

  productsRepository.save(products, 1);
}

TEST_F(ProductsRepositoryTests, getAllProductsForSpecificOrderFromFile) {
  ProductsRepository productsRepository(
      std::make_unique<csv::FileReader>(file_),
      std::make_unique<csv::FileWriter>(file_));

  std::vector<Product> products = productsRepository.getForOrderId(1);

  ASSERT_FALSE(products.empty());
}
