#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "Platform/Job.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class PolicyAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::PolicyAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::PolicyAnalysis &);
}

namespace GameCore::AI {

class PolicyAnalysis : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::PolicyAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::PolicyAnalysis &);
    GameCore::PolicyTypes m_policy;
    GameCore::GovernmentSlotTypes m_slotType;
    bool m_darkAgePolicy;
    bool m_goldenAgePolicy;
    int m_minEraChronology;
    int m_maxEraChronology;
    const GameCore::Player::Instance * m_player;
    GameCore::FixedPoint m_value;
public:
    // XP2 declaration 0x202afb0
    PolicyAnalysis();
    // XP2 declaration 0x20379e0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2028880
    void Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202b010
    virtual void Execute(const uint32 threadId);
    // XP2 declaration 0x203bbf0
    GameCore::PolicyTypes Policy() const;
    // XP2 declaration 0x203bd40
    GameCore::GovernmentSlotTypes SlotType() const;
    // XP2 declaration 0x202a5f0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
