#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDisableInfluence.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDisableInfluence.cpp.h"

// Linux XP2 RVA 0x23a4800
bool GameEffects::Effects::AdjustDisableInfluence::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4730
const char * AdjustDisableInfluence::GetTypeName() { return "EFFECT_ADJUST_DISABLE_INFLUENCE"; }

// Linux XP2 RVA 0x23a4740
void AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4750
bool AdjustDisableInfluence::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disable", false);
    return true;
}

// Linux XP2 RVA 0x23a47b0
bool AdjustDisableInfluence::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().SetNotEarningPoints(m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a47d0
bool AdjustDisableInfluence::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().SetNotEarningPoints(!m_bDisable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>> autoregAdjustDisableInfluence;
}
