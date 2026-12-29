# CMake build script for the wxPdfDocument library
#
# This file is covered by the same licence as the entire wxpdfdoc package.
#
# It is primarily meant for embedding wxPdfDocument into other CMake projects with
# add_subdirectory() or FetchContent. Link the target wxpdfdoc::wxpdfdoc, which brings the include
# directories, the compile definitions and the wxWidgets libraries it needs along:
#
#   add_subdirectory(wxpdfdoc)
#   target_link_libraries(myapp PRIVATE wxpdfdoc::wxpdfdoc)
#
# If the project builds wxWidgets itself, it has to add it before wxPdfDocument, which then uses
# the targets wx::core etc. Otherwise an installed wxWidgets is searched for.

cmake_minimum_required(VERSION 3.16...3.31)
project(wxpdfdoc LANGUAGES C CXX)

if(DEFINED BUILD_SHARED_LIBS)
  set(WXPDFDOC_BUILD_SHARED_DEFAULT ${BUILD_SHARED_LIBS})
else()
  set(WXPDFDOC_BUILD_SHARED_DEFAULT OFF)
endif()
option(WXPDFDOC_BUILD_SHARED "Build wxPdfDocument as a shared library" ${WXPDFDOC_BUILD_SHARED_DEFAULT})

# wxWidgets

if(NOT TARGET wx::core AND NOT TARGET wx::mono)
  # Make the imported targets visible to the parent project, too (CMake 3.24 or later)
  set(CMAKE_FIND_PACKAGE_TARGETS_GLOBAL ON)
  # The CMake package of wxWidgets, or else wx-config or the usual directories on Windows
  find_package(wxWidgets QUIET CONFIG COMPONENTS core base xml)
  if(NOT TARGET wx::core)
    find_package(wxWidgets REQUIRED COMPONENTS core base xml)
  endif()
endif()

# Bundled WOFF2 library with the Brotli decoder

set(WOFF2_DIR ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/woff2)
file(GLOB BROTLI_SOURCES CONFIGURE_DEPENDS
  ${WOFF2_DIR}/brotli/common/*.c
  ${WOFF2_DIR}/brotli/dec/*.c
)
add_library(wxpdfdoc_woff2 STATIC
  ${BROTLI_SOURCES}
  ${WOFF2_DIR}/src/table_tags.cc
  ${WOFF2_DIR}/src/variable_length.cc
  ${WOFF2_DIR}/src/woff2_common.cc
  ${WOFF2_DIR}/src/woff2_dec.cc
  ${WOFF2_DIR}/src/woff2_out.cc
)
target_include_directories(wxpdfdoc_woff2
  PUBLIC ${WOFF2_DIR}/include
  PRIVATE ${WOFF2_DIR}/src ${WOFF2_DIR}/brotli/include
)
target_compile_features(wxpdfdoc_woff2 PRIVATE cxx_std_11)

# Bundled Zint library

set(ZINT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/zint/backend)
file(GLOB ZINT_SOURCES CONFIGURE_DEPENDS ${ZINT_DIR}/*.c)
add_library(wxpdfdoc_zint STATIC ${ZINT_SOURCES})
target_compile_definitions(wxpdfdoc_zint PRIVATE ZINT_NO_PNG)
target_include_directories(wxpdfdoc_zint PUBLIC ${ZINT_DIR} ${ZINT_DIR}/fonts)

# wxPdfDocument

file(GLOB WXPDFDOC_SOURCES CONFIGURE_DEPENDS
  src/*.cpp
  src/crypto/*.cpp
  src/woff/*.cpp
)
if(WXPDFDOC_BUILD_SHARED)
  add_library(wxpdfdoc SHARED ${WXPDFDOC_SOURCES})
  target_compile_definitions(wxpdfdoc
    PRIVATE WXMAKINGDLL_PDFDOC
    INTERFACE WXUSINGDLL_PDFDOC
  )
  set_target_properties(wxpdfdoc_woff2 wxpdfdoc_zint PROPERTIES POSITION_INDEPENDENT_CODE ON)
  if(WIN32)
    enable_language(RC)
    target_sources(wxpdfdoc PRIVATE src/pdfdoc_version.rc)
    target_compile_definitions(wxpdfdoc PRIVATE PDFDOC_DLLNAME=wxpdfdoc)
  else()
    set_target_properties(wxpdfdoc PROPERTIES
      CXX_VISIBILITY_PRESET hidden
      VISIBILITY_INLINES_HIDDEN ON
    )
    target_compile_definitions(wxpdfdoc PRIVATE WXPDFDOC_HAVE_VISIBILITY)
  endif()
else()
  add_library(wxpdfdoc STATIC ${WXPDFDOC_SOURCES})
  target_compile_definitions(wxpdfdoc
    PRIVATE WXMAKINGLIB_PDFDOC
    INTERFACE WXUSINGLIB_PDFDOC
  )
endif()
add_library(wxpdfdoc::wxpdfdoc ALIAS wxpdfdoc)

target_include_directories(wxpdfdoc PUBLIC include)
target_compile_features(wxpdfdoc PUBLIC cxx_std_11)
if(MSVC)
  target_compile_definitions(wxpdfdoc PRIVATE
    _CRT_SECURE_NO_WARNINGS
    _CRT_SECURE_NO_DEPRECATE
    _CRT_NONSTDC_NO_DEPRECATE
  )
endif()

target_link_libraries(wxpdfdoc PRIVATE wxpdfdoc_woff2 wxpdfdoc_zint)
if(TARGET wx::core)
  target_link_libraries(wxpdfdoc PUBLIC wx::xml wx::core wx::base)
elseif(TARGET wx::mono)
  target_link_libraries(wxpdfdoc PUBLIC wx::mono)
else()
  target_include_directories(wxpdfdoc SYSTEM PUBLIC ${wxWidgets_INCLUDE_DIRS})
  target_compile_definitions(wxpdfdoc PUBLIC
    ${wxWidgets_DEFINITIONS}
    $<$<CONFIG:Debug>:${wxWidgets_DEFINITIONS_DEBUG}>
  )
  target_compile_options(wxpdfdoc PUBLIC ${wxWidgets_CXX_FLAGS})
  target_link_directories(wxpdfdoc PUBLIC ${wxWidgets_LIBRARY_DIRS})
  target_link_libraries(wxpdfdoc PUBLIC ${wxWidgets_LIBRARIES})
endif()

if(APPLE)
  target_link_libraries(wxpdfdoc PRIVATE "-framework Security")
elseif(UNIX)
  # With wxGTK, Fontconfig is needed as well, see src/pdffontmanager.cpp
  find_package(Fontconfig REQUIRED)
  target_link_libraries(wxpdfdoc PRIVATE Fontconfig::Fontconfig)
endif()
