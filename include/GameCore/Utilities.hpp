#pragma once

#include <array>
#include <cstdint>
#include <EASTL/vector.h>

namespace Data {
struct TypedVariant;
class TypedVariantKeyedContainer;
}

namespace GameCore::Utilities {
using Hash = std::uint32_t;
using AliasArray = eastl::vector<Hash>;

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
[[nodiscard]] const Data::TypedVariant* FindVariant(const Data::TypedVariantKeyedContainer&, Hash key);
[[nodiscard]] const AliasArray& GetAliasArray(Hash key);
void RegisterAlias(Hash key, Hash alias);
} // namespace GameCore::Utilities
