# Список исходных файлов
set(SOURCES
    main.cpp
    LinearSystemSolver.cpp
    ReportGenerator.cpp
)

# Создание исполняемого файла
add_executable(LinearSystemSolver ${SOURCES})

# Установка свойств целевого файла
target_include_directories(LinearSystemSolver PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Установка выходной директории
set_target_properties(LinearSystemSolver PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# Для Windows: отключение консольного окна (опционально)
if(WIN32 AND CMAKE_BUILD_TYPE STREQUAL "Release")
    set_target_properties(LinearSystemSolver PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()