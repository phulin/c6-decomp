#pragma once

#include "XP2/Types.hpp"

namespace GameCore::WorldBuilder::District {

// Native base: public GameCore::WorldBuilder::District::DistrictValueHandler
class PillagedHandler {
public:
    // XP2 declaration 0x2d5a640
    PillagedHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
private:
    // XP2 declaration 0x2d5deb0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, unsigned int uiType);
    // XP2 declaration 0x2d5dec0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5df30
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
public:
    // XP2 declaration 0x2d5dfa0
    virtual ~PillagedHandler();
};

} // namespace GameCore::WorldBuilder::District
