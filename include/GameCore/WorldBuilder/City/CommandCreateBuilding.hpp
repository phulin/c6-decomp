#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/Requirements/Results.hpp"

namespace GameCore::WorldBuilder::City {

class CommandCreateBuilding : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d58cf0
    CommandCreateBuilding();
    // XP2 declaration 0x2d58d30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d58d90
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58da0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58db0
    virtual bool Redo();
    // XP2 declaration 0x2d58de0
    // DWARF: bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
    // XP2 declaration 0x2d58eb0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58ec0
    virtual bool Undo();
    // XP2 declaration 0x2d5a8b0
    virtual ~CommandCreateBuilding();
    // XP2 declaration 0x2d5a8d0
    virtual unsigned int GetType() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x10
    unsigned int m_uiConstructionPercent;  // 0x14
    GameCore::PlotCoord m_kLocation;  // 0x18
};

} // namespace GameCore::WorldBuilder::City
