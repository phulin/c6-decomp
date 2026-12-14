#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "FixedPointT.hpp"
#include <vector>

namespace GameCore::AI {

// Native base: public Platform::Job
class CultureAi_GreatWorks {
public:
    // XP2 declaration 0x203de40
    GameCore::AI::CultureAi_GreatWorks & operator=(const GameCore::AI::CultureAi_GreatWorks &);
    // XP2 declaration 0x2046c80
    // XP2 declaration 0x2059b20
    virtual ~CultureAi_GreatWorks();
    // XP2 declaration 0x2046d00
    GameCore::AI::CultureAi_GreatWorks & operator=(GameCore::AI::CultureAi_GreatWorks &&);
    // XP2 declaration 0x2051800
    void ResetTurn();
    // XP2 declaration 0x2053f40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2053f80
    CultureAi_GreatWorks();
    // XP2 declaration 0x2054010
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2054050
    void DoTurnActivate();
    // XP2 declaration 0x2054060
    void ExecuteRequests();
    // XP2 declaration 0x2054130
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex index) const;
    // XP2 declaration 0x2054d10
    virtual void Execute(const uint32_t nThreadID);
private:
    // XP2 declaration 0x2055950
    void CalculateGreatWorkValues();
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // 0x28
    bool m_doneOffTurn;  // 0x30
    std::vector<FixedPointT<8>> m_greatWorkValues;  // 0x38
    std::vector<FixedPointT<8>> m_workingGreatWorkValues;  // 0x50
    std::vector<GameCore::Player::Operations::Request> m_requests;  // 0x68
};

} // namespace GameCore::AI
