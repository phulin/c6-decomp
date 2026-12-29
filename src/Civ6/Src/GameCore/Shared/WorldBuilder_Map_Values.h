#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Map::PlotValueTypes {

enum class Types : uint { Feature = 798339845, Dynamic = 2078919895, };

} // namespace GameCore::WorldBuilder::Map::PlotValueTypes

namespace GameCore::WorldBuilder { class ValueChangeHandler; }

namespace GameCore::WorldBuilder::Map {

using PlotValueHandler = GameCore::WorldBuilder::ValueChangeHandler;

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

namespace GameCore::WorldBuilder::Map {

class PlotFeatureHandler : public GameCore::WorldBuilder::Map::PlotValueHandler {
    // XP2 declaration 0x2d67180
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d67250
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d67170
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);
public:
    // XP2 declaration 0x2d61520
    PlotFeatureHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};

// Linux XP2 RVA 0x2d61520
inline PlotFeatureHandler::PlotFeatureHandler(ChangedObjects* pkChangedObjects) : PlotValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Map
