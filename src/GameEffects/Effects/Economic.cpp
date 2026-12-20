#include "GameCore/Definition/Resource.hpp"
#include "GameEffects/Effects/Economic.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eda0
const char* CityGrantRandomResourceProduct::GetTypeName() {
    return "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT";
}

// Linux XP2 RVA 0x24d2510
CityGrantRandomResourceProduct::CityGrantRandomResourceProduct() = default;

// Linux XP2 RVA 0x235edf0
bool CityGrantRandomResourceProduct::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x235ee60
bool CityGrantRandomResourceProduct::Apply(CityReference city) {
    if (city && int(m_eResourceType) != -1) {
        auto* game = GameCore::Context::Globals::EditGame();
        auto* manager = game && game->components ? GameCore::Game::Economic::Manager::Edit(*game->components) : nullptr;
        if (manager) manager->GrantRandomProduct(city->GetOwner(), city, int(m_eResourceType));
    }
    return false;
}

// Linux XP2 RVA 0x235eea0
bool CityGrantRandomResourceProduct::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x235eeb0
bool CityGrantRandomResourceProduct::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235edb0
void CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("ResourceType")
        .Description("The type of Resource the product is made from.")
        .ArgumentType("text")
        .IsRequired();
}

} // namespace GameEffects::Effects
