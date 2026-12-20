#include "Simulation/Stats/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Effects/GoodyHut.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "Simulation/Village/Utilities.hpp"

namespace GameEffects::Effects {
namespace {

using Simulation::Village::required;

GameCore::Player::Goody_Hut& UnitVillage(UnitReference unit) {
    auto& roster = required(unit->roster);
    return required(roster.game.players.at(unit->GetOwner()).EditGoodyHut());
}

const Simulation::PopulationEffects* PopulationEffectsFor(CityReference city) {
    const auto* units = city->GetBuildQueue().effects.units;
    return units ? units->population_effects : nullptr;
}

} // namespace

// Linux XP2 RVA 0x24f2550
GrantYield::GrantYield() = default;

// Linux XP2 RVA 0x236ebd0
const char* GrantYield::GetTypeName() { return "EFFECT_GRANT_YIELD"; }

// Linux XP2 RVA 0x236ebe0
void GrantYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236ebf0
bool GrantYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_ScaleWithGameSpeed = args.GetBooleanValue("Scale", false);
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236ece0
bool GrantYield::Apply(PlayerReference player) {
    auto& grants = required(required(player->game).grants);
    if (m_ScaleWithGameSpeed) m_Amount = grants.AdjustForGameSpeed(m_Amount);
    grants.GrantYield(player->GetID(), int(m_Yield), ArgumentNumeric(m_Amount).GetRaw(),
                      required(grants.entry).build.yields.defs.types);
    return false;
}

// Linux XP2 RVA 0x236ed40
bool GrantYield::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236ed50
bool GrantYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24f2af0
GrantYieldBasedOnCurrentYieldRate::GrantYieldBasedOnCurrentYieldRate() = default;

// Linux XP2 RVA 0x236ed60
const char* GrantYieldBasedOnCurrentYieldRate::GetTypeName() { return "EFFECT_GRANT_YIELD_BASED_ON_CURRENT_YIELD_RATE"; }

// Linux XP2 RVA 0x236ed70
void GrantYieldBasedOnCurrentYieldRate::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236ed80
bool GrantYieldBasedOnCurrentYieldRate::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto& yields = GameCore::Definitions::GetYieldDefinitions();
    m_YieldToGrant = GameCore::YieldTypes(args.GetDefinitionIndex("YieldToGrant", yields, -1));
    m_YieldToBaseOn = GameCore::YieldTypes(args.GetDefinitionIndex("YieldToBaseOn", yields, -1));
    m_Multiplier = ArgumentNumeric::FromRaw(args.GetNumericValue("Multiplier", 0));
    return true;
}

// Linux XP2 RVA 0x236ee80
bool GrantYieldBasedOnCurrentYieldRate::Apply(PlayerReference player) {
    auto& grants = required(required(player->game).grants);
    const auto& defs = required(grants.entry).build.yields.defs;
    const auto rate = ArgumentNumeric::FromRaw(player->GetYieldRate(unsigned(m_YieldToBaseOn), defs));
    const auto amount = ArgumentNumeric((rate * m_Multiplier).AsInt());
    grants.GrantYield(player->GetID(), int(m_YieldToGrant), amount.GetRaw(), defs.types);
    return false;
}

// Linux XP2 RVA 0x236eef0
bool GrantYieldBasedOnCurrentYieldRate::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236ef00
bool GrantYieldBasedOnCurrentYieldRate::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24bad50
AdjustUnitGrantExperience::AdjustUnitGrantExperience() = default;

// Linux XP2 RVA 0x2357bb0
const char* AdjustUnitGrantExperience::GetTypeName() { return "EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE"; }

// Linux XP2 RVA 0x2357bc0
void AdjustUnitGrantExperience::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2357bd0
bool AdjustUnitGrantExperience::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2357c50
bool AdjustUnitGrantExperience::Apply(UnitReference unit) {
    auto& xp = UnitVillage(unit).experience(*unit);
    if (xp.CanEarnExperience()) {
        const int delta = m_Amount >= 0 ? m_Amount :
            int(unsigned(xp.state.GetExperienceForNextLevel()) - xp.state.GetExperiencePoints());
        xp.state.ChangeExperience(delta);
    }
    return false;
}

// Linux XP2 RVA 0x2357cd0
bool AdjustUnitGrantExperience::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x2357ce0
bool AdjustUnitGrantExperience::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24ee9e0
GrantRelic::GrantRelic() = default;

// Linux XP2 RVA 0x236cf20
const char* GrantRelic::GetTypeName() { return "EFFECT_GRANT_RELIC"; }

// Linux XP2 RVA 0x236cf30
void GrantRelic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236cf60
bool GrantRelic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    const auto source = args.GetStringValue("RelicSource", "");
    m_eRelicSource = GameCore::RelicSource(source.empty() ? UINT32_MAX : GameCore::Utilities::MakeHash(source.c_str()));
    return true;
}

// Linux XP2 RVA 0x236d0b0
bool GrantRelic::Apply(PlayerReference player) {
    if (!player || !player->capital) return false;
    const auto capital = *player->capital;
    for (int n = 0; n < m_Amount; ++n)
        required(required(player->GetGoodyHut()).relics).CreateRelic(capital, unsigned(m_eRelicSource));
    return false;
}

// Linux XP2 RVA 0x236d150
bool GrantRelic::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236d160
bool GrantRelic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x249ba10
AdjustPlayerRandomTechnologyBoostGoodyHut::AdjustPlayerRandomTechnologyBoostGoodyHut() = default;

// Linux XP2 RVA 0x234fdf0
const char* AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fe00
void AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234fe10
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_eSource = GameCore::BoostSource(args.GetStringValue("Source", "") == "CAPTURED_CITY" ? 7 : 1);
    return true;
}

// Linux XP2 RVA 0x234ff30
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Apply(PlayerReference player) {
    auto& grants = required(required(player->game).grants);
    auto& state = grants.State(player->GetID());
    state.techs.GrantRandomBoostGoodyHut(grants.techs, m_Amount, grants.game.gameplay, int(m_eSource), state.research_effects);
    return false;
}

// Linux XP2 RVA 0x234ff50
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x234ff60
bool AdjustPlayerRandomTechnologyBoostGoodyHut::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x249b4b0
AdjustPlayerRandomCivicBoostGoodyHut::AdjustPlayerRandomCivicBoostGoodyHut() = default;

// Linux XP2 RVA 0x234fc70
const char* AdjustPlayerRandomCivicBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_CIVIC_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fc80
void AdjustPlayerRandomCivicBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234fc90
bool AdjustPlayerRandomCivicBoostGoodyHut::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_eSource = GameCore::BoostSource(args.GetStringValue("Source", "") == "CAPTURED_CITY" ? 7 : 1);
    return true;
}

// Linux XP2 RVA 0x234fdb0
bool AdjustPlayerRandomCivicBoostGoodyHut::Apply(PlayerReference player) {
    auto& grants = required(required(player->game).grants);
    grants.State(player->GetID()).culture.GrantRandomBoostGoodyHut(grants.civics, m_Amount, grants.game.gameplay, int(m_eSource));
    return false;
}

// Linux XP2 RVA 0x234fdd0
bool AdjustPlayerRandomCivicBoostGoodyHut::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x234fde0
bool AdjustPlayerRandomCivicBoostGoodyHut::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24e91b0
GrantInfluenceToken::GrantInfluenceToken() = default;

// Linux XP2 RVA 0x236ba10
const char* GrantInfluenceToken::GetTypeName() { return "EFFECT_GRANT_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x236ba20
void GrantInfluenceToken::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236ba50
bool GrantInfluenceToken::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x236bad0
bool GrantInfluenceToken::Apply(PlayerReference player) {
    required(player->EditInfluence()).ChangeTokensToGive(m_Amount);
    return false;
}

// Linux XP2 RVA 0x236baf0
bool GrantInfluenceToken::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236bb00
bool GrantInfluenceToken::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x25f8950
AdjustMostAdvancedStrategicResourceCount::AdjustMostAdvancedStrategicResourceCount() = default;

// Linux XP2 RVA 0x23d1eb0
const char* AdjustMostAdvancedStrategicResourceCount::GetTypeName() { return "EFFECT_ADJUST_MOST_ADVANCED_STRATEGIC_RESOURCE_COUNT"; }

// Linux XP2 RVA 0x23d1ec0
void AdjustMostAdvancedStrategicResourceCount::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d1ed0
bool AdjustMostAdvancedStrategicResourceCount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1f50
bool AdjustMostAdvancedStrategicResourceCount::Apply(PlayerReference player) {
    auto& hut = required(player->EditGoodyHut());
    const int owner = player->GetID();
    const auto& rules = required(hut.plots);
    const auto& game = hut.grants.techs;
    int best = -1, era = -1;
    for (std::size_t i = 0; i < rules.defs.resources.size(); ++i) {
        const int id = static_cast<int>(i);
        if (!Simulation::Village::available(hut, owner, rules, id)) continue;
        const auto tech = unsigned(rules.defs.resources[i].tech);
        const int candidate = tech < game.definitions.size() && game.definitions[tech].present
            ? game.definitions[tech].era : -1;
        if (best == -1 || Simulation::GreatPeople::GetMaxEra(game.eras, era, candidate) == candidate) {
            best = id;
            era = candidate;
        }
    }
    if (best == -1) return false;
    hut.resources.at(owner)->ChangeResourceAmount(best, Simulation::ResourceOwnership::Owned, m_Amount, hut.resource_effects);
    return true;
}

// Linux XP2 RVA 0x23d2180
bool AdjustMostAdvancedStrategicResourceCount::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x23d2190
bool AdjustMostAdvancedStrategicResourceCount::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24cb0c0
AdjustUnitUpgradeGoodyHut::AdjustUnitUpgradeGoodyHut() = default;

// Linux XP2 RVA 0x235be20
const char* AdjustUnitUpgradeGoodyHut::GetTypeName() { return "EFFECT_ADJUST_UNIT_UPGRADE_GOODY_HUT"; }

// Linux XP2 RVA 0x235be30
void AdjustUnitUpgradeGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235be40
bool AdjustUnitUpgradeGoodyHut::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235bec0
bool AdjustUnitUpgradeGoodyHut::Apply(UnitReference unit) {
    for (int n = 0; n < m_Amount; ++n) {
        auto& hut = UnitVillage(unit);
        unit = required(hut.upgrade).GoodyHutUpgradeUnit(hut, unit);
    }
    return false;
}

// Linux XP2 RVA 0x235bf10
bool AdjustUnitUpgradeGoodyHut::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x235bf20
bool AdjustUnitUpgradeGoodyHut::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2475d80
AdjustCityPopulation::AdjustCityPopulation() = default;

// Linux XP2 RVA 0x2347330
const char* AdjustCityPopulation::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION"; }

// Linux XP2 RVA 0x2347340
void AdjustCityPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347350
bool AdjustCityPopulation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23473d0
bool AdjustCityPopulation::Apply(CityReference city) {
    city->city.ChangePopulation(m_Amount, PopulationEffectsFor(city));
    return true;
}

// Linux XP2 RVA 0x23473f0
bool AdjustCityPopulation::Remove(CityReference city) {
    city->city.ChangePopulation(int(0u - unsigned(m_Amount)), PopulationEffectsFor(city));
    return true;
}

// Linux XP2 RVA 0x24e81b0
GrantFreeUnitInCity::GrantFreeUnitInCity() = default;

// Linux XP2 RVA 0x236b380
const char* GrantFreeUnitInCity::GetTypeName() { return "EFFECT_GRANT_UNIT_IN_CITY"; }

// Linux XP2 RVA 0x236b390
void GrantFreeUnitInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236b3a0
bool GrantFreeUnitInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    m_AllowUniqueOverride = args.GetBooleanValue("AllowUniqueOverride", true);
    return true;
}

// Linux XP2 RVA 0x236b490
bool GrantFreeUnitInCity::Apply(CityReference city) {
    const auto& queue = city->GetBuildQueue().effects;
    for (int i = 0; i < m_Amount; ++i) {
        auto& training = required(required(queue.units).creation);
        if (!training.CreateUnit(queue.units, queue.districts, int(m_UnitType), city->identity.location, 0,
                                 m_AllowUniqueOverride)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x236b510
bool GrantFreeUnitInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236b520
bool GrantFreeUnitInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24e75b0
GrantFreeUnitByClass::GrantFreeUnitByClass() = default;

// Linux XP2 RVA 0x236aff0
const char* GrantFreeUnitByClass::GetTypeName() { return "EFFECT_GRANT_UNIT_BY_CLASS"; }

// Linux XP2 RVA 0x236b000
void GrantFreeUnitByClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236b010
bool GrantFreeUnitByClass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClassType", GameCore::Definitions::GetUnitPromotionClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236b080
bool GrantFreeUnitByClass::Apply(CityReference city) {
    const auto& queue = city->GetBuildQueue().effects;
    const auto& units = required(queue.units);
    auto& training = required(units.creation);
    const int type = training.stats.GetBestUnitOfPromotionClass(int(m_eClass),
        {training.grants.techs, training.grants.civics, [&units](int index) { return units.CanEverTrain(index); }});
    return type == -1 || training.CreateUnit(&units, queue.districts, type, city->identity.location, 0, false);
}

// Linux XP2 RVA 0x236b0e0
bool GrantFreeUnitByClass::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236b0f0
bool GrantFreeUnitByClass::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects
