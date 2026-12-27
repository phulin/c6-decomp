#include "FixedPointT.inl"
#include "GameEffects/Effects/FoundForeignContinentCityTradeRouteCapacity.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/FoundForeignContinentCityTradeRouteCapacity.cpp.h"

// Linux XP2 RVA 0x23dc920
bool GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc820
const char * FoundForeignContinentCityTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_FOUND_FOREIGN_CITY_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc830
void FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23dc860
bool FoundForeignContinentCityTradeRouteCapacity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dc8e0
bool FoundForeignContinentCityTradeRouteCapacity::Apply(GameEffects::PlayerReference object) {
    object->ChangeFoundForeignContinentCityTradeRoute(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dc900
bool FoundForeignContinentCityTradeRouteCapacity::Remove(GameEffects::PlayerReference object) {
    object->ChangeFoundForeignContinentCityTradeRoute(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/FoundForeignContinentCityTradeRouteCapacity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>> autoregFoundForeignContinentCityTradeRouteCapacity;
}
