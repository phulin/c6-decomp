#pragma once

#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <span>

namespace Simulation::MessageStream {

// Definitions in collection index order. The values are signed raw Q8.
struct YieldArrayStream {
    std::span<const std::uint32_t> yields;

    // Linux XP2 RVA 0x1ff7260
    [[nodiscard]] std::int32_t YieldIndex(std::uint32_t key) const {
        if (key < yields.size()) return std::int32_t(key);
        const auto it = std::ranges::find(yields, key);
        return it == yields.end() ? -1 : std::int32_t(it - yields.begin());
    }

    // Linux XP2 RVA 0x1ff74c0
    bool WriteYields(std::ostream& out, std::span<const std::int32_t> values) const {
        if (values.size() != yields.size() || yields.size() > UINT32_MAX)
            throw std::invalid_argument("yield array size mismatch");
        Write(out, std::uint32_t(yields.size()));
        for (std::size_t i = 0; i < yields.size(); ++i) {
            Write(out, yields[i]);
            Write(out, values[i]);
        }
        return true;
    }

    // Linux XP2 RVA 0x1ff7160
    bool ReadYields(std::istream& in, std::span<std::int32_t> values) const {
        if (values.size() != yields.size()) throw std::invalid_argument("yield array size mismatch");
        std::uint32_t count;
        Read(in, count);
        for (std::uint32_t i = 0; i < count; ++i) {
            std::uint32_t key;
            Read(in, key);
            const auto index = YieldIndex(key);
            std::int32_t value;
            Read(in, value);
            if (index >= 0) values[index] = value;
        }
        return true;
    }
};

} // namespace Simulation::MessageStream
