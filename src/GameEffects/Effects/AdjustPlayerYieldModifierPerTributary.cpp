#include "FixedPointT.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerYieldModifierPerTributary.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerYieldModifierPerTributary.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352c70
const char * AdjustPlayerYieldModifierPerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352c80
void AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352c90
bool AdjustPlayerYieldModifierPerTributary::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2352d50
bool AdjustPlayerYieldModifierPerTributary::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeYieldModifierPerTributary(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352da0
bool AdjustPlayerYieldModifierPerTributary::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeYieldModifierPerTributary(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerYieldModifierPerTributary.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerTributary>> autoregAdjustPlayerYieldModifierPerTributary;
}
