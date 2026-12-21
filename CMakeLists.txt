cmake_minimum_required(VERSION 3.20)
project(cosmetic_store_management LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(STORE_SOURCES
    src/Admin.cpp
    src/AdminList.cpp
    src/AdminOperations.cpp
    src/Customer.cpp
    src/CustomerList.cpp
    src/CustomerOperations.cpp
    src/DateValidator.cpp
    src/FileManager.cpp
    src/OrderOperations.cpp
    src/Orders.cpp
    src/OrdersList.cpp
    src/Product.cpp
    src/ProductList.cpp
    src/StoreSystem.cpp
    src/TextIO.cpp
)

add_executable(cosmetic_store_management
    ${STORE_SOURCES}
    src/main.cpp
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/tests/LinkedListTests.cpp")
    add_executable(linked_list_tests
        src/Admin.cpp
        src/AdminList.cpp
        src/Customer.cpp
        src/CustomerList.cpp
        src/DateValidator.cpp
        src/Orders.cpp
        src/OrdersList.cpp
        src/Product.cpp
        src/ProductList.cpp
        src/tests/LinkedListTests.cpp
    )
    target_include_directories(linked_list_tests PRIVATE src)
    target_compile_definitions(linked_list_tests PRIVATE TEST_STORE_LISTS)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/tests/SystemTests.cpp")
    add_executable(system_tests
        ${STORE_SOURCES}
        src/tests/SystemTests.cpp
    )
    target_include_directories(system_tests PRIVATE src)
endif()

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(GTK3 gtk+-3.0)
    if(GTK3_FOUND)
        add_executable(cosmetic_store_gui WIN32
            ${STORE_SOURCES}
            src/StoreGUI.cpp
            src/gui_main.cpp
        )
        target_include_directories(cosmetic_store_gui PRIVATE src ${GTK3_INCLUDE_DIRS})
        target_link_libraries(cosmetic_store_gui PRIVATE ${GTK3_LIBRARIES})
        target_compile_options(cosmetic_store_gui PRIVATE ${GTK3_CFLAGS_OTHER})
    endif()
endif()
