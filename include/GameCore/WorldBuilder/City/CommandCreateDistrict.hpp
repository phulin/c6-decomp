#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/Requirements/Results.hpp"

namespace GameCore::WorldBuilder::City {

class CommandCreateDistrict : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d59150
    CommandCreateDistrict();
    // XP2 declaration 0x2d59190
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d591f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59200
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59210
    virtual bool Redo();
    // XP2 declaration 0x2d59240
    // DWARF: bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
    // XP2 declaration 0x2d59310
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59320
    virtual bool Undo();
    // XP2 declaration 0x2d5a910
    virtual ~CommandCreateDistrict();
    // XP2 declaration 0x2d5a930
    virtual unsigned int GetType() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x10
    unsigned int m_uiConstructionPercent;  // 0x14
    GameCore::PlotCoord m_kLocation;  // 0x18
};

} // namespace GameCore::WorldBuilder::City
