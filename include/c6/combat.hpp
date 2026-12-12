#pragma once

#include <cstdint>
#include <iosfwd>

namespace c6 {

class Random;

struct CombatInputs {
    std::int32_t attacker_strength_q8;
    std::int32_t defender_strength_q8;
    std::int32_t defender_max_hp;
    std::int32_t outer_damage;
    std::int32_t outer_max_hp;
    std::uint32_t defense_hash;
    std::int32_t power_scaling_q8;
    std::int32_t min_damage;
    std::int32_t base_damage;
    bool bypass_outer_defenses;
};

// Passing no random stream uses average damage.
std::int32_t combat_damage(const CombatInputs& inputs, Random* random = nullptr);

// Read the twelve required fields, leaving any remaining arguments in the stream.
CombatInputs read_combat_inputs(std::istream& input);

// Read the arguments of one combat command from its line stream.
void combat_command(std::istream& input, std::ostream& output);

} // namespace c6
