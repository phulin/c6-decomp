#include "GameEffects/Effects/ReligiousActions.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "UnitOwnerFixture.hpp"

namespace {
using namespace owner_tests;

void modifiers() {
    Fixture f;
    f.religions.religions.Edit() = {{1, 0, center}, {2, 1, {1, 3}}};
    auto& game = f.religions;
    auto* religion = game.EditReligion(2);
    check(religion && religion->founder == 1 && !game.EditReligion(99), "edit by type");
    religion->ChangeAnyoneCondemnsFavor(-1);
    check(!religion->IsAnyoneCondemns() && religion->GetAnyoneCondemnsFavor() == -1, "nonpositive amount");
    religion->SetCondemnProhibited(true);
    check(religion->IsCondemnProhibited(), "ban independent of favor");
    GameEffects::Effects::AdjustAnyoneCondemnsFavor favor;
    GameEffects::Effects::AdjustCondemnProhibited ban;
    for (Id type : {-1, 0, 98}) {
        check(favor.Initialize({}, type) && favor.amount == 1 && !favor.Apply(game) && !favor.Remove(game) &&
              ban.Initialize({}, type) && ban.prohibited && !ban.Apply(game) && !ban.Remove(game),
              "none, pantheon and missing religion");
    }
    check(favor.Initialize(1023, 2) && favor.Apply(game) && religion->IsAnyoneCondemns() &&
          religion->GetAnyoneCondemnsFavor() == 2 && favor.Remove(game) && !religion->IsAnyoneCondemns(),
          "favor floors and accumulates");
    check(ban.Initialize(255, 2) && ban.Apply(game) && !religion->IsCondemnProhibited() &&
          ban.Remove(game) && religion->IsCondemnProhibited(), "ban remove writes inverse");

    auto& founder = f.grants.State(1).religion;
    founder.ChangeCombatLoss(-5);
    GameEffects::Effects::AdjustReligiousCombatLoss loss;
    check(loss.Initialize() && loss.reduction == 0 && loss.Initialize(10 * 256 + 20) && loss.Apply(founder) &&
          founder.GetCombatLoss() == -15 && !loss.SupportsRemove() && loss.Remove(founder) &&
          founder.GetCombatLoss() == -5, "loss applies negative amount despite supports-remove flag");
    Simulation::Test::CityProductionFixture live;
    auto& city = live.city.faith;
    city.ChangeReligiousCombatBonus(-1);
    auto territory = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityReligiousCombatBonus>(live, "3.99609375");
    check(ApplyAmount(live, territory, "m_kReligion") && city.GetReligiousCombatBonus() == 2 &&
          RemoveAmount(live, territory, "m_kReligion") && city.GetReligiousCombatBonus() == -1, "city bonus stacks and reverses");
    founder.strength_by_religion.resize(3);
    founder.ChangeUnitsReligionStrengthByReligion(1, 7);
    GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType specific;
    check(specific.Initialize() && specific.index == -1 && !specific.amount &&
          specific.Initialize(-257, 1) && specific.amount == -2 && !specific.Apply(founder) &&
          founder.GetUnitsReligionStrengthByReligion(45, 1) == 5 &&
          !founder.GetUnitsReligionStrengthByReligion(-1, -1) &&
          !founder.GetUnitsReligionStrengthByReligion(2, 2) && !specific.Remove(founder) &&
          founder.GetUnitsReligionStrengthByReligion(45, 1) == 7, "player effect mutates before returning false");
    city.SetReligionIgnoreCombat(true);
    GameEffects::Effects::AdjustCityReligionIgnoreCombat immunity;
    check(city.IsReligionIgnoreCombat() && immunity.Initialize() && immunity.Apply(city) &&
          !city.IsReligionIgnoreCombat() && immunity.Remove(city) && city.IsReligionIgnoreCombat() &&
          !city.IsReligionIgnorePressure(), "combat immunity separate from passive pressure");
    auto& unit = live.grants.State(0).units.try_emplace(7, 0, 0, 7).first->second;
    const auto target = live.objects.MakeObject(&unit);
    auto& state = unit.EditCombatModifiers();
    using Loyalty = GameEffects::Effects::AdjustUnitDirectLoyaltyDamage;
    GameCore::Game::GlobalParameters parameters;
    auto* prior = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    state.ChangeDirectLoyaltyDamage(12);
    auto zero = Simulation::Test::CreateAmount<Loyalty>(live, nullptr);
    auto loyalty = Simulation::Test::CreateAmount<Loyalty>(live, "25.00390625");
    check(zero->Apply(target, 1) && state.GetDirectLoyaltyDamage() == 12 &&
          loyalty->Apply(target, 1) && state.GetDirectLoyaltyDamage() == 30 && loyalty->Remove(target, 1) &&
          state.GetDirectLoyaltyDamage() == 5 && loyalty->Remove(target, 1) &&
          state.GetDirectLoyaltyDamage() == 0, "direct damage clamps each change");
    auto negative = Simulation::Test::CreateAmount<Loyalty>(live, "-0.00390625");
    check(negative->Remove(target, 2) && state.GetDirectLoyaltyDamage() == 1 &&
          negative->Apply(target, 2) && !state.GetDirectLoyaltyDamage(), "negative Q8 and removal");
    GameCore::Context::Globals::ms_pkParameters = prior;
    f.unchanged_rng();
}

void apostle_modifiers() {
    Fixture f;
    auto& u = *f.grants.InitUnit(0, apostle, center);
    auto& p = f.grants.State(0).religion;
    p.SetStartInquisitionCharges(4);
    GameEffects::Effects::AdjustInquisitionStartCharges cost;
    check(cost.Initialize() && cost.Apply(p) && p.GetStartInquisitionCharges() == -1 &&
          cost.Initialize(-257) && cost.Apply(p) && p.GetStartInquisitionCharges() == -2 &&
          cost.Initialize(511) && cost.Apply(p) && p.GetStartInquisitionCharges() == 1 &&
          cost.SupportsRemove() && cost.Remove(p) && p.GetStartInquisitionCharges() == -1,
          "signed Q8 amount, overwrite and reset");
    GameEffects::Effects::AdjustUnitConvertsBarbarians effect;
    check(effect.Initialize() && effect.Apply(u) && !u.religion.IsConvertsBarbarians() &&
          effect.Remove(u) && u.religion.IsConvertsBarbarians() &&
          effect.Initialize(true) && effect.Apply(u) && u.religion.IsConvertsBarbarians() &&
          effect.Remove(u) && !u.religion.IsConvertsBarbarians(), "remove inverts configured value");
    f.unchanged_rng();
}

} // namespace

int main() {
    modifiers();
    apostle_modifiers();
}

// XP2 test 0x25e5430 AdjustAnyoneCondemnsFavor::AdjustAnyoneCondemnsFavor

// XP2 test 0x257c2d0 AdjustCityReligionIgnoreCombat::AdjustCityReligionIgnoreCombat

// XP2 test 0x25efaa0 AdjustCondemnProhibited::AdjustCondemnProhibited

// XP2 test 0x24a99a0 AdjustReligiousCombatLoss::AdjustReligiousCombatLoss

// XP2 test 0x2615900 AdjustUnitsReligiousStrengthByRelionType::AdjustUnitsReligiousStrengthByRelionType

// XP2 test 0x2583fd0 AdjustInquisitionStartCharges::AdjustInquisitionStartCharges

// XP2 test 0x24b4710 AdjustUnitConvertsBarbarians::AdjustUnitConvertsBarbarians
