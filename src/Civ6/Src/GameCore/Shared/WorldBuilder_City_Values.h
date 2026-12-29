#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::City::CityValueTypes {

enum class Types : uint { Population = 82533415, };

} // namespace GameCore::WorldBuilder::City::CityValueTypes

namespace GameCore::WorldBuilder { class ValueChangeHandler; }

namespace GameCore::WorldBuilder::City {

using CityValueHandler = GameCore::WorldBuilder::ValueChangeHandler;

} // namespace GameCore::WorldBuilder::City

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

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

// Linux XP2 RVA 0x2d5a620
inline PopulationHandler::PopulationHandler(ChangedObjects* pkChangedObjects) : CityValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::City
