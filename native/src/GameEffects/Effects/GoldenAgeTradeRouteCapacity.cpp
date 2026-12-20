#include "GameEffects/Effects/GoldenAgeTradeRouteCapacity.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23dca30
bool GameEffects::Effects::GoldenAgeTradeRouteCapacity::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc930
const char * GoldenAgeTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_GOLDEN_AGE_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc940
void GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
