#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceGrantSharedVis.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AllianceGrantSharedVis.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa050
const char * AllianceGrantSharedVis::GetTypeName() { return "EFFECT_ALLIANCE_GRANT_SHARED_VIS"; }

// Linux XP2 RVA 0x23aa060
void AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa070
bool AllianceGrantSharedVis::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23aa0d0
bool AllianceGrantSharedVis::Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    if (GameCore::Game::DiplomaticRelations::Get().GetAlliesShareVisFlag()) {
        GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(playera->GetID(), playerb->GetID());
        GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(playerb->GetID(), playera->GetID());
    }
    return true;
}

// Linux XP2 RVA 0x23aa150
bool AllianceGrantSharedVis::Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb) {
    if (GameCore::Game::DiplomaticRelations::Get().GetAlliesShareVisFlag()) {
        GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(playera->GetID(), playerb->GetID());
        GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(playerb->GetID(), playera->GetID());
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>> autoregAllianceGrantSharedVis;
}
