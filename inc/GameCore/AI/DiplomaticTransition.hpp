#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/ActionList.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/DiplomaticSupport.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class DiplomaticTransition; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::DiplomaticTransition &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::DiplomaticTransition &);
}

namespace GameCore::AI {

class DiplomaticTransition {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::DiplomaticTransition &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::DiplomaticTransition &);
    friend class DiplomaticSupport;
    const GameCore::AI::Diplomatic * m_playerDiplomacy;
    GameCore::PlayerTypes m_opponentPlayer;
    GameCore::FixedPoint m_currentScore;
    int m_transitionIndex;
    ::String::Basic m_nextState;
    int m_nextStateIndex;
    bool m_hasRequiredMin;
    int m_requiredMin;
    bool m_hasRequiredMax;
    int m_requiredMax;
    bool m_hasAllowedMin;
    int m_allowedMin;
    bool m_hasAllowedMax;
    int m_allowedMax;
    bool m_mustTransition;
    GameCore::FixedPoint m_transitionScore;
    int m_throttleTurns;
    uint32 m_conditionHash;
    uint32 m_transitionHash;
    const GameCore::AI::DiplomaticSupport::ConditionFunction * m_condition;
    const GameCore::AI::DiplomaticSupport::TransitionFunction * m_transition;
    GameCore::AI::ActionList m_transitionActions;
    GameCore::AI::ActionList m_actionsGained;
    GameCore::AI::ActionList m_actionsLost;
public:
    // XP2 declaration 0x2095400
    DiplomaticTransition();
    // XP2 declaration 0x20954f0
    ~DiplomaticTransition() = default;
    // XP2 declaration 0x2095530
    void Initialize(int transitionIndex, const GameCore::AI::ActionList & actions);
    // XP2 declaration 0x2095910
    void Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore);
    // XP2 declaration 0x2095930
    void EvaluateTransition();
    // XP2 declaration 0x2096ee0
    bool MustTransition() const;
    // XP2 declaration 0x2096f00
    bool WantsTransition() const;
    // XP2 declaration 0x2096f70
    GameCore::FixedPoint TransitionScore() const;
    const char * GetState() const;
    // XP2 declaration 0x2096f60
    int GetTransitionIndex() const;
    // XP2 declaration 0x2096ef0
    int GetStateIndex() const;
    // XP2 declaration 0x2095bc0
    bool RunTransitionScript();
};

} // namespace GameCore::AI
