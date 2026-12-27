#pragma once
#include "GameCore/AI/Espionage.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoArchive.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Instance.hpp"
namespace GameCore::AI {
inline FAutoArchive & Espionage::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI {
inline void Espionage::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ESPIONAGE}.GetBits()
        : UINT32_MAX);
}
}
namespace GameCore::AI {
inline void Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    if (!detected || city->GetOwner() != m_player->GetID()) return;
    auto& count = m_spyMissionsAgainstMe.edit()[static_cast<unsigned>(spyMission)];
    count = int(unsigned(count) + 1u);
}
}
