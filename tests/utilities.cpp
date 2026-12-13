#include "c6/utilities.hpp"
#include "c6/game_core_types.hpp"
#include "c6/game_components.hpp"
#include "c6/shared_parameters.hpp"
#include "c6/lua/lua_utility.hpp"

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

#if 0 // XP2 scaffold
// GameCore::CachedValue<FixedPointT<8> >
// XP2 test 0x28b7db0
void test_0x28b7db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7db0";
}
// XP2 test 0x28b7dd0
void test_0x28b7dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7dd0";
}
// XP2 test 0x28b7e00
void test_0x28b7e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28b7e00";
}
// XP2 test 0x289be60
void test_0x289be60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x289be60";
}
// XP2 test 0x289c3e0
void test_0x289c3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x289c3e0";
}
// XP2 test 0x289c3f0
void test_0x289c3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x289c3f0";
}
// XP2 test 0x289bdf0
void test_0x289bdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x289bdf0";
}
// XP2 test 0x289c400
void test_0x289c400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x289c400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::InitializeOnUse<int>
// XP2 test 0x2c0d7a0
void test_0x2c0d7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c0d7a0";
}
// XP2 test 0x2c0d730
void test_0x2c0d730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c0d730";
}
// XP2 test 0x2c0d740
void test_0x2c0d740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c0d740";
}
#endif // XP2 scaffold
