#include "repositories/ProductsRepository.h"

#include <memory>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Order.h"
#include "models/Product.h"
#include "models/Property.h"
#include "utils/Utils.h"

ProductsRepository::ProductsRepository(std::unique_ptr<csv::Reader> reader,
                                       std::unique_ptr<csv::Writer> writer)
    : csv_reader_(std::move(reader)), csv_writer_(std::move(writer)) {}

std::vector<Product> ProductsRepository::getForOrderId(int id) const {
  std::vector<Property> data = csv_reader_->getAllProperties();

  if (data.empty()) return {};

  const auto& order_ids = utils::FindColumn("order_id", data).getValues();
  const auto& names = utils::FindColumn("name", data).getValues();
  const auto& amounts = utils::FindColumn("amount", data).getValues();

  return std::views::zip(order_ids, names, amounts) |
         std::views::filter([&id](auto row) {
           auto [order_id, name, amount] = row;
           return utils::MapStringToInt(order_id) == id;
         }) |
         std::views::transform([](auto row) {
           auto [order_id, name, amount] = row;
           return Product{name, utils::MapStringToInt(amount)};
         }) |
         std::ranges::to<std::vector>();
}

void ProductsRepository::save(const std::vector<Product>& products,
                              int order_id) {
  std::vector<std::string> names;
  names.reserve(products.size());

  std::vector<std::string> amounts;
  amounts.reserve(products.size());

  const std::vector ids(products.size(), std::to_string(order_id));

  for (const auto& product : products) {
    names.emplace_back(product.getName());
    amounts.emplace_back(std::to_string(product.getAmount()));
  }

  csv_writer_->write({{"name", names}, {"amount", amounts}, {"order_id", ids}});
}
