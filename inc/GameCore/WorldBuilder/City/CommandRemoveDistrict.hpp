#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandRemoveDistrict : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-272363798), };
protected:
    GameCore::DistrictTypes m_eDistrict;
    uint m_uiPrevConstructionPercent;
    GameCore::PlotCoord m_kPrevLocation;
public:
    // XP2 declaration 0x2d5a960
    virtual uint GetType() const;
    // XP2 declaration 0x2d59350
    CommandRemoveDistrict();
    // XP2 declaration 0x2d59390
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d59470
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59570
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59580
    virtual bool Undo();
    // XP2 declaration 0x2d59480
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59490
    virtual bool Redo();
    // XP2 declaration 0x2d594a0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
};

} // namespace GameCore::WorldBuilder::City
