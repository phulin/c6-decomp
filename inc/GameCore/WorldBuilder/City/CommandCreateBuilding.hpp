#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore::Requirements { struct Results; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandCreateBuilding : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1563216868, };
protected:
    GameCore::BuildingTypes m_eBuilding;
    uint m_uiConstructionPercent;
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d5a8d0
    virtual uint GetType() const;
    // XP2 declaration 0x2d58cf0
    CommandCreateBuilding();
    // XP2 declaration 0x2d58d30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d58d90
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58eb0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58ec0
    virtual bool Undo();
    // XP2 declaration 0x2d58da0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58db0
    virtual bool Redo();
    // XP2 declaration 0x2d58de0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
};

} // namespace GameCore::WorldBuilder::City
