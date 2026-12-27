#include "FixedPointT.inl"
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
#include "au/GameEffects/Effects/GoldenAgeTradeRouteCapacity.cpp.h"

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

// Linux XP2 RVA 0x23dc970
bool GoldenAgeTradeRouteCapacity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dc9f0
bool GoldenAgeTradeRouteCapacity::Apply(GameEffects::PlayerReference object) {
    object->ChangeGoldenAgeAddTradeRoute(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dca10
bool GoldenAgeTradeRouteCapacity::Remove(GameEffects::PlayerReference object) {
    object->ChangeGoldenAgeAddTradeRoute(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GoldenAgeTradeRouteCapacity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>> autoregGoldenAgeTradeRouteCapacity;
}
