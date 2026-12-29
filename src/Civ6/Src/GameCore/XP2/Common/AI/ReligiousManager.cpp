#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/ReligiousManager.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "au/GameCore/AI/ReligiousManager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2182800
OStream& operator<<(OStream& stream, const GameCore::AI::ReligiousManager& value) {
    const int version = 2;
    stream << version;
    stream << static_cast<unsigned int>(value.m_aPlayerReligious.size());
    for (auto it = value.m_aPlayerReligious.begin(); it != value.m_aPlayerReligious.end(); ++it) {
        stream << **it;
    }
    return stream;
}

// Linux XP2 RVA 0x2182880
IStream& operator>>(IStream& stream, GameCore::AI::ReligiousManager& value) {
    int version;
    stream >> version;
    unsigned int numPlayers;
    stream >> numPlayers;
    if (version == 1) {
        stream >> numPlayers;
    }
    value.m_aPlayerReligious.clear();
    value.m_aPlayerReligious.reserve(numPlayers);
    for (unsigned int i = 0; i < numPlayers; ++i) {
        auto* pkReligious = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
            53, 0x33, 0) GameCore::AI::Religious;
        stream >> *pkReligious;
        value.m_aPlayerReligious.push_back(std::unique_ptr<GameCore::AI::Religious>(pkReligious));
    }
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x2182b00
void ReligiousManager::Initialize() {
    int numPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveCount();
    m_aPlayerReligious.reserve(numPlayers);

    for (const auto& majorCiv : GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x5f, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(majorCiv);
    }

    for (const auto& minorCiv : GameCore::Player::Manager::GetInstance().EditAliveMinors()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x65, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(minorCiv);
    }

    for (const auto& freeCityCiv : GameCore::Player::Manager::GetInstance().EditAliveFreeCities()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x6b, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(freeCityCiv);
    }

    for (const auto& barbarianCiv : GameCore::Player::Manager::GetInstance().EditAliveBarbarians()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x71, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(barbarianCiv);
    }
}

ReligiousManager::ReligiousManager() = default;
}

namespace GameCore::AI {
ReligiousManager::~ReligiousManager() = default;
}

namespace GameCore::AI {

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

} // namespace GameCore::AI
