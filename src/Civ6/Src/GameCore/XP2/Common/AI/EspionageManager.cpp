#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/EspionageManager.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "au/GameCore/AI/EspionageManager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20b9200
OStream& operator<<(OStream& stream, const GameCore::AI::EspionageManager& value) {
    const int version = 1;
    stream << version;
    stream << static_cast<unsigned int>(value.m_aPlayerEspionage.size());
    for (auto it = value.m_aPlayerEspionage.begin(); it != value.m_aPlayerEspionage.end(); ++it) {
        stream << **it;
    }
    return stream;
}

// Linux XP2 RVA 0x20b9280
IStream& operator>>(IStream& stream, GameCore::AI::EspionageManager& value) {
    int version;
    stream >> version;
    unsigned int numPlayers;
    stream >> numPlayers;
    value.m_aPlayerEspionage.clear();
    value.m_aPlayerEspionage.reserve(numPlayers);
    for (unsigned int i = 0; i < numPlayers; ++i) {
        auto* pkEspionage = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            48, 0x33, 0) GameCore::AI::Espionage;
        stream >> *pkEspionage;
        value.m_aPlayerEspionage.push_back(std::unique_ptr<GameCore::AI::Espionage>(pkEspionage));
    }
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x20b9500
void EspionageManager::Initialize() {
    const int numPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveCount();
    m_aPlayerEspionage.reserve(numPlayers);

    for (GameCore::Player::Instance* const& majorCiv :
         GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x5a, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(majorCiv);
    }

    for (GameCore::Player::Instance* const& minorCiv :
         GameCore::Player::Manager::GetInstance().EditAliveMinors()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x60, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(minorCiv);
    }

    for (GameCore::Player::Instance* const& freeCityCiv :
         GameCore::Player::Manager::GetInstance().EditAliveFreeCities()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x66, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(freeCityCiv);
    }

    for (GameCore::Player::Instance* const& barbarianCiv :
         GameCore::Player::Manager::GetInstance().EditAliveBarbarians()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x6c, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(barbarianCiv);
    }
}

EspionageManager::EspionageManager() = default;
}

namespace GameCore::AI {
EspionageManager::~EspionageManager() = default;
}

namespace GameCore::AI {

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

} // namespace GameCore::AI
