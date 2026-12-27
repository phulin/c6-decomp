#pragma once
#include "GameCore/AI/ReligiousManager.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
namespace GameCore::AI {
inline void ReligiousManager::RemoveReligiousAi(PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;

    auto itr = m_aPlayerReligious.begin();
    while (itr != m_aPlayerReligious.end()) {
        if ((*itr)->GetOwner() == player) {
            (*itr)->Uninitialize();
            m_aPlayerReligious.erase(itr);
            return;
        }
        ++itr;
    }
}
}
namespace GameCore::AI {
inline void ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddReligiousAi(ePlayer);
}
}
