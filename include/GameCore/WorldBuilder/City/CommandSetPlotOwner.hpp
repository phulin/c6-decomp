#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"

namespace GameCore::WorldBuilder::City {

class CommandSetPlotOwner : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d58af0
    CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d58b90
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58ba0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58bb0
    virtual bool Redo();
    // XP2 declaration 0x2d58bc0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
    // XP2 declaration 0x2d58cd0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58ce0
    virtual bool Undo();
    // XP2 declaration 0x2d5a880
    virtual ~CommandSetPlotOwner();
    // XP2 declaration 0x2d5a8a0
    virtual unsigned int GetType() const;
private:
    GameCore::Player::CityID m_ePrevOwner;  // 0x10
    GameCore::PlotCoord m_kLocation;  // 0x18
};

} // namespace GameCore::WorldBuilder::City
