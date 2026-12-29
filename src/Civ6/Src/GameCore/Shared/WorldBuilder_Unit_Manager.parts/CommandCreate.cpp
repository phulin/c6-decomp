#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Unit/Functions.hpp"
#include "au/GameCore/WorldBuilder/Unit/CommandCreate.cpp.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73d20
const char * CommandCreate::GetName() const {
    return "Create Unit";
}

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
