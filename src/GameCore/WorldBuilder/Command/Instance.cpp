#include "GameCore/WorldBuilder/Command/Instance.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "au/GameCore/WorldBuilder/Command/Instance.cpp.h"

// Linux XP2 RVA 0x2d5a810
bool GameCore::WorldBuilder::Command::Instance::IsValid() const {
    return true;
}

// Linux XP2 RVA 0x2d5cd10
GameCore::WorldBuilder::Command::Instance::Instance() = default;

// Linux XP2 RVA 0x2d5cd20
// Linux XP2 RVA 0x2d5cd30
GameCore::WorldBuilder::Command::Instance::~Instance() = default;
