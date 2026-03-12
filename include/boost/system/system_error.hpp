#ifndef BOOST_SYSTEM_SYSTEM_ERROR_HPP
#define BOOST_SYSTEM_SYSTEM_ERROR_HPP

// Copyright Beman Dawes 2006
// Copyright Peter Dimov 2021
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#if defined(BOOST_USE_MODULES) && !defined(BOOST_SYSTEM_INTERFACE_UNIT)

#ifndef BOOST_IN_MODULE_PURVIEW
import boost.system;
#endif

#else

#include <boost/system/detail/config.hpp>
#include <boost/system/errc.hpp>
#include <boost/system/detail/error_code.hpp>
#include <boost/config/std/string.hpp>
#include <boost/config/std/stdexcept.hpp>
#include <boost/config/std/cassert.hpp>

namespace boost
{
namespace system
{

BOOST_SYSTEM_MODULE_EXPORT class BOOST_SYMBOL_VISIBLE system_error: public std::runtime_error
{
private:

    error_code code_;

public:

    inline explicit system_error( error_code const & ec ):
        std::runtime_error( ec.what() ), code_( ec ) {}

    inline system_error( error_code const & ec, std::string const & prefix ):
        std::runtime_error( prefix + ": " + ec.what() ), code_( ec ) {}

    inline system_error( error_code const & ec, char const * prefix ):
        std::runtime_error( std::string( prefix ) + ": " + ec.what() ), code_( ec ) {}

    inline system_error( int ev, error_category const & ecat ):
        std::runtime_error( error_code( ev, ecat ).what() ), code_( ev, ecat ) {}

    inline system_error( int ev, error_category const & ecat, std::string const & prefix ):
        std::runtime_error( prefix + ": " + error_code( ev, ecat ).what() ), code_( ev, ecat ) {}

    inline system_error( int ev, error_category const & ecat, char const * prefix ):
        std::runtime_error( std::string( prefix ) + ": " + error_code( ev, ecat ).what() ), code_( ev, ecat ) {}

    inline error_code code() const noexcept
    {
        return code_;
    }
};

} // namespace system
} // namespace boost

#endif // BOOST_USE_MODULES

#endif // BOOST_SYSTEM_SYSTEM_ERROR_HPP
