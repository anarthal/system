// Copyright 2026 Ruben Perez
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

module;

#include <cstring> // strerror_r
#include <boost/config.hpp>
#include <boost/config/workaround.hpp>
#include <boost/assert.hpp>
#include <boost/throw_exception.hpp>
#include <boost/system/detail/cerrno.hpp>
#include <boost/config/disable_module_warnings.hpp>

export module boost.system;

import std;
import boost.mp11;
import boost.variant2;
import boost.compat;

#define BOOST_SYSTEM_INTERFACE_UNIT
#define BOOST_IN_MODULE_PURVIEW

#include <boost/system.hpp>
#include <boost/system/linux_error.hpp>
#include <boost/system/windows_error.hpp>
