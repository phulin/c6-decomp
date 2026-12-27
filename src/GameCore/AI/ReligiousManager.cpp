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

// Linux XP2 RVA 0x2182e80
void ReligiousManager::Destroy() {
    for (const auto& ai : m_aPlayerReligious) ai->Uninitialize();
    m_aPlayerReligious.clear();
}

// Linux XP2 RVA 0x2182ec0
Religious& ReligiousManager::GetReligiousAi(PlayerTypes player) {
    for (const auto& pkReligion : m_aPlayerReligious) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2182f30
const Religious& ReligiousManager::GetReligiousAi(PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerReligious) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2182fb0
Religious& ReligiousManager::AddReligiousAi(PlayerTypes player) {
    if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
        for (const auto& pkReligion : m_aPlayerReligious) {
            if (pkReligion->GetOwner() == player) return *pkReligion;
        }

        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0xab, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(
            &GameCore::Player::Manager::GetInstance().GetPlayer(player));
        return *m_aPlayerReligious.back();
    }
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2183120
void ReligiousManager::RemoveReligiousAi(PlayerTypes player) {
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

// Linux XP2 RVA 0x2182fa0
void ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddReligiousAi(ePlayer);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2182a40
ReligiousManager::ReligiousManager() = default;

// Linux XP2 RVA 0x2182a50
ReligiousManager::~ReligiousManager() = default;

// Linux XP2 RVA 0x2182b00
void ReligiousManager::Initialize() {
    int numPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveCount();
    m_aPlayerReligious.reserve(numPlayers);

    for (const auto& majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x5f, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(majorCiv);
    }

    for (const auto& minorCiv : GameCore::Player::Manager::GetInstance().GetAliveMinors()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x65, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(minorCiv);
    }

    for (const auto& freeCityCiv : GameCore::Player::Manager::GetInstance().GetAliveFreeCities()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x6b, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(freeCityCiv);
    }

    for (const auto& barbarianCiv : GameCore::Player::Manager::GetInstance().GetAliveBarbarians()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x71, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(barbarianCiv);
    }
}

// Linux XP2 RVA 0x2183190
FAutoArchive* ReligiousManager::CreateMajorCivReligious(
    FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData) {
    GameCore::Player::ComponentID diplomacyId(archiveHeader.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    GameCore::AI::ReligiousManager& ReligiousManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    GameCore::AI::Religious& religionAi = ReligiousManager.AddReligiousAi(kPlayer.GetID());
    religionAi.GetAutoArchive().load(archiveData);
    religionAi.PostAutoArchiveCreate(&kPlayer);
    return &religionAi.GetAutoArchive();
}

// Linux XP2 RVA 0x2183220
bool ReligiousManager::DestroyMajorCivReligious(FAutoArchiveHeader& destroyArchive) {
    GameCore::Player::ComponentID diplomacyId(destroyArchive.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    GameCore::AI::ReligiousManager& ReligiousManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    ReligiousManager.RemoveReligiousAi(kPlayer.GetID());
    return true;
}

} // namespace GameCore::AI
