# Copyright 2018-2021 Peter Dimov
# Distributed under the Boost Software License, Version 1.0.
# https://www.boost.org/LICENSE_1_0.txt

# We support CMake 3.8, but prefer 4.3 policies and behavior
cmake_minimum_required(VERSION 3.8...4.3)

project(boost_system VERSION "${BOOST_SUPERPROJECT_VERSION}" LANGUAGES CXX)

if(BOOST_USE_MODULES)
  add_library(boost_system STATIC)
  target_sources(boost_system PUBLIC FILE_SET CXX_MODULES BASE_DIRS modules FILES modules/boost_system.cppm)
  set(__scope PUBLIC)
  target_compile_features(boost_system PUBLIC cxx_std_23)
  set_target_properties(boost_system PROPERTIES CXX_MODULE_STD 1)
  target_compile_definitions(boost_system PUBLIC BOOST_USE_MODULES)
else()
  add_library(boost_system INTERFACE)
  target_compile_features(boost_system INTERFACE cxx_std_11)
  target_include_directories(boost_system INTERFACE include)
  set(__scope INTERFACE)
endif()

add_library(Boost::system ALIAS boost_system)

# -----------------------------------------------------------------------------
# Use FILE_SET headers
# -----------------------------------------------------------------------------
# Note: usable starting with cmake v3.23
if(NOT CMAKE_VERSION VERSION_LESS 3.23)
  target_sources(
    boost_system
    PUBLIC
      FILE_SET headers_public
        TYPE HEADERS
        BASE_DIRS include
        FILES
          include/boost/cerrno.hpp
          include/boost/system.hpp
          include/boost/system/api_config.hpp
          include/boost/system/config.hpp
          include/boost/system/detail/append_int.hpp
          include/boost/system/detail/cerrno.hpp
          include/boost/system/detail/config.hpp
          include/boost/system/detail/enable_if.hpp
          include/boost/system/detail/errc.hpp
          include/boost/system/detail/error_category.hpp
          include/boost/system/detail/error_category_impl.hpp
          include/boost/system/detail/error_code.hpp
          include/boost/system/detail/error_condition.hpp
          include/boost/system/detail/generic_category.hpp
          include/boost/system/detail/generic_category_message.hpp
          include/boost/system/detail/interop_category.hpp
          include/boost/system/detail/is_aggregate.hpp
          include/boost/system/detail/is_same.hpp
          include/boost/system/detail/mutex.hpp
          include/boost/system/detail/snprintf.hpp
          include/boost/system/detail/std_category.hpp
          include/boost/system/detail/std_category_impl.hpp
          include/boost/system/detail/system_category.hpp
          include/boost/system/detail/system_category_condition_win32.hpp
          include/boost/system/detail/system_category_impl.hpp
          include/boost/system/detail/system_category_message.hpp
          include/boost/system/detail/system_category_message_win32.hpp
          include/boost/system/detail/throws.hpp
          include/boost/system/errc.hpp
          include/boost/system/error_category.hpp
          include/boost/system/error_code.hpp
          include/boost/system/error_condition.hpp
          include/boost/system/generic_category.hpp
          include/boost/system/is_error_code_enum.hpp
          include/boost/system/is_error_condition_enum.hpp
          include/boost/system/linux_error.hpp
          include/boost/system/result.hpp
          include/boost/system/system_category.hpp
          include/boost/system/system_error.hpp
          include/boost/system/unwrap_and_invoke.hpp
          include/boost/system/windows_error.hpp
  )
endif()

target_link_libraries(boost_system
  ${__scope}
    Boost::assert
    Boost::compat
    Boost::config
    Boost::throw_exception
    Boost::variant2
    Boost::winapi
)

if(NOT CMAKE_VERSION VERSION_LESS 3.19 AND CMAKE_GENERATOR MATCHES "Visual Studio")

  file(GLOB_RECURSE boost_system_IDEFILES CONFIGURE_DEPENDS include/*.hpp)
  source_group(TREE ${PROJECT_SOURCE_DIR}/include FILES ${boost_system_IDEFILES} PREFIX "Header Files")
  list(APPEND boost_system_IDEFILES extra/boost_system.natvis)
  target_sources(boost_system PRIVATE ${boost_system_IDEFILES})

endif()

if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test/CMakeLists.txt")

  add_subdirectory(test)

endif()
