#include "services/id-csv-service.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <utility>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Property.h"

constexpr std::string_view kCurrentIdColumn = "current_id";

IdCsvService::IdCsvService(const csv::Reader& reader,
                           std::unique_ptr<csv::Writer> writer)
    : csv_writer_(std::move(writer)) {
  for (const Property& property : reader.getAllProperties()) {
    if (property.getFieldName() == kCurrentIdColumn) {
      int element = std::stoi(property.getValues().at(0));
      current_id_ = element;
      break;
    }
  }
}

IdCsvService::~IdCsvService() { IdCsvService::save(); }

int IdCsvService::getNextId() {
  int next_id = current_id_ + 1;
  current_id_ = next_id;

  return next_id;
}

void IdCsvService::save() {
  Property property(kCurrentIdColumn, {std::to_string(current_id_)});

  csv_writer_->eraseAndWrite({property});
}
