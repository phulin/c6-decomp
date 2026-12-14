#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::AI {

class HomelandUnit {
public:
    HomelandUnit();
    void SetID(unsigned int id);
    void SetMarkComplete(bool mark);
    void SetUnitOrder(const GameCore::Unit::Operations::Request & request);
    ~HomelandUnit();
    void SetUnitCommand(const GameCore::Unit::Commands::Request & request);
    int GetID() const;
    const GameCore::Unit::Operations::Request & GetUnitOrder() const;
    bool MarkComplete() const;
    const GameCore::Unit::Commands::Request & GetUnitCommand() const;
    HomelandUnit(const GameCore::AI::HomelandUnit &);
    HomelandUnit(GameCore::AI::HomelandUnit &&);
private:
    unsigned int m_id;  // 0x0
    int m_movesToTarget;  // 0x4
    bool m_markComplete;  // 0x8
    GameCore::Unit::Commands::Request m_command;  // 0x10
    GameCore::Unit::Operations::Request m_order;  // 0x30
};

} // namespace GameCore::AI
