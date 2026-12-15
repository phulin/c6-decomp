#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Combat/Manager.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

constexpr auto i32_min = std::numeric_limits<std::int32_t>::min();
constexpr auto i32_max = std::numeric_limits<std::int32_t>::max();

void check(bool condition, std::string_view failure)
{
    if (!condition) {
        throw std::runtime_error(std::string(failure));
    }
}

void check_flanking_promotion()
{
    using namespace Simulation::Combat;
    MeleeUnit unit{};
    unit.ChangeFlankingBonusModifier(i32_min);
    unit.ChangeFlankingBonusModifier(-1);
    check(unit.flanking_percent == i32_max, "Flanking percentage wraps");
    unit.flanking_percent = 0;
    GameEffects::Effects::AdjustUnitFlankingBonusModifier effect;
    check(effect.Initialize(-257) && effect.amount == -2, "Flanking signed Percent");
    check(effect.Apply(unit) && unit.flanking_percent == -2, "Flanking promotion applies");
    check(effect.Remove(unit) && unit.flanking_percent == -2, "Flanking nonzero removal adds zero");
    check(effect.Initialize({}) && effect.Remove(unit) && unit.flanking_percent == -1,
          "Flanking absent amount defaults to zero, removal adds one");
}

void check_support_promotion()
{
    using namespace Simulation::Combat;
    MeleeUnit unit{};
    unit.ChangeSupportBonusModifier(i32_min);
    unit.ChangeSupportBonusModifier(-1);
    check(unit.support_percent == i32_max, "Support percentage wraps");
    unit.support_percent = 0;
    GameEffects::Effects::AdjustUnitSupportBonusModifier effect;
    check(effect.Initialize(-257) && effect.amount == -2, "Support signed Percent");
    check(effect.Apply(unit) && unit.support_percent == -2, "Support promotion applies");
    check(effect.Remove(unit) && unit.support_percent == -2, "Support nonzero removal adds zero");
    check(effect.Initialize({}) && effect.Remove(unit) && unit.support_percent == -1,
          "Support absent amount defaults to zero, removal adds one");
}

} // namespace

int main() {
    check_flanking_promotion();
    check_support_promotion();
}

// XP2 test 0x23ca3a0 CombatProposals::~CombatProposals

// XP2 test 0x24b9270 AdjustUnitFlankingBonusModifier::AdjustUnitFlankingBonusModifier

// XP2 test 0x24ca070 AdjustUnitSupportBonusModifier::AdjustUnitSupportBonusModifier

// XP2 test 0x23ef200 ProposedCombat::~ProposedCombat
// XP2 test 0x23ef250 ProposedCombat::~ProposedCombat
// XP2 test 0x23ef400 ProposedCombat::ToString

// XP2 test 0x242ffd0 ProposedCombat::~ProposedCombat
