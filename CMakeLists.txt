cmake_minimum_required(VERSION 3.16)
project(db_cpp LANGUAGES CXX)

# Trouver Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Configuration manuelle de MySQL pour Windows/MingW
set(MYSQL_ROOT "C:/Program Files/MySQL/MySQL Server 8.0")
# OU selon votre installation MySQL
# set(MYSQL_ROOT "C:/Program Files/MySQL/MySQL Server 8.1")

find_path(MYSQL_INCLUDE_DIR
    NAMES mysql.h
    PATHS
    "${MYSQL_ROOT}/include"
    "C:/mysql/include"
    "$ENV{MYSQL_DIR}/include"
)

find_library(MYSQL_LIBRARY
    NAMES libmysql libmysqlclient mysqlclient
    PATHS
    "${MYSQL_ROOT}/lib"
    "C:/mysql/lib"
    "$ENV{MYSQL_DIR}/lib"
)

# Vérifier si MySQL est trouvé
if(MYSQL_INCLUDE_DIR AND MYSQL_LIBRARY)
    message(STATUS "MySQL trouvé: ${MYSQL_INCLUDE_DIR}, ${MYSQL_LIBRARY}")
    set(MySQL_FOUND TRUE)
    set(MySQL_LIBRARIES ${MYSQL_LIBRARY})
    set(MySQL_INCLUDE_DIRS ${MYSQL_INCLUDE_DIR})
else()
    message(WARNING "MySQL non trouvé. Vérifiez le chemin d'installation.")
    # Optionnel : télécharger automatiquement les bibliothèques
    # include(FetchContent)
endif()

qt_standard_project_setup()

# Définir les standards C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ajouter les sources
qt_add_executable(db_cpp
    main.cpp
    src/Database.cpp
    src/Database.h
    src/passwordhasher.h src/passwordhasher.cpp
    src/user.h src/user.cpp
    src/loginwindow.h src/loginwindow.cpp
    src/userslistwindow.h src/userslistwindow.cpp
    src/usereditdialog.h src/usereditdialog.cpp
    src/profilewindow.h src/profilewindow.cpp
    src/mainwindow.h src/mainwindow.cpp
)

# Inclure les répertoires
target_include_directories(db_cpp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${MYSQL_INCLUDE_DIR}
)

# Liens
target_link_libraries(db_cpp PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Sql
    ${MYSQL_LIBRARY}
)

# Copier la DLL MySQL lors de la construction
if(WIN32 AND MYSQL_LIBRARY)
    get_filename_component(MYSQL_DLL_DIR "${MYSQL_LIBRARY}" DIRECTORY)
    add_custom_command(TARGET db_cpp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${MYSQL_DLL_DIR}/libmysql.dll"
        $<TARGET_FILE_DIR:db_cpp>
    )
endif()
