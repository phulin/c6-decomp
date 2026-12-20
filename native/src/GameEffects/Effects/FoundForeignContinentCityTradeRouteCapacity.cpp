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

} // namespace GameEffects::Effects
