#include "GameCore/Utilities/utilities.hpp"
#include "GameCore/game_core_types.hpp"
#include "c6/components/game_components.hpp"
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "GameCore/lua_utility.hpp"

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
    const AliasMap aliases{{7, {9, 8, 9}}};
    if (&GetAliasArray(aliases, 7) != &aliases.at(7) || !GetAliasArray(aliases, 0).empty() ||
        &GetAliasArray(aliases, 1) != &GetAliasArray(aliases, 2))
        throw std::runtime_error("alias lookup identity");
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
    c6::components::Component service;
    service.InitializeNewGame();
}
