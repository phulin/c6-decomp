#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class HomelandUnit {
public:
    // XP2 declaration 0x2134b80
    HomelandUnit();
    // XP2 declaration 0x213ca30
    void SetID(unsigned int id);
    // XP2 declaration 0x213ca40
    void SetMarkComplete(bool mark);
    // XP2 declaration 0x213ca50
    void SetUnitOrder(const GameCore::Unit::Operations::Request & request);
    // XP2 declaration 0x213cc50
    ~HomelandUnit();
    // XP2 declaration 0x213cd00
    void SetUnitCommand(const GameCore::Unit::Commands::Request & request);
    // XP2 declaration 0x213d0f0
    int GetID() const;
    // XP2 declaration 0x213d100
    const GameCore::Unit::Operations::Request & GetUnitOrder() const;
    // XP2 declaration 0x213d110
    bool MarkComplete() const;
    // XP2 declaration 0x213d1b0
    const GameCore::Unit::Commands::Request & GetUnitCommand() const;
    // XP2 declaration 0x2140210
    HomelandUnit(const GameCore::AI::HomelandUnit &);
    // XP2 declaration 0x21402d0
    HomelandUnit(GameCore::AI::HomelandUnit &&);
private:
    unsigned int m_id;  // 0x0
    int m_movesToTarget;  // 0x4
    bool m_markComplete;  // 0x8
    xp2::Type<"GameCore::Unit::Commands::Request"> m_command;  // 0x10
    xp2::Type<"GameCore::Unit::Operations::Request"> m_order;  // 0x30
};

} // namespace xp2::GameCore::AI
