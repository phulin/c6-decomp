#include "c6/combat.hpp"
#include "c6/random.hpp"

#include <bit>
#include <charconv>
#include <cmath>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>

#if defined(__linux__) && defined(__x86_64__) && defined(__GLIBC__)
extern "C" float c6_glibc_expf(float) noexcept;
__asm__(".symver c6_glibc_expf, expf@GLIBC_2.2.5");
#endif

namespace c6 {
namespace {

constexpr std::uint16_t extra_damage_bound = 12;
constexpr std::uint32_t garrison_defense_hash = 0x5e97d629;

std::int32_t low_i32(std::int64_t value)
{
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(value));
}

std::int32_t q8(std::int32_t value)
{
    return low_i32(static_cast<std::int64_t>(value) * 256);
}

std::int32_t q8_multiply(std::int32_t left, std::int32_t right)
{
    return low_i32((static_cast<std::int64_t>(left) * right) >> 8);
}

float expf_compat(float exponent)
{
#if defined(__linux__) && defined(__x86_64__) && defined(__GLIBC__)
    return c6_glibc_expf(exponent);
#else
    return std::exp(exponent);
#endif
}

std::int32_t truncate_to_i32(float value)
{
    if (!(value >= -0x1p31f && value < 0x1p31f)) {
        return std::numeric_limits<std::int32_t>::min();
    }
    return static_cast<std::int32_t>(value);
}

template <typename Integer>
Integer read_decimal(std::istream& input, const char* field)
{
    std::string token;
    if (input >> token) {
        std::string_view digits(token);
        if (digits.front() == '+') {
            digits.remove_prefix(1);
            if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
                throw std::invalid_argument(field);
            }
        }
        Integer value = 0;
        const auto end = digits.data() + digits.size();
        const auto [position, error] = std::from_chars(digits.data(), end, value, 10);
        if (error == std::errc{} && position == end) {
            return value;
        }
    }
    throw std::invalid_argument(field);
}

} // namespace

std::int32_t CalculateDamage(const DamageParameters& inputs, Random* random)
{
    const std::int32_t extra = random ? random->Get(extra_damage_bound) : extra_damage_bound / 2;
    if (inputs.defender_strength_q8 == 0) {
        return inputs.defender_max_hp;
    }
    if (inputs.attacker_strength_q8 == 0) {
        return inputs.min_damage;
    }

    const std::int32_t difference = low_i32(static_cast<std::int64_t>(inputs.attacker_strength_q8)
                                            - inputs.defender_strength_q8);
    const std::int32_t power = q8_multiply(difference, inputs.power_scaling_q8);
    const float exponent = static_cast<float>(power >> 8)
        + static_cast<float>(static_cast<std::uint32_t>(power) & 255) * (1.0f / 256.0f);
    const float adjusted_base = static_cast<float>(low_i32(static_cast<std::int64_t>(inputs.base_damage) + extra));
    // Store the product at float precision before adding the rounding offset.
    const volatile float product = expf_compat(exponent) * adjusted_base;
    std::int32_t damage = truncate_to_i32(std::floor(product + 0.5f));

    if (inputs.defense_hash == garrison_defense_hash && !inputs.bypass_outer_defenses) {
        const std::int32_t outer_max_q8 = q8(inputs.outer_max_hp);
        const std::int32_t remaining = low_i32(static_cast<std::int64_t>(outer_max_q8) - q8(inputs.outer_damage));
        if (remaining > 0 && inputs.outer_max_hp > 0) {
            if (outer_max_q8 == 0) {
                throw std::invalid_argument("outer max HP wraps to zero in Q8 with positive outer defense remaining");
            }
            const std::int32_t fraction = low_i32((static_cast<std::int64_t>(remaining) * 256) / outer_max_q8);
            const std::int32_t reduction = q8_multiply(q8(damage), fraction) >> 8;
            damage = low_i32(static_cast<std::int64_t>(damage) - reduction);
        }
    }

    if (damage < inputs.min_damage) {
        return inputs.min_damage;
    }
    return damage > inputs.defender_max_hp ? inputs.defender_max_hp : damage;
}

DamageParameters read_combat_inputs(std::istream& input)
{
    DamageParameters inputs{};
    inputs.attacker_strength_q8 = read_decimal<std::int32_t>(input, "invalid attacker strength");
    inputs.defender_strength_q8 = read_decimal<std::int32_t>(input, "invalid defender strength");
    inputs.defender_max_hp = read_decimal<std::int32_t>(input, "invalid defender max HP");
    inputs.outer_damage = read_decimal<std::int32_t>(input, "invalid outer damage");
    inputs.outer_max_hp = read_decimal<std::int32_t>(input, "invalid outer max HP");
    inputs.defense_hash = read_decimal<std::uint32_t>(input, "invalid defense hash");
    inputs.power_scaling_q8 = read_decimal<std::int32_t>(input, "invalid power scaling");
    inputs.min_damage = read_decimal<std::int32_t>(input, "invalid minimum damage");
    inputs.base_damage = read_decimal<std::int32_t>(input, "invalid base damage");
    inputs.power_dampener = read_decimal<std::int32_t>(input, "invalid power dampener");
    inputs.max_extra_damage = read_decimal<std::int32_t>(input, "invalid maximum extra damage");
    const auto bypass = read_decimal<std::int32_t>(input, "invalid outer defense bypass");
    if (bypass != 0 && bypass != 1) {
        throw std::invalid_argument("outer defense bypass must be 0 or 1");
    }
    inputs.bypass_outer_defenses = bypass == 1;
    return inputs;
}

void combat_command(std::istream& input, std::ostream& output)
{
    const auto inputs = read_combat_inputs(input);
    if ((input >> std::ws).eof()) {
        output << CalculateDamage(inputs) << '\n';
        return;
    }

    Random random;
    random.seed = read_decimal<std::uint32_t>(input, "invalid random seed");
    random.calls = read_decimal<std::uint32_t>(input, "invalid random call count");
    if (!(input >> std::ws).eof()) {
        throw std::invalid_argument("unexpected trailing combat argument");
    }
    const auto damage = CalculateDamage(inputs, &random);
    output << damage << ' ' << random.seed << ' ' << random.calls << '\n';
}

} // namespace c6
