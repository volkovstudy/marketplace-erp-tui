#include "file-services/ConfigurationService.h"

#include <memory>
#include <string>
#include <utility>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Property.h"

namespace {

const std::string kCurrentIdColumn = "current_id";

}  // namespace

ConfigurationService::ConfigurationService(const csv::Reader& reader,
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

ConfigurationService::~ConfigurationService() { save(); }

int ConfigurationService::getNextId() {
  int next_id = current_id_ + 1;
  current_id_ = next_id;

  return next_id;
}

void ConfigurationService::save() {
  Property property(kCurrentIdColumn, {std::to_string(current_id_)});

  csv_writer_->eraseAndWrite({property});
}
