#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/Effects/GrantYieldPerExcessLuxuries.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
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

// Linux XP2 RVA 0x24f3060
GrantYieldPerExcessLuxuries::GrantYieldPerExcessLuxuries() = default;

// Linux XP2 RVA 0x236ef30
bool GrantYieldPerExcessLuxuries::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236eff0
bool GrantYieldPerExcessLuxuries::Apply(CityReference city) {
    const int owner = city->GetOwner();
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(owner));
    if (!player.roster || !player.GetResources()) return false;
    auto& cities = player.roster->player.world.cities;
    const auto excess = player.GetResources()->CalculateExcessLuxuries();
    const int total = cities.grants.AdjustForGameSpeed(int(std::uint32_t(m_Amount) * excess));
    const auto* rules = cities.YieldRules();
    if (!rules) return false;
    cities.grants.GrantYield(owner, int(m_Yield), int(std::uint32_t(total) << 8), rules->defs.types);
    return true;
}

// Linux XP2 RVA 0x236f060
bool GrantYieldPerExcessLuxuries::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236f070
bool GrantYieldPerExcessLuxuries::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ef10
const char* GrantYieldPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236ef20
void GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
