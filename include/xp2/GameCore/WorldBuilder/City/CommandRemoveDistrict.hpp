#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/City/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::City {

class CommandRemoveDistrict : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d59350
    CommandRemoveDistrict();
    // XP2 declaration 0x2d59390
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d59470
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59480
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59490
    virtual bool Redo();
    // XP2 declaration 0x2d594a0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
    // XP2 declaration 0x2d59570
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59580
    virtual bool Undo();
    // XP2 declaration 0x2d5a940
    virtual ~CommandRemoveDistrict();
    // XP2 declaration 0x2d5a960
    virtual unsigned int GetType() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x10
    unsigned int m_uiPrevConstructionPercent;  // 0x14
    GameCore::PlotCoord m_kPrevLocation;  // 0x18
};

} // namespace xp2::GameCore::WorldBuilder::City
