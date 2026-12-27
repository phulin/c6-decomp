#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "GameCore/WorldBuilder/District/DistrictValueHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::District {

class PillagedHandler : public GameCore::WorldBuilder::District::DistrictValueHandler {
    // XP2 declaration 0x2d5dec0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5df30
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5deb0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);
public:
    // XP2 declaration 0x2d5a640
    PillagedHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};

} // namespace GameCore::WorldBuilder::District
