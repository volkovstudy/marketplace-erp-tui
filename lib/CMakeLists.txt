set(
    LIBRARY_SOURCES
    src/models/Client.cpp
    src/models/Order.cpp
    src/models/Product.cpp
    src/models/Property.cpp
    src/csv/file-reader.cpp
    src/csv/file-writer.cpp
    src/csv/utils.cpp
    src/services/id-csv-service.cpp
    src/repositories/client-csv-repository.cpp
    src/repositories/products-csv-repository.cpp
    src/repositories/orders-csv-repository.cpp
    src/table-printer/TablePrinter.cpp
    src/program-launcher/program-launcher.cpp
    src/program-launcher/dialogues/clients/clients-dialog.cpp
    src/program-launcher/dialogues/clients/clients-adding-dialog.cpp
    src/program-launcher/dialogues/orders/orders-dialog.cpp
    src/program-launcher/dialogues/orders/orders-adding-dialog.cpp
    src/utils/Utils.cpp
)

add_library(marketplace_erp_tui_lib ${LIBRARY_SOURCES})

target_include_directories(marketplace_erp_tui_lib PUBLIC include)
