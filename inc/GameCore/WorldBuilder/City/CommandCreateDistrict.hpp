#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore::Requirements { struct Results; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandCreateDistrict : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-1920794953), };
protected:
    GameCore::DistrictTypes m_eDistrict;
    uint m_uiConstructionPercent;
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d5a930
    virtual uint GetType() const;
    // XP2 declaration 0x2d59150
    CommandCreateDistrict();
    // XP2 declaration 0x2d59190
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d591f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59310
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59320
    virtual bool Undo();
    // XP2 declaration 0x2d59200
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59210
    virtual bool Redo();
    // XP2 declaration 0x2d59240
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
};

} // namespace GameCore::WorldBuilder::City
