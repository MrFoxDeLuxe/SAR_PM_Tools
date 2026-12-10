cmake_minimum_required(VERSION 3.21)
project(SAR_PM_Tools LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 COMPONENTS Core Gui Widgets Concurrent REQUIRED)

set(PROJECT_SOURCES
    src/main.cpp
    src/PMTools.cpp
    src/PMToolsUI.h
    src/PMHelpMethods.h
    src/PMTools.h
)

add_executable(${PROJECT_NAME} WIN32 ${PROJECT_SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Concurrent
)

if(MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE "$<$<CONFIG:Release>:/PDBALTPATH:%_PDB%>")
endif()

if(WIN32)
    set(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS_NO_WARNINGS TRUE)
    include(InstallRequiredSystemLibraries)

    get_target_property(_qt5_core Qt5::Core IMPORTED_LOCATION_RELEASE)
    cmake_path(GET _qt5_core PARENT_PATH _qt5_bin)
    find_program(WINDEPLOYQT_EXE windeployqt HINTS "${_qt5_bin}" "${_qt5_bin}/../tools/qt5/bin" NO_DEFAULT_PATH)

    set(DEPLOY_DIR "${CMAKE_BINARY_DIR}/sar-pm-tools-windows-x64-release")
    set(DEPLOY_ARCHIVE "${CMAKE_BINARY_DIR}/sar-pm-tools-windows-x64-release.zip")

    install(TARGETS ${PROJECT_NAME}
        RUNTIME_DEPENDENCY_SET app_deps
        RUNTIME DESTINATION .
    )
    install(RUNTIME_DEPENDENCY_SET app_deps
        DIRECTORIES "${_qt5_bin}"
        PRE_EXCLUDE_REGEXES "api-ms-.*" "ext-ms-.*"
        POST_EXCLUDE_REGEXES ".*[Ww][Ii][Nn][Dd][Oo][Ww][Ss].[Ss][Yy][Ss][Tt][Ee][Mm]32.*"
        DESTINATION .
    )
    install(FILES ${CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS} DESTINATION .)

    install(FILES
        "${CMAKE_SOURCE_DIR}/LICENSE"
        "${CMAKE_SOURCE_DIR}/LICENSE.LGPLv3"
        DESTINATION .
    )

    add_custom_target(package_release
        COMMAND ${CMAKE_COMMAND} -E rm -rf "${DEPLOY_DIR}" "${DEPLOY_ARCHIVE}"
        
        COMMAND ${CMAKE_COMMAND} --install "${CMAKE_BINARY_DIR}" --config Release --prefix "${DEPLOY_DIR}"
        
        COMMAND "${WINDEPLOYQT_EXE}" --release --no-translations --no-compiler-runtime "${DEPLOY_DIR}/$<TARGET_FILE_NAME:${PROJECT_NAME}>"
        
        COMMAND ${CMAKE_COMMAND} -E tar "cf" "${DEPLOY_ARCHIVE}" --format=zip "${DEPLOY_DIR}"
        COMMAND ${CMAKE_COMMAND} -E rm -rf "${DEPLOY_DIR}"

        DEPENDS ${PROJECT_NAME}
        COMMENT "Packaging the release into sar-pm-tools-windows-x64-release.zip..."
    )
endif()