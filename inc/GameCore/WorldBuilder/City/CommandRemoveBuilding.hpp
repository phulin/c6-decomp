#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandRemoveBuilding : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1063926713, };
protected:
    GameCore::BuildingTypes m_eBuilding;
    uint m_uiPrevConstructionPercent;
    GameCore::PlotCoord m_kPrevLocation;
public:
    // XP2 declaration 0x2d5a900
    virtual uint GetType() const;
    // XP2 declaration 0x2d58ef0
    CommandRemoveBuilding();
    // XP2 declaration 0x2d58f30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d59020
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59130
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59140
    virtual bool Undo();
    // XP2 declaration 0x2d59030
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59040
    virtual bool Redo();
    // XP2 declaration 0x2d59050
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
};

} // namespace GameCore::WorldBuilder::City
