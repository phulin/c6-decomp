#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// Native base: public GameCore::WorldBuilder::City::CityValueHandler
class PopulationHandler {
public:
    // XP2 declaration 0x2d5a620
    PopulationHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
private:
    // XP2 declaration 0x2d5cc10
    virtual bool Validate(const GameCore::Player::ComponentID & kID, unsigned int uiType);
    // XP2 declaration 0x2d5cc20
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5cc80
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
public:
    // XP2 declaration 0x2d5ccf0
    virtual ~PopulationHandler();
};

} // namespace xp2::GameCore::WorldBuilder::City
