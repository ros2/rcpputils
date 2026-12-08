// Copyright 2019 Open Source Robotics Foundation, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

/*! \file find_and_replace.hpp
 * \brief Find and replace functionality for std::strings
 */

#ifndef RCPPUTILS__FIND_AND_REPLACE_HPP_
#define RCPPUTILS__FIND_AND_REPLACE_HPP_

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace rcpputils
{

/// Find and replace all instances of a string with another string.
/**
 * \param[in] input The input string.
 * \param[in] find The substring to replace.
 * \param[in] replace The string to substitute for each occurrence of `find`.
 * \return A copy of the input string with all instances of the string `find` replaced with the
 *   string `replace`.
 */
template<
  class CharT,
  class Traits = std::char_traits<CharT>,
  class Allocator = std::allocator<CharT>
>
std::basic_string<CharT, Traits, Allocator>
find_and_replace(
  const std::basic_string<CharT, Traits, Allocator> & input,
  const std::basic_string<CharT, Traits, Allocator> & find,
  const std::basic_string<CharT, Traits, Allocator> & replace)
{
  std::basic_string<CharT, Traits, Allocator> output = input;
  const std::size_t find_len = find.length();
  const std::size_t replace_len = replace.length();
  if (find == replace) {
    return output;
  }
  if (0u == find_len) {
    return output;
  }
  std::size_t pos = output.find(find);
  while (pos != std::basic_string<CharT, Traits, Allocator>::npos) {
    output.replace(pos, find_len, replace);
    pos = output.find(find, pos + replace_len);
  }
  return output;
}

namespace detail
{

/// Turn character arrays and pointers into std::basic_string, and pass anything else through.
template<typename StringLikeT>
decltype(auto)
normalize_to_basic_string(StringLikeT && string_like)
{
  using DecayedT = std::decay_t<StringLikeT>;
  if constexpr (std::is_pointer_v<DecayedT>) {
    using CharT = std::remove_cv_t<std::remove_pointer_t<DecayedT>>;
    const CharT * pointer = string_like;
    if (pointer == nullptr) {
      throw std::invalid_argument("find_and_replace: null string");
    }
    return std::basic_string<CharT>(pointer);
  } else {
    return std::forward<StringLikeT>(string_like);
  }
}

}  // namespace detail

/// Find and replace all instances of a string with another string.
/**
 * \param[in] input The input string.
 * \param[in] find The substring to replace.
 * \param[in] replace The string to substitute for each occurrence of `find`.
 * \return A copy of the input string with all instances of the string `find` replaced with the
 *   string `replace`.
 * \throw std::invalid_argument if a character pointer is null.
 */
template<typename InputT, typename FindT, typename ReplaceT>
auto
find_and_replace(
  InputT && input,
  FindT && find,
  ReplaceT && replace)
{
  auto input_str = detail::normalize_to_basic_string(input);
  return find_and_replace<typename decltype(input_str)::value_type>(
    input_str,
    detail::normalize_to_basic_string(find),
    detail::normalize_to_basic_string(replace));
}

}  // namespace rcpputils

#endif  // RCPPUTILS__FIND_AND_REPLACE_HPP_
