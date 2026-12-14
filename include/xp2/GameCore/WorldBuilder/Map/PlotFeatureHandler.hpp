#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// Native base: public GameCore::WorldBuilder::Map::PlotValueHandler
class PlotFeatureHandler {
public:
    // XP2 declaration 0x2d61520
    PlotFeatureHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
private:
    // XP2 declaration 0x2d67170
    virtual bool Validate(const GameCore::Player::ComponentID & kID, unsigned int uiType);
    // XP2 declaration 0x2d67180
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d67250
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
public:
    // XP2 declaration 0x2d672f0
    virtual ~PlotFeatureHandler();
};

} // namespace xp2::GameCore::WorldBuilder::Map
