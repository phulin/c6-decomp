#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "GameCore/WorldBuilder/City/CityValueHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class PopulationHandler : public GameCore::WorldBuilder::City::CityValueHandler {
    // XP2 declaration 0x2d5cc20
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5cc80
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5cc10
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);
public:
    // XP2 declaration 0x2d5a620
    PopulationHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};

} // namespace GameCore::WorldBuilder::City
