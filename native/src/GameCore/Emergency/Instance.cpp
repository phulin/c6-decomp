#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "ASL/StdLib/Sort.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include <tuple>

// Linux XP2 RVA 0x208e950
bool GameCore::Emergency::Instance::IsComplete() const {
    return bComplete;
}

// Linux XP2 RVA 0x2c4f5c0
bool GameCore::Emergency::Instance::IsExpired() const {
    return bExpired;
}

// Linux XP2 RVA 0x206dd50
GameCore::PlayerTypes GameCore::Emergency::Instance::GetTarget() const { return eTarget; }

// Linux XP2 RVA 0x208e960
GameCore::EmergencyTypes GameCore::Emergency::Instance::GetType() const { return eEmergencyType; }

// Linux XP2 RVA 0x2939630
int GameCore::Emergency::Instance::GetStartingTurn() const { return iStartingTurn; }

// Linux XP2 RVA 0x2c4f800
int GameCore::Emergency::Instance::GetEndingTurn() const { return iEndingTurn; }

namespace GameCore::Emergency {

// Linux XP2 RVA 0x21d5ab0
::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::begin() const {
    return m_Members.begin();
}

// Linux XP2 RVA 0x21d5ac0
::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::end() const {
    return m_Members.end();
}

// Linux XP2 RVA 0x2930a00
::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetMemberPlayers() const {
    return m_Members.begin();
}

// Linux XP2 RVA 0x2427f30
::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetMemberPlayersEnd() const {
    return m_Members.end();
}

// Linux XP2 RVA 0x292e7d0
uint Instance::GetNumMembers() const {
    return m_Members.size();
}

// Linux XP2 RVA 0x272ece0
uint Instance::GetNumGoals() const {
    return m_Success.size();
}

// Linux XP2 RVA 0x206dd10
::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetData(Instance::DataTypes eDataType) const {
    return m_DataType == eDataType ? m_Data.get_iterator_const(0) : m_Data.end();
}

// Linux XP2 RVA 0x206dd30
::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetDataEnd() const {
    return m_Data.end();
}

// Linux XP2 RVA 0x29338f0
bool Instance::IsActive() const {
    return !bComplete && !bExpired && iEndingTurn != -1;
}

// Linux XP2 RVA 0x2932980
int Instance::GetTurnsRemaining() const {
    return iEndingTurn - Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2430320
int Instance::GetPlayerScore(PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < m_PlayerScores.size() ? m_PlayerScores[static_cast<long>(ePlayer)] : 0;
}

// Linux XP2 RVA 0x272eb70
::String::Basic Instance::GetStringData(uint iIndex) const {
    return iIndex < m_sStringData.size() ? m_sStringData[iIndex] : ::String::Basic("");
}

// Linux XP2 RVA 0x292e7e0
bool Instance::IsGoalCompleted() const {
    for (bool success : m_Success) if (!success) return false;
    return true;
}

// Linux XP2 RVA 0x292eca0
bool Instance::ContainsPlayerID(PlayerTypes playerID) const {
    if (eTarget == playerID) return true;
    for (auto member : m_Members) if (member == playerID) return true;
    return false;
}

// Linux XP2 RVA 0x292f240
bool Instance::HasPlayerExamined(PlayerTypes playerID) const {
    if (eTarget == playerID) return m_InviteesLooked[m_InviteesLooked.size() - 1];
    unsigned i = 0;
    for (auto member : m_Members) {
        if (member == playerID) return m_InviteesLooked[i];
        ++i;
    }
    return true;
}

// Linux XP2 RVA 0x2930da0
void Instance::SetPlayerExamined(PlayerTypes playerID, bool bNewValue) {
    if (m_InviteesLooked.size() != m_Members.size() + 1) return;
    if (eTarget == playerID) {
        m_InviteesLooked[m_InviteesLooked.size() - 1] = bNewValue;
        return;
    }
    unsigned i = 0;
    for (auto member : m_Members) {
        if (member == playerID) {
            m_InviteesLooked[i] = bNewValue;
            return;
        }
        ++i;
    }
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
        if (*member == playerID) score = m_PlayerScores[static_cast<long>(playerID)];
        if (m_PlayerScores[static_cast<long>(*member)] > best) best = m_PlayerScores[static_cast<long>(*member)];
    }
    return best == score && score > 0;
}

// Linux XP2 RVA 0x2930ad0
bool Instance::IsPlayerInTopScoreBracket(PlayerTypes playerID) const {
    ::Types::Vector<std::tuple<GameCore::PlayerTypes, int>, ::Types::LinearAlloc::Default<1, 0> > scores;
    scores.reserve(m_Members.size());
    for (auto member = m_Members.begin(), end = m_Members.end(); member != end; ++member) {
        if (m_PlayerScores[static_cast<long>(*member)] > 0) {
            scores.push_back(std::tuple<GameCore::PlayerTypes, int>(
                *member, m_PlayerScores[static_cast<long>(*member)]));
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
    for (auto member = m_Members.begin(), end = m_Members.end(); member != end; ++member) {
        if (m_PlayerScores[static_cast<long>(*member)] > 0) {
            scores.push_back(std::tuple<GameCore::PlayerTypes, int>(
                *member, m_PlayerScores[static_cast<long>(*member)]));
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
    if (!ContainsPlayerID(playerID) || !m_PlayerScores[static_cast<long>(playerID)]) return -1;
    if (IsPlayerInFirstPlace(playerID)) return 1;
    if (IsPlayerInTopScoreBracket(playerID)) return 2;
    return IsPlayerInBottomScoreBracket(playerID) ? 3 : 0;
}

} // namespace GameCore::Emergency
