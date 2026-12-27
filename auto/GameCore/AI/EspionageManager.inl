#pragma once
#include "GameCore/AI/EspionageManager.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
namespace GameCore::AI {
inline void EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;

    for (auto itr = m_aPlayerEspionage.begin(); itr != m_aPlayerEspionage.end(); ++itr) {
        if ((*itr)->GetOwner() == player) {
            (*itr)->Uninitialize();
            m_aPlayerEspionage.erase(itr);
            return;
        }
    }
}
}
namespace GameCore::AI {
inline void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddEspionageAi(ePlayer);
}
}
