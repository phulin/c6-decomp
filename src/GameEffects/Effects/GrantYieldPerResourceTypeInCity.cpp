#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {
namespace mod = Simulation::Modifiers;

// Linux XP2 RVA 0x236f4c0
const char* GrantYieldPerResourceTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_RESOURCE_IN_CITY"; }

// Linux XP2 RVA 0x236f4d0
void GrantYieldPerResourceTypeInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24f4080
GrantYieldPerResourceTypeInCity::GrantYieldPerResourceTypeInCity(Simulation::Modifiers::WorldBindings& data)
    : data_(data) {}

// Linux XP2 RVA 0x2434ad0
GrantYieldPerResourceTypeInCity::~GrantYieldPerResourceTypeInCity() = default;

// Linux XP2 RVA 0x236f4e0
bool GrantYieldPerResourceTypeInCity::Initialize(const mod::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Resource = -1;
    std::string type;
    if (args.TryGetValue("ResourceType", type)) {
        for (const auto& resource : data_.terrain.world.build.yields.defs.resources) {
            if (type != resource.GetTypeName()) continue;
            m_Resource = static_cast<int>(resource.GetCollectionIndex());
            break;
        }
    }
    m_Yield = args.GetYieldIndex("YieldType", data_.yield_types, -1);
    m_Amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    m_Improved = args.GetBooleanValue("Improved", false);
    return true;
}

// Linux XP2 RVA 0x236f600
bool GrantYieldPerResourceTypeInCity::Apply(GameCore::City::Instance& city) {
    auto& build = data_.terrain.world.build;
    const Simulation::GrowthPlots plots{city, build.yields, build.game.plots};
    const auto count = plots.CountLocalResourceTypes(m_Resource, m_Improved);
    const auto total = static_cast<int>((std::uint32_t(m_Amount) * count) << 8);
    build.game.grants.GrantYield(city.GetOwner(), m_Yield, total, build.yields.defs.types);
    return true;
}

// Linux XP2 RVA 0x236f670
bool GrantYieldPerResourceTypeInCity::Remove(GameCore::City::Instance&) { return false; }

// Linux XP2 RVA 0x236f680
bool GrantYieldPerResourceTypeInCity::SupportsRemove() const {
    return false;
}

} // namespace GameEffects::Effects
