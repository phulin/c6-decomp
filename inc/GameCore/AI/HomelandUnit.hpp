#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class HomelandUnit {
    uint m_id;
    int m_movesToTarget;
    bool m_markComplete;
    GameCore::Unit::Commands::Request m_command;
    GameCore::Unit::Operations::Request m_order;
public:
    // XP2 declaration 0x2134b80
    HomelandUnit();
    bool operator<(const GameCore::AI::HomelandUnit &) const;
    // XP2 declaration 0x213ca30
    void SetID(uint id);
    // XP2 declaration 0x213d0f0
    int GetID() const;
    void SetMovesToTarget(int);
    int GetMovesToTarget() const;
    // XP2 declaration 0x213ca40
    void SetMarkComplete(bool mark);
    // XP2 declaration 0x213d110
    bool MarkComplete() const;
    // XP2 declaration 0x213cd00
    void SetUnitCommand(const GameCore::Unit::Commands::Request & request);
    // XP2 declaration 0x213d1b0
    const GameCore::Unit::Commands::Request & GetUnitCommand() const;
    // XP2 declaration 0x213ca50
    void SetUnitOrder(const GameCore::Unit::Operations::Request & request);
    // XP2 declaration 0x213d100
    const GameCore::Unit::Operations::Request & GetUnitOrder() const;
};

} // namespace GameCore::AI
