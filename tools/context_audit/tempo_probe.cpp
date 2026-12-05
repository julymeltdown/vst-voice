#include "seam/time/tempo_map.hpp"

#include <array>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>

int main() {
  using namespace seam::time;
  using Limits = std::numeric_limits<SampleFrame>;
  const auto huge = std::numeric_limits<double>::max();
  TempoMap map{1};
  auto clean = [&](Tick tick, double rate, SampleFrame expected) {
    std::feclearexcept(FE_ALL_EXCEPT);
    const auto result = map.sampleFrameAt(tick, rate);
    return result == expected && std::fetestexcept(FE_INVALID) == 0;
  };
  std::array<bool, 8> ok{};
  ok[0] = clean(Tick{4}, 0, 0) && clean(Tick{4}, -1, 0) &&
          clean(Tick{4}, INFINITY, 0) && clean(Tick{4}, NAN, 0);
  ok[1] = clean(Tick{3}, 48000, 72000) && clean(Tick{-3}, 48000, -72000);
  ok[2] = clean(Tick{3}, 1, 2) && clean(Tick{-3}, 1, -2);
  ok[3] = map.addOrReplace(Tick{2}, 60).hasValue() && clean(Tick{4}, 20, 60);
  ok[4] = clean(Tick{4}, huge, Limits::max()) && clean(Tick{2}, 0x1p63, Limits::max());
  ok[5] = clean(Tick{-4}, huge, Limits::min()) && clean(Tick{-2}, 0x1p63, Limits::min());
  ok[7] = clean(Tick{2}, 0x1p63 - 1024., Limits::max() - 1023);
  ok[6] = map.addOrReplace(Tick{0}, std::numeric_limits<double>::denorm_min()).hasValue() &&
          clean(Tick{0}, 48000, 0);
  for (bool passed : ok) std::cout << (passed ? '1' : '0');
  std::cout << '\n';
  for (bool passed : ok) if (!passed) return 1;
}
