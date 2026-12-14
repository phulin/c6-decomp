#pragma once

#include "XP2/Types.hpp"

#include "FixedPointT.hpp"
#include <EASTL/vector.h>
#include <functional>

namespace GameCore::AI {

class DiplomaticActionEvaluators {
public:
    DiplomaticActionEvaluators();
    ~DiplomaticActionEvaluators();
    void Initialize();
    void Uninitialize();
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const;
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const;
    GameCore::FixedPoint EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, unsigned int & secondExtra, GameCore::AI::DealDirection direction) const;
private:
    template<class Evaluator, class Type> void BindTypedAction(DiplomaticActions, Type, bool);
    template<class Evaluator> void Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals);
    template<class Evaluator> void AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals);
    template<class Evaluator> void AssociateWithAllianceType(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals);
public:
    bool MustReevaluate(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x208e670
    bool IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const;
    // XP2 declaration 0x208e6f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
    // XP2 declaration 0x208e750
    void TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b);
private:
    friend struct DiplomaticContactTest;
    bool m_isInitialized;  // 0x0
    eastl::vector<std::function<FixedPointT<8>(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>> m_costs;  // 0x8
    eastl::vector<std::function<FixedPointT<8>(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *)>> m_desirabilities;  // 0x28
    eastl::vector<std::function<bool(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool)>> m_isReadies;  // 0x48
    eastl::vector<std::function<void(GameCore::Player::Instance &, const GameCore::Player::Instance &)>> m_prepareActions;  // 0x68
    eastl::vector<std::function<void(GameCore::Player::Instance &, const GameCore::Player::Instance &)>> m_takeActions;  // 0x88
    eastl::vector<std::function<FixedPointT<8>(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection)>> m_dealEvaluatorActions;  // 0xa8
    eastl::vector<bool> m_reevaluateForDeals;  // 0xc8
};

} // namespace GameCore::AI
