#include "Serialization/Tracked.hpp"

namespace Simulation::MessageStream {

void WriteTracked(std::ostream& out, FixedPointT<8> total, bool includeSteps,
                  const GameCore::Optional<FixedPointT<8>>& minimum,
                  const GameCore::Optional<FixedPointT<8>>& maximum, std::size_t count) {
    if (count > INT32_MAX) throw std::length_error("excessive tracked history");
    Write(out, 1u);
    Serialization::Write(out, total);
    Write(out, includeSteps);
    for (const auto* limit : {&minimum, &maximum}) {
        Write(out, bool(*limit));
        if (*limit) Serialization::Write(out, limit->Get());
    }
    Write(out, int(count));
}

int ReadTracked(std::istream& in, FixedPointT<8>& total, bool& includeSteps,
                GameCore::Optional<FixedPointT<8>>& minimum, GameCore::Optional<FixedPointT<8>>& maximum) {
    int version;
    Read(in, version);
    FixedPointT<8> value{};
    if (version >= 1) Serialization::Read(in, value);
    total = value;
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
            limit->Assign(value);
        }
    }
    int count;
    Read(in, count);
    if (count < 0) throw std::invalid_argument("negative tracked step count");
    return count;
}

} // namespace Simulation::MessageStream
