#include "FixedPointT.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteTourismModifier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteTourismModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23513f0
const char * AdjustPlayerTradeRouteTourismModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x2351400
void AdjustPlayerTradeRouteTourismModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2351410
bool AdjustPlayerTradeRouteTourismModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2351490
bool AdjustPlayerTradeRouteTourismModifier::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeExtraTradeRouteTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23514b0
bool AdjustPlayerTradeRouteTourismModifier::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeExtraTradeRouteTourismModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteTourismModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>> autoregAdjustPlayerTradeRouteTourismModifier;
}
