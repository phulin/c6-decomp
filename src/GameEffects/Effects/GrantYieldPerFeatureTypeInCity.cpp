#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24f35c0
GrantYieldPerFeatureTypeInCity::GrantYieldPerFeatureTypeInCity() = default;

// Linux XP2 RVA 0x236f0a0
bool GrantYieldPerFeatureTypeInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236f190
bool GrantYieldPerFeatureTypeInCity::Apply(CityReference city) {
    const int owner = city->GetOwner();
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(owner));
    if (!player.roster) return false;
    auto& cities = player.roster->player.world.cities;
    const auto* rules = cities.YieldRules();
    if (!rules) return false;
    const Simulation::GrowthPlots plots{*city, *rules, cities.plots};
    using Hexspace = Simulation::FoundCity::CityHexspace;
    const int size = int(Hexspace::GetNumPlots());
    int count = 0;
    for (int index = 0; index < size; ++index) {
        const auto* plot = Hexspace::GetPlotFromCityIndex(rules->map, *city, index);
        if (!plot) continue;
        const auto* working = plots.GetWorkingCity(plot->GetLocation());
        if (working && working->key.id == city->GetID() && rules->plots.at(plot->index).feature == int(m_Feature))
            ++count;
    }
    const int total = int((std::uint32_t(m_Amount) * count) << 8);
    cities.grants.GrantYield(owner, int(m_Yield), total, rules->defs.types);
    return true;
}

// Linux XP2 RVA 0x236f2c0
bool GrantYieldPerFeatureTypeInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236f2d0
bool GrantYieldPerFeatureTypeInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236f080
const char* GrantYieldPerFeatureTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_FEATURE_IN_CITY"; }

// Linux XP2 RVA 0x236f090
void GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
