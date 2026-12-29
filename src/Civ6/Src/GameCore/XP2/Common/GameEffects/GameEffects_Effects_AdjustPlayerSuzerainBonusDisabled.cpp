#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerSuzerainBonusDisabled.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerSuzerainBonusDisabled.cpp.h"

// Linux XP2 RVA 0x23d5180
bool GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5110
const char * AdjustPlayerSuzerainBonusDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_BONUS_DISABLED"; }

// Linux XP2 RVA 0x23d5120
void AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5130
bool AdjustPlayerSuzerainBonusDisabled::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x23d5140
bool AdjustPlayerSuzerainBonusDisabled::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeSuzerainUniqueBonusDisabledCount(1);
    return true;
}

// Linux XP2 RVA 0x23d5160
bool AdjustPlayerSuzerainBonusDisabled::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeSuzerainUniqueBonusDisabledCount(-1);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled>> autoregAdjustPlayerSuzerainBonusDisabled;
}
