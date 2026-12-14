#pragma once

#include "Serialization/Array.hpp"
#include "GameCore/Optional.hpp"

#include <optional>

namespace Simulation::MessageStream {

// The stats stream borrows its raw value from Congress. Cache values own Q8
// fields directly. Both have the same prefix before the recursive step list.
inline FixedPointT<8> Bound(const GameCore::Optional<FixedPointT<8>>& value) { return value.Get(); }
inline FixedPointT<8> Bound(const std::optional<int>& value) { return FixedPointT<8>::FromRaw(*value); }

template<class Limit>
void WriteTracked(std::ostream& out, FixedPointT<8> total, bool includeSteps,
                  const Limit& minimum, const Limit& maximum, std::size_t count) {
    if (count > INT32_MAX) throw std::length_error("excessive tracked history");
    Write(out, 1u);
    Serialization::Write(out, total);
    Write(out, includeSteps);
    for (const auto* limit : {&minimum, &maximum}) {
        Write(out, bool(*limit));
        if (*limit) Serialization::Write(out, Bound(*limit));
    }
    Write(out, int(count));
}

template<class Total, class Limit>
int ReadTracked(std::istream& in, Total& total, bool& includeSteps, Limit& minimum, Limit& maximum) {
    int version;
    Read(in, version);
    FixedPointT<8> value{};
    if (version >= 1) Serialization::Read(in, value);
    if constexpr (std::is_same_v<Total, int>) total = value.raw;
    else total = value;
    if (version < 1) {
        includeSteps = true;
        return 0;
    }
    Read(in, includeSteps);
    for (auto* limit : {&minimum, &maximum}) {
        bool present;
        Read(in, present);
        if (present) {
            Serialization::Read(in, value);
            if constexpr (std::is_same_v<Total, int>) *limit = value.raw;
            else limit->Assign(value);
        }
    }
    int count;
    Read(in, count);
    if (count < 0) throw std::invalid_argument("negative tracked step count");
    return count;
}

} // namespace Simulation::MessageStream
