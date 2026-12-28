#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "ASL/StdLib/Sort.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "GameCore/Emergency/InstanceData.inl"
#include "au/GameCore/Emergency/Instance.cpp.h"
#include <tuple>

template const GameCore::PlayerTypes* ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>::end() const;



namespace GameCore::Emergency {





// Linux XP2 RVA 0x2930a00
::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetMemberPlayers() const {
    return m_Members.begin();
}



// Linux XP2 RVA 0x292e7d0
uint Instance::GetNumMembers() const {
    return m_Members.size();
}

// Linux XP2 RVA 0x29338f0
bool Instance::IsActive() const {
    return !bComplete && !bExpired && iEndingTurn != -1;
}

// Linux XP2 RVA 0x2932980
int Instance::GetTurnsRemaining() const {
    return iEndingTurn - Context::Globals::GetGame()->GetCurrentGameTurn();
}





// Linux XP2 RVA 0x2930a10
bool Instance::IsPlayerInFirstPlace(PlayerTypes playerID) const {
    int score;
    int best;
    score = 0;
    best = 0;
    auto member = m_Members.begin();
    auto end = m_Members.end();
    for (; member != end; ++member) {
        if (*member == playerID) score = m_PlayerScores[static_cast<std::int64_t>(playerID)];
        if (m_PlayerScores[static_cast<std::int64_t>(*member)] > best) best = m_PlayerScores[static_cast<std::int64_t>(*member)];
    }
    return best == score && score > 0;
}

// Linux XP2 RVA 0x2930ad0
bool Instance::IsPlayerInTopScoreBracket(PlayerTypes playerID) const {
    ::Types::Vector<std::tuple<GameCore::PlayerTypes, int>, ::Types::LinearAlloc::Default<1, 0> > scores;
    scores.reserve(m_Members.size());
    for (const auto& playerIndex : m_Members) {
        if (m_PlayerScores[static_cast<std::int64_t>(playerIndex)] > 0) {
            scores.push_back(std::tuple<GameCore::PlayerTypes, int>(
                playerIndex, m_PlayerScores[static_cast<std::int64_t>(playerIndex)]));
        }
    }
    ASL::StdLib::Sort::sort(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x29379b0
        [](std::tuple<GameCore::PlayerTypes, int> a,
           std::tuple<GameCore::PlayerTypes, int> b) {
            return std::get<1>(a) > std::get<1>(b);
        });

    for (unsigned i = 0; i < scores.size(); ++i) {
        if (std::get<0>(scores[i]) == playerID) return i <= scores.size() / 4;
    }
    return false;
}

// Linux XP2 RVA 0x2930c30
bool Instance::IsPlayerInBottomScoreBracket(PlayerTypes playerID) const {
    ::Types::Vector<std::tuple<GameCore::PlayerTypes, int>, ::Types::LinearAlloc::Default<1, 0> > scores;
    scores.reserve(m_Members.size());
    for (const auto& playerIndex : m_Members) {
        if (m_PlayerScores[static_cast<std::int64_t>(playerIndex)] > 0) {
            scores.push_back(std::tuple<GameCore::PlayerTypes, int>(
                playerIndex, m_PlayerScores[static_cast<std::int64_t>(playerIndex)]));
        }
    }
    ASL::StdLib::Sort::sort(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2938290
        [](std::tuple<GameCore::PlayerTypes, int> a,
           std::tuple<GameCore::PlayerTypes, int> b) {
            return std::get<1>(a) > std::get<1>(b);
        });

    for (unsigned i = 0; i < scores.size(); ++i) {
        if (std::get<0>(scores[i]) == playerID)
            return i > scores.size() / 4 && i <= scores.size() / 2;
    }
    return false;
}

// Linux XP2 RVA 0x2933880
int Instance::GetPlayerTier(PlayerTypes playerID) const {
    if (!ContainsPlayerID(playerID)) return -1;
    if (!m_PlayerScores[static_cast<std::int64_t>(playerID)]) return -1;
    if (IsPlayerInFirstPlace(playerID)) return 1;
    if (IsPlayerInTopScoreBracket(playerID)) return 2;
    return IsPlayerInBottomScoreBracket(playerID) ? 3 : 0;
}

} // namespace GameCore::Emergency
