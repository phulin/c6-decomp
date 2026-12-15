#include "GameEffects/ProposedCombat.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "UnitOwnerFixture.hpp"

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
    owner_tests::Fixture f;
    auto& actor = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Simulation::Test::UnitAmountFixture live{f.cities, actor};
    auto& unit = actor.EditCombatModifiers();
    unit.ChangeFlankingBonusModifier(i32_min);
    unit.ChangeFlankingBonusModifier(-1);
    check(unit.flanking_percent == i32_max, "Flanking percentage wraps");
    unit.flanking_percent = 0;
    using Product = GameEffects::Effects::AdjustUnitFlankingBonusModifier;
    auto effect = Simulation::Test::CreateAmount<Product>(live, "-1.00390625", "Percent");
    check(effect->Apply(live.subject, 1) && unit.flanking_percent == -2, "Flanking signed Percent");
    check(effect->Remove(live.subject, 1) && unit.flanking_percent == -2, "Flanking nonzero removal adds zero");
    effect = Simulation::Test::CreateAmount<Product>(live, nullptr);
    check(effect->Remove(live.subject, 2) && unit.flanking_percent == -1,
          "Flanking absent amount defaults to zero, removal adds one");
    f.unchanged_rng();
}

void check_support_promotion()
{
    using namespace Simulation::Combat;
    owner_tests::Fixture f;
    auto& actor = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Simulation::Test::UnitAmountFixture live{f.cities, actor};
    auto& unit = actor.EditCombatModifiers();
    unit.ChangeSupportBonusModifier(i32_min);
    unit.ChangeSupportBonusModifier(-1);
    check(unit.support_percent == i32_max, "Support percentage wraps");
    unit.support_percent = 0;
    using Product = GameEffects::Effects::AdjustUnitSupportBonusModifier;
    auto effect = Simulation::Test::CreateAmount<Product>(live, "-1.00390625", "Percent");
    check(effect->Apply(live.subject, 1) && unit.support_percent == -2, "Support signed Percent");
    check(effect->Remove(live.subject, 1) && unit.support_percent == -2, "Support nonzero removal adds zero");
    effect = Simulation::Test::CreateAmount<Product>(live, nullptr);
    check(effect->Remove(live.subject, 2) && unit.support_percent == -1,
          "Support absent amount defaults to zero, removal adds one");
    f.unchanged_rng();
}

} // namespace

int main() {
    check_flanking_promotion();
    check_support_promotion();
}

// XP2 test 0x23ef400 ProposedCombat::ToString
