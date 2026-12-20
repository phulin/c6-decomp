#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"
#include "GameCore/City/Instance.hpp"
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

// Linux XP2 RVA 0x24efa30
GrantTourismPerExcessLuxuries::GrantTourismPerExcessLuxuries() = default;

// Linux XP2 RVA 0x236d720
bool GrantTourismPerExcessLuxuries::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236d7a0
bool GrantTourismPerExcessLuxuries::Apply(CityReference city) {
    const int owner = city->GetOwner();
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(owner));
    if (!player.roster || !player.GetResources()) return false;
    auto& cities = player.roster->player.world.cities;
    const auto excess = player.GetResources()->CalculateExcessLuxuries();
    const int total = cities.grants.AdjustForGameSpeed(int(std::uint32_t(m_Amount) * excess));
    const auto* world = player.active_upkeep()->culture_turn.tourism;
    if (!world) return false;
    for (const auto& other : world->alive_majors) {
        if (other.id == city->GetOwner()) continue;
        player.EditCulture()->ChangeTourismOn(other.id, int(std::uint32_t(total) << 8));
        player.EditCulture()->RecomputeTourismOn(cities.grants.civics, *world, other);
    }
    return true;
}

// Linux XP2 RVA 0x236d8c0
bool GrantTourismPerExcessLuxuries::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236d8d0
bool GrantTourismPerExcessLuxuries::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236d700
const char* GrantTourismPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_TOURISM_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236d710
void GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
