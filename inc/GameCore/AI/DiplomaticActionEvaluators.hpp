#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "FixedPointT.hpp"
#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AllianceTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/WarTypes.hpp"
#include "uint.hpp"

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
    ~DiplomaticActionEvaluators() = default;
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
