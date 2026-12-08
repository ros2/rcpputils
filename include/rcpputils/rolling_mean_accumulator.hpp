// Copyright 2020 PAL Robotics S.L.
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

/*
 * Author: Víctor López
 */

#ifndef RCPPUTILS__ROLLING_MEAN_ACCUMULATOR_HPP_
#define RCPPUTILS__ROLLING_MEAN_ACCUMULATOR_HPP_

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace rcpputils
{

/// Computes the mean of the last accumulated elements.
/**
 * This is a simplified version of boost's rolling mean accumulator,
 * written to avoid dragging in boost dependencies.
 */
template<typename T>
class RollingMeanAccumulator
{
public:
  /**
   * Constructs the rolling mean accumulator with a specified window size.
   *
   * \param[in] rolling_window_size The unsigned integral length of the accumulator's window length.
   */
  explicit RollingMeanAccumulator(size_t rolling_window_size)
  : buffer_(rolling_window_size, 0.0),
    next_insert_(0),
    sum_(0.0),
    buffer_filled_(false)
  {
    if (rolling_window_size == 0) {
      throw std::invalid_argument("rolling_window_size must be greater than zero");
    }
  }

  /**
   * Collects the provided value in the accumulator's buffer.
   *
   * \param[in] val The value to accumulate.
   */
  void
  accumulate(T val)
  {
    sum_ -= buffer_[next_insert_];
    sum_ += val;
    buffer_[next_insert_] = val;
    next_insert_++;
    buffer_filled_ |= next_insert_ >= buffer_.size();
    next_insert_ = next_insert_ % buffer_.size();
  }

  /**
   * Calculates the rolling mean accumulated insofar.
   *
   * \return Rolling mean of the accumulated values.
   * \throw std::runtime_error if nothing has been accumulated.
   */
  T
  getRollingMean() const
  {
    size_t valid_data_count = buffer_filled_ * buffer_.size() + !buffer_filled_ * next_insert_;
    if (valid_data_count == 0) {
      throw std::runtime_error("no values have been accumulated");
    }
    if constexpr (std::is_integral_v<T>) {
      // Dividing a signed sum by size_t would convert the sum to unsigned
      return static_cast<T>(sum_ / static_cast<SumT>(valid_data_count));
    } else {
      return sum_ / valid_data_count;
    }
  }

private:
  // Integer sums are widened so they don't overflow T
  using SumT = std::conditional_t<std::is_integral_v<T>,
      std::conditional_t<std::is_signed_v<T>, std::intmax_t, std::uintmax_t>, T>;

  std::vector<T> buffer_;
  size_t next_insert_;
  SumT sum_;
  bool buffer_filled_;
};

}  // namespace rcpputils

#endif  // RCPPUTILS__ROLLING_MEAN_ACCUMULATOR_HPP_
