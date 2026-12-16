#pragma once

#include "AutoVariableString.hpp"
#include "Serialization/CultureAIStream.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

const Game::Culture& civicRules(const Player::Instance& player);

class CivicAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CivicAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CivicAnalysis&);
    friend struct ImprovementTimingTest;
public:
    using Rows = ::Types::Vector<CivicAnalysis, ::Types::LinearAlloc::Default<1, 0>>;

    void Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a400
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CivicAnalysis();
    ~CivicAnalysis();
    void Execute(const uint32_t nThreadID);
    void CalculateFullValue(const Rows& civicAnalysis, bool isFavored);
    bool IsOwned() const;
    int TurnsNeeded() const;
    GameCore::CivicTypes NextCivicNeeded() const;
    GameCore::CivicTypes GoalCivic() const;
    GameCore::FixedPoint Value() const;
    void Increase(GameCore::FixedPoint value);
    bool HasBoost() const;
    GameCore::AI::CivicAnalysis & operator=(const GameCore::AI::CivicAnalysis &);
    CivicAnalysis(const GameCore::AI::CivicAnalysis &);
    GameCore::FixedPoint SoloValue() const;
private:
    static const int ALLOWED_DEPTH = 3;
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
    ::Types::Vector<GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>> m_unlockedGovts;  // 0x20
    ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>> m_unlockedPolicies;  // 0x38
};

} // namespace GameCore::AI
