#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

enum class DealDirection : int { FROM_A_TO_B = 0, FROM_B_TO_A = 1, };

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

class DiplomaticActionEvaluators {
    bool m_isInitialized;
    eastl::vector<std::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>, eastl::allocator> m_costs;
    eastl::vector<std::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>, eastl::allocator> m_desirabilities;
    eastl::vector<std::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool)>, eastl::allocator> m_isReadies;
    eastl::vector<std::function<void (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::allocator> m_prepareActions;
    eastl::vector<std::function<void (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::allocator> m_takeActions;
    eastl::vector<std::function<FixedPointT<8> (const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection)>, eastl::allocator> m_dealEvaluatorActions;
    eastl::vector<bool, eastl::allocator> m_reevaluateForDeals;
public:
    // XP2 declaration 0x2084d70
    DiplomaticActionEvaluators();
    // XP2 declaration 0x2084e50
    ~DiplomaticActionEvaluators();
    // XP2 declaration 0x2084ea0
    void Initialize();
    // XP2 declaration 0x20853e0
    void Uninitialize();
    // XP2 declaration 0x2085430
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const;
    // XP2 declaration 0x20855c0
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const;
    // XP2 declaration 0x208e670
    bool IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const;
    // XP2 declaration 0x208e6f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
    // XP2 declaration 0x208e750
    void TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
    // XP2 declaration 0x208e620
    bool MustReevaluate(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2085750
    GameCore::FixedPoint EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, uint & secondExtra, GameCore::AI::DealDirection direction) const;
private:
    // XP2 declaration 0x208c880
    // XP2 declaration 0x208c9a0
    // XP2 declaration 0x208cac0
    // XP2 declaration 0x208cbe0
    // XP2 declaration 0x208cd00
    // XP2 declaration 0x208ce20
    // XP2 declaration 0x208cf40
    // XP2 declaration 0x208d060
    // XP2 declaration 0x208d180
    // XP2 declaration 0x208d4e0
    // XP2 declaration 0x208d600
    // XP2 declaration 0x208d720
    // XP2 declaration 0x208d840
    // XP2 declaration 0x208d960
    // XP2 declaration 0x208dbb0
    // XP2 declaration 0x208dcd0
    // XP2 declaration 0x208ddf0
    // XP2 declaration 0x208df10
    // XP2 declaration 0x208e030
    // XP2 declaration 0x208e150
    template<class MethodT0>
    void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    // XP2 declaration 0x208d2a0
    // XP2 declaration 0x208d3c0
    template<class MethodT0>
    void AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    // XP2 declaration 0x208da80
    template<class MethodT0>
    void AssociateWithAllianceType(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals);
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { class ActionEvalVector; }
namespace GameCore::AI { class DiplomaticActionEvaluators; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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
    ~DiplomaticActionHandler();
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

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class ActionEvalVector; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::ActionEvalVector &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::ActionEvalVector &);
}

namespace GameCore::AI {

class ActionEvalVector : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::ActionEvalVector &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::ActionEvalVector &);
    using DiploActionVector = ::Types::Vector<GameCore::AI::DiplomaticActionHandler, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::DiplomaticActionHandler, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::DiplomaticActionHandler, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >::const_iterator;
    GameCore::AI::ActionEvalVector::DiploActionVector m_actions;
    bool m_isUpdated;
public:
    // XP2 declaration 0x2086380
    ActionEvalVector();
    // XP2 declaration 0x20863d0
    void Initialize(int numPlayers);
    // XP2 declaration 0x206d4d0
    void Uninitialize();
    // XP2 declaration 0x20863e0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x206da20
    bool IsReady() const;
    // XP2 declaration 0x20825a0
    void ResetTurn();
    // XP2 declaration 0x2084460
    AutoVariableString toString() const;
    // XP2 declaration 0x206d490
    GameCore::AI::ActionEvalVector::iterator begin();
    GameCore::AI::ActionEvalVector::const_iterator begin() const;
    // XP2 declaration 0x206d4a0
    GameCore::AI::ActionEvalVector::iterator end();
    GameCore::AI::ActionEvalVector::const_iterator end() const;
    // XP2 declaration 0x206da00
    GameCore::AI::DiplomaticActionHandler & operator[](int i);
    // XP2 declaration 0x206d980
    const GameCore::AI::DiplomaticActionHandler & operator[](int i) const;
};

} // namespace GameCore::AI
