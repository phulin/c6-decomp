#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class ActionEvalVector; }
namespace GameCore::AI { class DiplomaticActionEvaluators; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class DiplomaticActionHandler; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::DiplomaticActionHandler &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::DiplomaticActionHandler &);
}

namespace GameCore::AI {

class DiplomaticActionHandler {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::DiplomaticActionHandler &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::DiplomaticActionHandler &);
    friend class ActionEvalVector;
    class DesirabilityEvaluator;
    class DesirabilityEvaluator {
    public:
        GameCore::AI::DiplomaticActionHandler * m_parent;
        GameCore::AI::DiplomaticActions m_action;
        // XP2 declaration 0x2086370
        DesirabilityEvaluator();
        // XP2 declaration 0x2085aa0
        void Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action);
        // XP2 declaration 0x2085c00
        void Evaluate();
    };
    bool m_isInitialized;
    GameCore::AI::DiplomaticActionEvaluators * m_evaluators;
    GameCore::PlayerTypes m_owner;
    GameCore::PlayerTypes m_opponent;
    GameCore::FixedPoint m_allianceValue;
    GameCore::FixedPoint m_warValue;
    GameCore::FixedPoint m_warValuePenalties;
    eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator> m_desirabilityEvaluators;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_desirability;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_cost;
public:
    // XP2 declaration 0x2085820
    DiplomaticActionHandler();
    // XP2 declaration 0x20858b0
    ~DiplomaticActionHandler() = default;
    // XP2 declaration 0x20858e0
    DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x2085990
    GameCore::AI::DiplomaticActionHandler & operator=(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x20840e0
    void Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x206d990
    bool IsInitialized() const;
    // XP2 declaration 0x206de30
    GameCore::PlayerTypes GetOpponent() const;
    // XP2 declaration 0x2085ab0
    void Uninitialize();
    // XP2 declaration 0x2085ad0
    void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2085cc0
    void ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    // XP2 declaration 0x2085ec0
    void ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    // XP2 declaration 0x20860c0
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x20861a0
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x206f960
    void ClearAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2086280
    bool IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const;
    // XP2 declaration 0x20862f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2086330
    void TakeAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x208eb90
    GameCore::FixedPoint GetAllianceValue() const;
    // XP2 declaration 0x208e8f0
    GameCore::FixedPoint GetWarValue() const;
    // XP2 declaration 0x208e910
    GameCore::FixedPoint GetWarCost() const;
    // XP2 declaration 0x2084330
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
