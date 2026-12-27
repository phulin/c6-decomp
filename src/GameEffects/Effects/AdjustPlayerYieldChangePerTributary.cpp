#include "FixedPointT.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerYieldChangePerTributary.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerYieldChangePerTributary.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23527f0
const char * AdjustPlayerYieldChangePerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352800
void AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352810
bool AdjustPlayerYieldChangePerTributary::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23528d0
bool AdjustPlayerYieldChangePerTributary::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeYieldPerTributary(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352920
bool AdjustPlayerYieldChangePerTributary::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeYieldPerTributary(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerYieldChangePerTributary.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldChangePerTributary>> autoregAdjustPlayerYieldChangePerTributary;
}
