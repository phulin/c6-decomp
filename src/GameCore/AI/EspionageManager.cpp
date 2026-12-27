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

// Linux XP2 RVA 0x20b98c0
void EspionageManager::Destroy() {
    for (const auto& ai : m_aPlayerEspionage) ai->Uninitialize();
    m_aPlayerEspionage.clear();
}

// Linux XP2 RVA 0x20b9900
Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}

// Linux XP2 RVA 0x20b9970
const Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}

// Linux XP2 RVA 0x20b9b60
void EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;

    for (auto itr = m_aPlayerEspionage.begin(); itr != m_aPlayerEspionage.end(); ++itr) {
        if ((*itr)->GetOwner() == player) {
            (*itr)->Uninitialize();
            m_aPlayerEspionage.erase(itr);
            return;
        }
    }
}

// Linux XP2 RVA 0x20b9c70
bool EspionageManager::DestroyMajorCivEspionage(FAutoArchiveHeader& destroyArchive) {
    GameCore::Player::ComponentID diplomacyId(destroyArchive.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    EspionageManager& espionageManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    espionageManager.RemoveEspionageAi(kPlayer.GetID());
    return true;
}

// Linux XP2 RVA 0x20b9be0
FAutoArchive* EspionageManager::CreateMajorCivEspionage(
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

// Linux XP2 RVA 0x20b99e0
Espionage& EspionageManager::AddEspionageAi(GameCore::PlayerTypes player) {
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

// Linux XP2 RVA 0x20b9500
void EspionageManager::Initialize() {
    const int numPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveCount();
    m_aPlayerEspionage.reserve(numPlayers);

    for (GameCore::Player::Instance* const& majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x5a, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(majorCiv);
    }

    for (GameCore::Player::Instance* const& minorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMinors()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x60, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(minorCiv);
    }

    for (GameCore::Player::Instance* const& freeCityCiv :
         GameCore::Player::Manager::GetInstance().GetAliveFreeCities()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x66, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(freeCityCiv);
    }

    for (GameCore::Player::Instance* const& barbarianCiv :
         GameCore::Player::Manager::GetInstance().GetAliveBarbarians()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x6c, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(barbarianCiv);
    }
}

// Linux XP2 RVA 0x20b9bd0
void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddEspionageAi(ePlayer);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b9440
EspionageManager::EspionageManager() = default;

// Linux XP2 RVA 0x20b9450
EspionageManager::~EspionageManager() = default;

} // namespace GameCore::AI
