#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "au/GameCore/WorldBuilder/City/CommandCreateBuilding.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58d90
const char * CommandCreateBuilding::GetName() const {
    return "City Create Building";
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58de0
bool CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<unsigned int>(m_eBuilding))) {
        if (eType == GameCore::WorldBuilder::Command::REDO) {
            if (city->GetBuildQueue().CanConstruct(m_eBuilding, kResults, false, false, false, false, false)) return city->EditBuildQueue().CreateBuilding(m_eBuilding, m_kLocation, m_uiConstructionPercent, false, false);
            return false;
        }
        city->EditBuildings().RemoveBuilding(m_eBuilding);
        city->EditBuildQueue().RemoveBuilding(m_eBuilding);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d58eb0
bool CommandCreateBuilding::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58db0
bool CommandCreateBuilding::Redo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::REDO, results);
}

// Linux XP2 RVA 0x2d58ec0
bool CommandCreateBuilding::Undo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::UNDO, results);
}

} // namespace GameCore::WorldBuilder::City
