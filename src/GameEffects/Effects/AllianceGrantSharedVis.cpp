#include "GameEffects/Effects/AllianceGrantSharedVis.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AllianceGrantSharedVis.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>> autoregAllianceGrantSharedVis;
}
