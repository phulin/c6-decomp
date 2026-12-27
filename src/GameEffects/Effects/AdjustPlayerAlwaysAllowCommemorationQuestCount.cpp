#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerAlwaysAllowCommemorationQuestCount.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerAlwaysAllowCommemorationQuestCount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5a70
const char * AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_ALLOW_COMMEMORATION_QUEST_COUNT"; }

// Linux XP2 RVA 0x23a5a80
void AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5a90
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAlwaysAllowCommemorationQuestCount.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>> autoregAdjustPlayerAlwaysAllowCommemorationQuestCount;
}
