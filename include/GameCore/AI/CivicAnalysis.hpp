#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class CivicAnalysis {
public:
    // XP2 declaration 0x20282c0
    void Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a400
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x202a7e0
    CivicAnalysis();
    // XP2 declaration 0x202a850
    ~CivicAnalysis();
    // XP2 declaration 0x202a870
    void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x202acd0
    // DWARF: void CalculateFullValue(const Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & civicAnalysis, bool isFavored);
    void CalculateFullValue(const xp2::Type<"Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >"> & civicAnalysis, bool isFavored);
    // XP2 declaration 0x2037920
    bool IsOwned() const;
    // XP2 declaration 0x2037930
    int TurnsNeeded() const;
    // XP2 declaration 0x2037950
    GameCore::CivicTypes NextCivicNeeded() const;
    // XP2 declaration 0x2037960
    GameCore::CivicTypes GoalCivic() const;
    // XP2 declaration 0x2037970
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x20379b0
    void Increase(GameCore::FixedPoint value);
    // XP2 declaration 0x203b700
    bool HasBoost() const;
    // XP2 declaration 0x203c850
    GameCore::AI::CivicAnalysis & operator=(const GameCore::AI::CivicAnalysis &);
    // XP2 declaration 0x2047c60
    CivicAnalysis(const GameCore::AI::CivicAnalysis &);
    // XP2 declaration 0x2053150
    GameCore::FixedPoint SoloValue() const;
private:
    xp2::Type<"const int"> ALLOWED_DEPTH;
    const GameCore::Player::Instance * m_player;  // 0x0
    GameCore::CivicTypes m_civic;  // 0x8
    bool m_isOwned;  // 0xc
    bool m_isFavored;  // 0xd
    bool m_hasBoost;  // 0xe
    bool m_isRepeatable;  // 0xf
    GameCore::FixedPoint m_soloValue;  // 0x10
    GameCore::FixedPoint m_fullValue;  // 0x14
    int m_turnsToUnlock;  // 0x18
    GameCore::CivicTypes m_nextCivicNeeded;  // 0x1c
    xp2::Type<"Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> >"> m_unlockedGovts;  // 0x20
    xp2::Type<"Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> >"> m_unlockedPolicies;  // 0x38
};

} // namespace GameCore::AI
