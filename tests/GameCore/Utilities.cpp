#include "Data/TypedVariant.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/GameCoreTypes.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/SharedParameters.hpp"
#include "GameCore/LuaUtility.hpp"

#include <stdexcept>

int main() {
    using namespace GameCore::Utilities;
    const auto seed = GetChecksumSeed();
    const auto& crc = GetLazyHasher();
    if (seed != UINT32_MAX || &crc != &GetLazyHasher() ||
        MakeChecksum(nullptr, 0, 17) != 17 || MakeChecksum("123456789", 9, seed) != 0x340bc6d9 ||
        MakeChecksum("56789", 5, MakeChecksum("1234", 4, seed)) != 0x340bc6d9 ||
        crc.CalcString("123456789", seed) != 0x340bc6d9 ||
        MakeChecksum("A\0B", 3, seed) == crc.CalcString("A\0B", seed))
        throw std::runtime_error("XP2 CRC seed, continuation or binary length");
    constexpr Hash x = 0x53777b05, first = 0xea9d0af0, second = 0x484dc9b4, third = 0x7323e97c;
    const auto& empty = GetAliasArray(x);
    if (!empty.empty() || &empty != &GetAliasArray(first))
        throw std::runtime_error("unregistered keys share the empty alias array");
    RegisterAlias(x, first);
    const auto& registered = GetAliasArray(x);
    RegisterAlias(x, second);
    RegisterAlias(x, first);
    RegisterAlias(x, third);
    if (&registered != &GetAliasArray(x) || registered != AliasArray{first, second, third} || !empty.empty())
        throw std::runtime_error("alias registration preserves order and suppresses duplicates");
    Data::TypedVariantVectorMap fields;
    fields.SetVariant(third, 10);
    fields.SetVariant(second, 19);
    if (FindVariant(fields, x) != fields.FindVariant(second) || FindVariant(fields, first))
        throw std::runtime_error("first matching coordinate alias in registration order");
    fields.SetVariant(x, 0);
    if (FindVariant(fields, x) != fields.FindVariant(x))
        throw std::runtime_error("a direct zero takes precedence over an alias");
    if (Range(-5, -4, 1) != -4 || Range(2, -1, 1) != 1 || Range(0, -1, 1) != 0 ||
        Range(3, 4, 1) != 4 || Range(4, 4, 1) != 1)
        throw std::runtime_error("signed range and crossed bounds");
    GameCore::HashID a{-1}, b{0x80000000u};
    if (a.IsValid() || !b.IsValid() || std::uint32_t(b) != 0x80000000u)
        throw std::runtime_error("hash sentinel");
    b.SetInvalid();
    if (b.IsValid()) throw std::runtime_error("clear hash");
    GameCore::SharedParameters::Instance input, assigned;
    input.SetModifiers(0x80000004u);
    auto copy = input;
    assigned = input;
    input.SetModifiers(0);
    if (assigned.modifiers != 0x80000004u || copy.modifiers != assigned.modifiers || input.modifiers)
        throw std::runtime_error("modifier ownership");
    if (!GameCore::luaL_optbool(std::nullopt, true) || GameCore::luaL_optbool(std::nullopt, false) ||
        !GameCore::luaL_optbool(true, false) || GameCore::luaL_optbool(false, true))
        throw std::runtime_error("optional script boolean");
    Simulation::Components::Component service;
    service.InitializeNewGame();
}
