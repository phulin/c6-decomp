#include "GameCore/Unit/IInstance.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/WorldBuilder/Unit/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Unit/Functions.hpp"
#include "GameCore/WorldBuilder/Unit/CommandCreate.hpp"
#include "au/GameCore/WorldBuilder/Unit/CommandCreate.cpp.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73d20
const char * CommandCreate::GetName() const {
    return "Create Unit";
}



} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73d30
bool CommandCreate::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d73dc0
bool CommandCreate::CanUndo() const {
    return IsValidID();
}

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73cc0
CommandCreate::CommandCreate(GameCore::Unit::Instance * pkUnit) : GameCore::WorldBuilder::Unit::BaseCommand(pkUnit) {
    if (pkUnit) m_kLocation = pkUnit->GetLocation();
}

} // namespace GameCore::WorldBuilder::Unit
