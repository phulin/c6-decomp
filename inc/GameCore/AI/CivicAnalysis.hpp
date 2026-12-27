#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class CivicAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CivicAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CivicAnalysis &);
}

namespace GameCore::AI {

class CivicAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CivicAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CivicAnalysis &);
    static const int ALLOWED_DEPTH = 3;
    const GameCore::Player::Instance * m_player;
    GameCore::CivicTypes m_civic;
    bool m_isOwned;
    bool m_isFavored;
    bool m_hasBoost;
    bool m_isRepeatable;
    GameCore::FixedPoint m_soloValue;
    GameCore::FixedPoint m_fullValue;
    int m_turnsToUnlock;
    GameCore::CivicTypes m_nextCivicNeeded;
    ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > m_unlockedGovts;
    ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > m_unlockedPolicies;
public:
    // XP2 declaration 0x202a7e0
    CivicAnalysis();
    // XP2 declaration 0x202a850
    ~CivicAnalysis() = default;
    // XP2 declaration 0x20282c0
    void Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a870
    void Execute(const uint32 nThreadID);
    // XP2 declaration 0x202acd0
    void CalculateFullValue(const ::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & civicAnalysis, bool isFavored);
    // XP2 declaration 0x2037960
    GameCore::CivicTypes GoalCivic() const;
    bool IsFavored() const;
    // XP2 declaration 0x2037920
    bool IsOwned() const;
    // XP2 declaration 0x203b700
    bool HasBoost() const;
    // XP2 declaration 0x2037950
    GameCore::CivicTypes NextCivicNeeded() const;
    // XP2 declaration 0x2037930
    int TurnsNeeded() const;
    // XP2 declaration 0x2053150
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2037970
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x20379b0
    void Increase(GameCore::FixedPoint value);
    // XP2 declaration 0x202a400
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
