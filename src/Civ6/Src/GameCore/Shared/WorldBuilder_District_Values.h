#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::District::DistrictValueTypes {

enum class Types : uint { Pillaged = 1853290603, };

} // namespace GameCore::WorldBuilder::District::DistrictValueTypes

namespace GameCore::WorldBuilder { class ValueChangeHandler; }

namespace GameCore::WorldBuilder::District {

using DistrictValueHandler = GameCore::WorldBuilder::ValueChangeHandler;

} // namespace GameCore::WorldBuilder::District

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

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

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::District {

// Linux XP2 RVA 0x2d5a640
inline PillagedHandler::PillagedHandler(ChangedObjects* pkChangedObjects) : DistrictValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::District
