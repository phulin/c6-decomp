#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/City/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::City {

class CommandRemoveBuilding : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d58ef0
    CommandRemoveBuilding();
    // XP2 declaration 0x2d58f30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d59020
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59030
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59040
    virtual bool Redo();
    // XP2 declaration 0x2d59050
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
    // XP2 declaration 0x2d59130
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59140
    virtual bool Undo();
    // XP2 declaration 0x2d5a8e0
    virtual ~CommandRemoveBuilding();
    // XP2 declaration 0x2d5a900
    virtual unsigned int GetType() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x10
    unsigned int m_uiPrevConstructionPercent;  // 0x14
    GameCore::PlotCoord m_kPrevLocation;  // 0x18
};

} // namespace xp2::GameCore::WorldBuilder::City
