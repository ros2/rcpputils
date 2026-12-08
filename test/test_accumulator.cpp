// Copyright 2020 PAL Robotics SL.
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

// To get M_PI on Windows.

#ifdef _MSC_VER
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif
#endif

#include <cmath>
#include <cstdint>
#include <stdexcept>

#include "gtest/gtest.h"

#include "rcpputils/rolling_mean_accumulator.hpp"

TEST(TestAccumulator, test_accumulator)
{
  constexpr double THRESHOLD = 1e-12;
  rcpputils::RollingMeanAccumulator<double> accum(4);

  accum.accumulate(1.);
  EXPECT_NEAR(1., accum.getRollingMean(), THRESHOLD);

  accum.accumulate(1.);
  EXPECT_NEAR(1., accum.getRollingMean(), THRESHOLD);

  accum.accumulate(5.);
  EXPECT_NEAR(7. / 3., accum.getRollingMean(), THRESHOLD);

  accum.accumulate(5.);
  EXPECT_NEAR(12. / 4., accum.getRollingMean(), THRESHOLD);

  // Start removing old values
  accum.accumulate(5.);
  EXPECT_NEAR(16. / 4., accum.getRollingMean(), THRESHOLD);

  accum.accumulate(5.);
  EXPECT_NEAR(20. / 4., accum.getRollingMean(), THRESHOLD);
}

TEST(TestAccumulator, spam_accumulator)
{
  constexpr double THRESHOLD = 1e-12;
  rcpputils::RollingMeanAccumulator<double> accum(10);
  for (int i = 0; i < 10000; ++i) {
    accum.accumulate(M_PI);
    EXPECT_NEAR(M_PI, accum.getRollingMean(), THRESHOLD);
  }
}

TEST(TestAccumulator, empty_window_throws)
{
  EXPECT_THROW(rcpputils::RollingMeanAccumulator<double>(0), std::invalid_argument);
}

TEST(TestAccumulator, negative_integers)
{
  rcpputils::RollingMeanAccumulator<int> accum(3);
  for (int i = 0; i < 3; ++i) {
    accum.accumulate(-3);
  }
  EXPECT_EQ(-3, accum.getRollingMean());
}

TEST(TestAccumulator, window_larger_than_element_type)
{
  rcpputils::RollingMeanAccumulator<int8_t> negative(200);
  rcpputils::RollingMeanAccumulator<int8_t> positive(200);
  for (int i = 0; i < 200; ++i) {
    negative.accumulate(-1);
    positive.accumulate(1);
  }
  EXPECT_EQ(-1, negative.getRollingMean());
  EXPECT_EQ(1, positive.getRollingMean());
}

TEST(TestAccumulator, mean_without_data_throws)
{
  rcpputils::RollingMeanAccumulator<int> integers(3);
  rcpputils::RollingMeanAccumulator<double> doubles(3);
  EXPECT_THROW(integers.getRollingMean(), std::runtime_error);
  EXPECT_THROW(doubles.getRollingMean(), std::runtime_error);
}
