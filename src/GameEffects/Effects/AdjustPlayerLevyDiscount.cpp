#include "FixedPointT.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerLevyDiscount.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerLevyDiscount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f340
const char * AdjustPlayerLevyDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVY_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234f350
void AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f360
bool AdjustPlayerLevyDiscount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iPercent = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f3e0
bool AdjustPlayerLevyDiscount::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().AddLevyDiscountPercent(m_iPercent);
    return true;
}

// Linux XP2 RVA 0x234f400
bool AdjustPlayerLevyDiscount::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().RemoveLevyDiscountPercent(m_iPercent);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerLevyDiscount.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLevyDiscount>> autoregAdjustPlayerLevyDiscount;
}
