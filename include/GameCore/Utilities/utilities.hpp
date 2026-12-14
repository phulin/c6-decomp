#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <vector>

namespace GameCore::Utilities {
using Hash = std::uint32_t;
using AliasArray = std::vector<Hash>;
using AliasMap = std::map<Hash, AliasArray>;

class CRC {
    std::array<Hash, 256> table{};
public:
    explicit CRC(Hash polynomial);
    [[nodiscard]] Hash Calc(const void*, std::int32_t length, Hash seed) const;
    [[nodiscard]] Hash CalcString(const char*, Hash seed) const;
};

[[nodiscard]] const CRC& GetLazyHasher();
[[nodiscard]] Hash GetChecksumSeed();
[[nodiscard]] Hash MakeChecksum(const void*, Hash size, Hash seed);
[[nodiscard]] int Range(int value, int low, int high);
[[nodiscard]] const AliasArray& GetAliasArray(const AliasMap&, Hash key);
} // namespace GameCore::Utilities
