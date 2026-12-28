#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/CityGrantRandomResourceProduct.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/CityGrantRandomResourceProduct.cpp.h"

// Linux XP2 RVA 0x235eeb0
bool GameEffects::Effects::CityGrantRandomResourceProduct::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eda0
const char * CityGrantRandomResourceProduct::GetTypeName() {
    return "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT";
}

// Linux XP2 RVA 0x235edb0
void CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("ResourceType")
        .Description("The type of Resource the product is made from.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235edf0
bool CityGrantRandomResourceProduct::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x235ee60
bool CityGrantRandomResourceProduct::Apply(GameEffects::CityReference object) {
    if (object != nullptr && m_eResourceType != GameCore::ResourceTypes(UINT32_MAX)) {
        GameCore::Game::Economic::Manager::Edit().GrantRandomProduct(object->GetOwner(), object, m_eResourceType);
    }
    return false;
}

// Linux XP2 RVA 0x235eea0
bool CityGrantRandomResourceProduct::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/CityGrantRandomResourceProduct.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>> autoregCityGrantRandomResourceProduct;
}
