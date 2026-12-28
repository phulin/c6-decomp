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
namespace GameCore::AI {
inline const Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}
}
namespace GameCore::AI {
inline bool EspionageManager::DestroyMajorCivEspionage(FAutoArchiveHeader& destroyArchive) {
    GameCore::Player::ComponentID diplomacyId(destroyArchive.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    EspionageManager& espionageManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    espionageManager.RemoveEspionageAi(kPlayer.GetID());
    return true;
}
}
namespace GameCore::AI {
inline FAutoArchive* EspionageManager::CreateMajorCivEspionage(
    FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData) {
    GameCore::Player::ComponentID diplomacyId(archiveHeader.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    EspionageManager& espionageManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    Espionage& espionageAi = espionageManager.AddEspionageAi(kPlayer.GetID());
    espionageAi.GetAutoArchive().load(archiveData);
    return &espionageAi.GetAutoArchive();
}
}
namespace GameCore::AI {
inline Espionage& EspionageManager::AddEspionageAi(GameCore::PlayerTypes player) {
    if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
        for (const auto& pkReligion : m_aPlayerEspionage) {
            if (pkReligion->GetOwner() == player) return *pkReligion;
        }

        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x9d, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(
            &GameCore::Player::Manager::GetInstance().GetPlayer(player));
        return *m_aPlayerEspionage.back();
    }

    return *m_aPlayerEspionage[0];
}
}
