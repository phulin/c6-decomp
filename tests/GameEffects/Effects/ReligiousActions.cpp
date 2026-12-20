#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "RegisteredEffectFixture.hpp"
#include "GameEffects/Effects/ReligiousActions.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "UnitOwnerFixture.hpp"

namespace {
using namespace owner_tests;

void modifiers() {
    Fixture f;
    Test::PlayerAmountFixture live;
    auto& definitions = const_cast<GameCore::Definition::ReligionCollection&>(
        GameCore::Definitions::GetReligionDefinitions());
    for (auto name : {"PANTHEON", "FIRST", "SECOND", "UNFOUNDED"}) {
        auto row = std::make_unique<GameCore::Definition::Religion>();
        row->SetCollectionIndex(definitions.size());
        row->SetReligionType(name);
        definitions.push_back(std::move(row));
    }
    Components::Context parent;
    Components::Game registry{parent, {}};
    registry.religion_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Game::Religion::CreateComponent(f.map, f, f.faith), "GameReligion");
    GameCore::Game::Instance active;
    active.components = &registry;
    auto* saved = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
    auto& game = *GameCore::Game::Religion::Edit(registry);
    game.religions.Edit() = {{0, 0, center}, {1, 1, center}, {2, 0, {1, 3}}};
    auto* religion = game.EditReligion(2);
    check(religion && religion->founder == 0 && !game.EditReligion(99), "edit by type");
    religion->ChangeAnyoneCondemnsFavor(-1);
    check(!religion->IsAnyoneCondemns() && religion->GetAnyoneCondemnsFavor() == -1, "nonpositive amount");
    religion->SetCondemnProhibited(true);
    check(religion->IsCondemnProhibited(), "ban independent of favor");
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor> favors;
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited> bans;
    for (auto type : {"UNKNOWN", "PANTHEON", "UNFOUNDED"}) {
        live.definition->arguments = {{"ReligionType", type}};
        auto favor = favors.Create(live.params);
        auto ban = bans.Create(live.params);
        check(favor && !favor->Apply({}, 1) && !favor->Remove({}, 1) &&
              ban && !ban->Apply({}, 1) && !ban->Remove({}, 1), "none, pantheon and missing religion");
    }
    live.definition->arguments = {{"ReligionType", "SECOND"}};
    auto favor = favors.Create(live.params);
    auto ban = bans.Create(live.params);
    check(favor->Apply({}, 1) && !religion->GetAnyoneCondemnsFavor() && favor->Remove({}, 1) &&
          ban->Remove({}, 1) && !religion->IsCondemnProhibited() && ban->Apply({}, 1) &&
          religion->IsCondemnProhibited(), "global effects ignore the subject and default to one");
    live.definition->arguments = {{"Amount", "3.99609375"}, {"ReligionType", "SECOND"}, {"Prohibited", "0.99609375"}};
    favor = favors.Create(live.params);
    ban = bans.Create(live.params);
    check(favor->Apply(live.owner, 1) && religion->IsAnyoneCondemns() &&
          religion->GetAnyoneCondemnsFavor() == 2 && favor->Remove(live.owner, 1) && !religion->IsAnyoneCondemns(),
          "favor floors and accumulates");
    check(ban->Apply({}, 1) && !religion->IsCondemnProhibited() &&
          ban->Remove({}, 1) && religion->IsCondemnProhibited(), "ban remove writes inverse");

    auto& founder = live.grants.State(0).religion;
    founder.ChangeCombatLoss(-5);
    auto loss = Test::CreateAmount<GameEffects::Effects::AdjustReligiousCombatLoss>(
        live, "10.078125", "ReductionPercent");
    auto belief = live.objects.MakeObject(7, 0, 2);
    check(loss->Apply(belief, 1) && founder.GetCombatLoss() == -15 && !loss->SupportsRemove() &&
          loss->Remove(belief, 1) && founder.GetCombatLoss() == -5,
          "loss applies negative amount despite supports-remove flag");
    GameCore::Context::Globals::ms_pkCurrentGame = saved;
    auto& city = live.city.faith;
    city.ChangeReligiousCombatBonus(-1);
    auto territory = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityReligiousCombatBonus>(live, "3.99609375");
    check(ApplyAmount(live, territory, "m_kReligion") && city.GetReligiousCombatBonus() == 2 &&
          RemoveAmount(live, territory, "m_kReligion") && city.GetReligiousCombatBonus() == -1, "city bonus stacks and reverses");
    founder.Values().strength_by_religion.resize(3);
    founder.ChangeUnitsReligionStrengthByReligion(1, 7);
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> strength;
    live.definition->arguments = {{"Amount", "-1.00390625"}, {"ReligionType", "FIRST"}};
    auto specific = strength.Create(live.params);
    check(specific && !specific->Apply(live.recipient, 1) &&
          founder.GetUnitsReligionStrengthByReligion(45, 1) == 5 &&
          !founder.GetUnitsReligionStrengthByReligion(-1, -1) &&
          !founder.GetUnitsReligionStrengthByReligion(2, 2) && !specific->Remove(live.recipient, 1) &&
          founder.GetUnitsReligionStrengthByReligion(45, 1) == 7, "player effect mutates before returning false");
    city.SetReligionIgnoreCombat(true);
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustCityReligionIgnoreCombat>(
        live, live.subject, "Enable", false, [&] { return city.IsReligionIgnoreCombat(); }, &Simulation::Test::ComponentDirty(live, "m_kReligion"));
    check(!city.IsReligionIgnorePressure(), "combat immunity separate from passive pressure");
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
    Test::GrantAmountFixture live{f};
    using Cost = GameEffects::Effects::AdjustInquisitionStartCharges;
    auto missing = Test::CreateAmount<Cost>(live, nullptr);
    auto negative = Test::CreateAmount<Cost>(live, "-1.00390625");
    auto cost = Test::CreateAmount<Cost>(live, "1.99609375");
    check(missing->Apply(live.recipient, 1) && p.GetStartInquisitionCharges() == -1 &&
          negative->Apply(live.recipient, 1) && p.GetStartInquisitionCharges() == -2 &&
          cost->Apply(live.recipient, 1) && p.GetStartInquisitionCharges() == 1 &&
          cost->SupportsRemove() && cost->Remove(live.recipient, 1) && p.GetStartInquisitionCharges() == -1,
          "signed Q8 amount, overwrite and reset");
    using Converts = GameEffects::Effects::AdjustUnitConvertsBarbarians;
    static_assert(sizeof(Converts) == 32);
    auto target = live.objects.MakeObject(&u);
    auto source = live.objects.MakeObject(f.game.GetPlayer(0));
    const auto references = source.use_count();
    auto effect = Test::RegisteredEffect<Converts>(live, source, {{"Converts", "true"}});
    check(source.use_count() == references && effect.apply(target, 1) && u.religion.IsConvertsBarbarians() &&
          effect.remove(target, 1) && !u.religion.IsConvertsBarbarians(), "remove inverts configured value");
    Test::CheckBoolean<Converts>(live, target, "Converts", false, [&] { return u.religion.IsConvertsBarbarians(); });
    f.unchanged_rng();
}

} // namespace

int main() {
    modifiers();
    apostle_modifiers();
}
