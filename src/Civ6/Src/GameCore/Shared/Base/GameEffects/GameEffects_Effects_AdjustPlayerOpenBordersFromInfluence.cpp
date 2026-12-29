#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerOpenBordersFromInfluence.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerOpenBordersFromInfluence.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f5e0
const char * AdjustPlayerOpenBordersFromInfluence::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE"; }

// Linux XP2 RVA 0x234f5f0
void AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f600
bool AdjustPlayerOpenBordersFromInfluence::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto* playerInterface = parameters.Owner->TryQueryInterface<IPlayerInterface>();
    if (!playerInterface) return false;
    m_OwnerID = playerInterface->GetPlayerId();
    return true;
}

// Linux XP2 RVA 0x234f630
bool AdjustPlayerOpenBordersFromInfluence::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().IncrementOpenBordersCount(m_OwnerID);
    return true;
}

// Linux XP2 RVA 0x234f650
bool AdjustPlayerOpenBordersFromInfluence::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().DecrementOpenBordersCount(m_OwnerID);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>> autoregAdjustPlayerOpenBordersFromInfluence;
}
