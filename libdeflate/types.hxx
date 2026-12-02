// Copyright (c) the IW4x authors (see the AUTHORS file).
// SPDX-License-Identifier: GPL-3.0-only WITH AdditionRef-IW4x-Exception-1.1

#pragma once

#include <format>
#include <cstddef>   // size_t
#include <utility>   // forward()
#include <concepts>  // derived_from
#include <exception> // exception
#include <stdexcept> // logic_error, invalid_argument, runtime_error, etc

namespace deflate
{
  // Standard exception with the message formatted from the arguments, for
  // example:
  //
  // throw invalid_argument ("invalid block type {}", t);
  //
  // Note that an alias below doesn't match the std:: exception that the
  // standard library throws. So catch the std:: type unless only we can
  // throw it.
  //
  template <std::derived_from<std::exception> E>
  class formattable_exception: public E
  {
  public:
    template <std::formattable<char>... A>
    explicit
    formattable_exception (std::format_string<A...> f, A&&... a)
      : E (std::format (f, std::forward<A> (a)...)) {}
  };

  using logic_error      = formattable_exception<std::logic_error>;
  using invalid_argument = formattable_exception<std::invalid_argument>;
  using domain_error     = formattable_exception<std::domain_error>;
  using length_error     = formattable_exception<std::length_error>;
  using out_of_range     = formattable_exception<std::out_of_range>;
  using runtime_error    = formattable_exception<std::runtime_error>;
  using range_error      = formattable_exception<std::range_error>;
  using overflow_error   = formattable_exception<std::overflow_error>;
  using underflow_error  = formattable_exception<std::underflow_error>;

  // Compressed data that doesn't conform to the deflate format, with the
  // description of the fault as the message. For example:
  //
  // throw invalid_data ("invalid block type {}", t);
  //
  // Note that the class has only inline members and so isn't exported (see
  // export.hxx for the reason).
  //
  class invalid_data: public invalid_argument
  {
  public:
    using formattable_exception::formattable_exception;
  };

  // Number of bytes that a step of the compressor or decompressor took from
  // its input and wrote to its output.
  //
  struct progress
  {
    std::size_t consumed;
    std::size_t produced;
  };
}
