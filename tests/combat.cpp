#include "c6/combat.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

constexpr c6::DamageParameters ordinary{256, 256, 100, 0, 0, 0, 256, 1, 24, 0, 0, false};
constexpr std::uint32_t garrison = 0x5e97d629;
constexpr auto i32_min = std::numeric_limits<std::int32_t>::min();
constexpr auto i32_max = std::numeric_limits<std::int32_t>::max();

void check(bool condition, std::string_view failure)
{
    if (!condition) {
        throw std::runtime_error(std::string(failure));
    }
}

void check_damage(c6::DamageParameters input, std::int32_t expected, std::string_view failure)
{
    const auto actual = c6::CalculateDamage(input);
    if (actual != expected) {
        std::ostringstream error;
        error << failure << " (expected " << expected << ", got " << actual << ')';
        throw std::runtime_error(error.str());
    }
}

void check_formula()
{
    check_damage(ordinary, 30, "equal strength uses average extra damage");

    auto input = ordinary;
    input.attacker_strength_q8 = 128;
    check_damage(input, 18, "negative fractional exponent");

    input.attacker_strength_q8 = 512;
    input.power_scaling_q8 = 64;
    check_damage(input, 39, "positive fractional exponent");

    input.power_dampener = i32_min;
    input.max_extra_damage = i32_max;
    check_damage(input, 39, "power dampener and maximum extra damage leave damage unchanged");

    input.attacker_strength_q8 = i32_max;
    input.defender_strength_q8 = i32_min;
    input.power_scaling_q8 = 65536;
    check_damage(input, 11, "strength difference wraps before scaling");

    input = ordinary;
    input.base_damage = i32_max;
    input.min_damage = i32_min;
    check_damage(input, i32_min, "adjusted base wraps before conversion to float");

    input = ordinary;
    input.attacker_strength_q8 = 65536;
    check_damage(input, 1, "overflow converts to the indefinite integer before applying the minimum");

    input = ordinary;
    input.defender_max_hp = 10;
    check_damage(input, 10, "damage caps at defender max HP");
    input.min_damage = 35;
    check_damage(input, 35, "the minimum wins when damage falls below it");
}

void check_defenses()
{
    auto input = ordinary;
    input.outer_max_hp = 3;
    input.outer_damage = 1;
    check_damage(input, 30, "unrelated defense hash");

    input.defense_hash = garrison;
    check_damage(input, 11, "Garrison reduction retains Q8 truncation");
    input.outer_damage = 0;
    check_damage(input, 1, "intact Garrison reduces damage to the minimum");
    input.outer_damage = 3;
    check_damage(input, 30, "depleted Garrison");

    input.outer_damage = 0;
    input.bypass_outer_defenses = true;
    check_damage(input, 30, "defense bypass");

    input.bypass_outer_defenses = false;
    input.outer_max_hp = 1 << 24;
    input.outer_damage = -1;
    try {
        c6::CalculateDamage(input);
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("Garrison must reject a wrapped zero divisor");
}

void check_random()
{
    c6::Random actual;
    actual.seed = 115;
    actual.calls = 42;
    auto expected = actual;
    const auto extra = expected.Get(12);
    check(c6::CalculateDamage(ordinary, &actual) == ordinary.base_damage + extra, "randomized extra damage");
    check(actual.seed == expected.seed && actual.calls == expected.calls, "ordinary damage advances the RNG once");

    auto input = ordinary;
    input.attacker_strength_q8 = 0;
    expected.Get(12);
    check(c6::CalculateDamage(input, &actual) == input.min_damage, "zero attacker strength returns the minimum");
    check(actual.seed == expected.seed && actual.calls == expected.calls, "zero attacker strength still draws once");

    input.defender_strength_q8 = 0;
    expected.Get(12);
    check(c6::CalculateDamage(input, &actual) == input.defender_max_hp, "zero defender strength wins over zero attacker");
    check(actual.seed == expected.seed && actual.calls == expected.calls, "zero defender strength still draws once");
}

std::string command(std::string_view line)
{
    std::istringstream input{std::string(line)};
    std::ostringstream output;
    c6::combat_command(input, output);
    return output.str();
}

void expect_invalid(std::string_view line)
{
    try {
        command(line);
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("accepted malformed command: " + std::string(line));
}

void check_read_combat_inputs()
{
    std::istringstream input("128 -64 90 24 50 4294967295 32 2 18 -20 99 1 115 42");
    const auto parameters = c6::read_combat_inputs(input);
    check(parameters.attacker_strength_q8 == 128, "read attacker strength");
    check(parameters.defender_strength_q8 == -64, "read defender strength");
    check(parameters.defender_max_hp == 90, "read defender max HP");
    check(parameters.outer_damage == 24, "read outer damage");
    check(parameters.outer_max_hp == 50, "read outer max HP");
    check(parameters.defense_hash == std::numeric_limits<std::uint32_t>::max(), "read defense hash");
    check(parameters.power_scaling_q8 == 32, "read power scaling");
    check(parameters.min_damage == 2, "read minimum damage");
    check(parameters.base_damage == 18, "read base damage");
    check(parameters.power_dampener == -20, "read power dampener");
    check(parameters.max_extra_damage == 99, "read maximum extra damage");
    check(parameters.bypass_outer_defenses, "read outer defense bypass");

    std::uint32_t seed = 0;
    std::uint32_t calls = 0;
    check(static_cast<bool>(input >> seed >> calls) && seed == 115 && calls == 42, "leave random arguments available");
}

void check_command()
{
    const std::string valid = "256 256 100 0 0 4294967295 256 1 24 -2147483648 2147483647 +0";
    check(command(valid) == "30\n", "command average mode and ignored arguments");

    c6::Random expected;
    expected.seed = 115;
    expected.calls = std::numeric_limits<std::uint32_t>::max();
    const auto damage = 24 + expected.Get(12);
    std::ostringstream output;
    output << damage << ' ' << expected.seed << ' ' << expected.calls << '\n';
    check(command(valid + " 115 4294967295  ") == output.str(), "command random mode and unsigned RNG state");

    expect_invalid("256 256 100 0 0 0 256 1 24 0 0");
    expect_invalid("256 256 100 0 0 0 256 1 24 0 0 2");
    expect_invalid("256 256 100 0 0 -1 256 1 24 0 0 0");
    expect_invalid("2147483648 256 100 0 0 0 256 1 24 0 0 0");
    expect_invalid("256 256 100 0 0 0x1 256 1 24 0 0 0");
    expect_invalid(valid + " 0");
    expect_invalid(valid + " 4294967296 0");
    expect_invalid(valid + " 0 1 extra");
}

} // namespace

int main()
{
    try {
        check_formula();
        check_defenses();
        check_random();
        check_read_combat_inputs();
        check_command();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
