#include "Data/TypedVariant.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void hashing() {
    using namespace GameCore::Utilities;
    check(MakeHash(u"") == UINT32_MAX, "empty char16_t hash");
    check(MakeHash(L"") == UINT32_MAX, "empty wchar_t hash");
    check(MakeHash(static_cast<const char16_t*>(nullptr)) == UINT32_MAX, "null char16_t hash");
    check(MakeHash(static_cast<const wchar_t*>(nullptr)) == UINT32_MAX, "null wchar_t hash");

    const char16_t u16[] = u"123456789";
    const wchar_t w32[] = L"123456789";
    check(MakeHash(u16) == MakeChecksum(u16, sizeof(u16) - sizeof(char16_t)),
          "char16_t MakeHash matches little-endian byte checksum");
    check(MakeHash(w32) == MakeChecksum(w32, sizeof(w32) - sizeof(wchar_t)),
          "wchar_t MakeHash matches little-endian byte checksum");
    check(MakeChecksum("123456789", 9) == 0x340bc6d9, "MakeChecksum default seed");
    check(MakeChecksum(nullptr, 0) == UINT32_MAX, "MakeChecksum empty buffer");
}

void clamping() {
    using namespace GameCore::Utilities;
    check(Range(0.5f, 0.0f, 1.0f) == 0.5f, "float range inside");
    check(Range(-1.0f, 0.0f, 1.0f) == 0.0f, "float range below low");
    check(Range(2.0f, 0.0f, 1.0f) == 1.0f, "float range above high");
    check(Range(3.0f, 4.0f, 1.0f) == 4.0f && Range(4.0f, 4.0f, 1.0f) == 1.0f,
          "float range crossed bounds matches minss/cmpltss");
    check(std::isnan(Range(std::numeric_limits<float>::quiet_NaN(), 0.0f, 1.0f)),
          "float range preserves NaN");
    check(std::signbit(Range(-0.0f, 0.0f, 1.0f)), "float range preserves -0.0f");

    check(ClampToPositveInt(-100) == 0, "ClampToPositveInt negative");
    check(ClampToPositveInt(0) == 0, "ClampToPositveInt zero");
    check(ClampToPositveInt(42) == 42, "ClampToPositveInt positive");
    check(ClampToPositveInt(std::numeric_limits<std::int64_t>::min()) == 0, "ClampToPositveInt int64 min");
    check(ClampToPositveInt(std::numeric_limits<int>::max()) == std::numeric_limits<int>::max(),
          "ClampToPositveInt int32 max");
    check(ClampToPositveInt(std::numeric_limits<std::int64_t>::max()) == std::numeric_limits<int>::max(),
          "ClampToPositveInt int64 max");
}

void variants_and_aliases() {
    using namespace GameCore::Utilities;
    Data::TypedVariantVectorMap params;
    constexpr unsigned int primary = 0x11111111u;
    constexpr unsigned int alias = 0x22222222u;
    constexpr unsigned int extra = 0x33333333u;
    constexpr unsigned int missing = 0x44444444u;

    check(FindVariant(params, primary, alias) == nullptr, "missing primary and alias");
    params.SetVariant(alias, 19);
    check(FindVariant(params, primary, alias) == params.FindVariant(alias), "falls back to alias");
    params.SetVariant(primary, 7);
    check(FindVariant(params, primary, alias) == params.FindVariant(primary), "primary takes precedence");

    check(GetAlias(primary) == 0, "unregistered alias returns 0");
    RegisterAlias(primary, alias);
    RegisterAlias(primary, extra);
    check(GetAlias(primary) == alias, "GetAlias returns first registered alias");
    check(GetAlias(missing) == 0, "missing key returns 0");
}

} // namespace

int main() {
    try {
        hashing();
        clamping();
        variants_and_aliases();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
