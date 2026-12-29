#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/VictoryManager.cpp.h"

namespace Serialization {

static const int VictoryManager_CurrentVersion = 3;

// Linux XP2 RVA 0x2a31790
OStream& operator<<(OStream& stream, const GameCore::Game::VictoryManager& value) {
    stream << VictoryManager_CurrentVersion;
    {
        const int32_t winningTeam = static_cast<int32_t>(value.m_WinningTeam);
        stream << winningTeam;
    }
    {
        const uint victoryHash = GameCore::Types::GetHash(value.m_WinningVictoryType);
        stream << victoryHash;
    }
    {
        const uint cachedProgressCount = static_cast<uint>(value.m_VictoryProgress.size());
        stream << cachedProgressCount;
    }
    for (const auto& cache : value.m_VictoryProgress) {
        stream << static_cast<int>(std::get<0>(cache));
        stream << GameCore::Types::GetHash(std::get<1>(cache));
        stream << std::get<2>(cache);
        stream << std::get<3>(cache);
    }
    return stream;
}

// Linux XP2 RVA 0x2a31870
IStream& operator>>(IStream& stream, GameCore::Game::VictoryManager& value) {
    int iVersion;
    stream >> iVersion;

    if (iVersion >= 2) {
        int32_t winningTeam = -1;
        stream >> winningTeam;
        value.m_WinningTeam = static_cast<GameCore::TeamTypes>(winningTeam);
    } else {
        GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(-1);
        stream >> ePlayer;
        GameCore::Player::Manager& pManager = GameCore::Context::Globals::GetPlayerManager();
        const GameCore::Player::Instance* pPlayer = pManager.GetValidPlayer(ePlayer);
        if (pPlayer) {
            value.m_WinningTeam = pPlayer->GetTeam();
        }
    }

    uint victoryHash;
    stream >> victoryHash;
    value.m_WinningVictoryType =
        GameCore::Types::GetIndex(static_cast<GameCore::VictoryTypes>(victoryHash));

    value.m_VictoryProgress.clear();
    if (iVersion >= 3) {
        uint cachedProgressCount = 0;
        stream >> cachedProgressCount;
        for (uint i = 0; i < cachedProgressCount; ++i) {
            int32_t iTeam = 0;
            uint cachedVictoryHash = 0;
            int current = 0;
            int total = 0;
            stream >> iTeam;
            stream >> cachedVictoryHash;
            stream >> current;
            stream >> total;

            GameCore::TeamTypes eTeam = static_cast<GameCore::TeamTypes>(iTeam);
            // XP2 reads the cached hash but uses the winning hash for each progress entry.
            GameCore::VictoryTypes eVictory = GameCore::Types::GetIndex(
                static_cast<GameCore::VictoryTypes>(victoryHash));
            value.m_VictoryProgress.emplace_back(eTeam, eVictory, current, total);
        }
    }

    if (value.m_WinningTeam != GameCore::TeamTypes::NO_TEAM) {
        for (GameCore::Game::VictoryManager::VictoryRequirement& victory :
             value.m_VictoryRequirements) {
            victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                victory.RequirementSetEventHandle);
        }
        value.m_VictoryRequirements.clear();
    }
    return stream;
}

} // namespace Serialization
