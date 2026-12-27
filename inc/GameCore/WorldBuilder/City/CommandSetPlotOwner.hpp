#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandSetPlotOwner : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-783801186), };
protected:
    GameCore::Player::CityID m_ePrevOwner;
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d5a8a0
    virtual uint GetType() const;
    // XP2 declaration 0x2d58af0
    CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d58b90
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58cd0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58ce0
    virtual bool Undo();
    // XP2 declaration 0x2d58ba0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58bb0
    virtual bool Redo();
    // XP2 declaration 0x2d58bc0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
};

} // namespace GameCore::WorldBuilder::City
