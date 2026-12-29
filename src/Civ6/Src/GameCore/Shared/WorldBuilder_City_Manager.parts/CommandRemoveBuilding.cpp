#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "au/GameCore/WorldBuilder/City/CommandRemoveBuilding.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59020
const char * CommandRemoveBuilding::GetName() const {
    return "City Remove Building";
}

// Linux XP2 RVA 0x2d59040
bool CommandRemoveBuilding::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d59140
bool CommandRemoveBuilding::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59050
bool CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<unsigned int>(m_eBuilding))) {
        if (eType == static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1)) {
            city->EditBuildings().RemoveBuilding(m_eBuilding);
            city->EditBuildQueue().RemoveBuilding(m_eBuilding);
            return true;
        }
        GameCore::Requirements::Results results;
        auto& buildQueue = city->GetBuildQueue();
        if (buildQueue.CanConstruct(m_eBuilding, results, false, false, false, false, false)) return city->EditBuildQueue().CreateBuilding(m_eBuilding, m_kPrevLocation, m_uiPrevConstructionPercent, false, false);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d59130
bool CommandRemoveBuilding::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::City

#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/WorldBuilder/City/CommandRemoveDistrict.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59470
const char * CommandRemoveDistrict::GetName() const {
    return "City Remove District";
}

// Linux XP2 RVA 0x2d59490
bool CommandRemoveDistrict::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d59580
bool CommandRemoveDistrict::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d594a0
bool CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(m_eDistrict))) {
        if (eType == static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1)) {
            city->EditDistricts().RemoveDistrict(m_eDistrict);
            city->EditBuildQueue().RemoveDistrict(m_eDistrict);
            return true;
        }
        GameCore::Requirements::Results results;
        auto& buildQueue = city->GetBuildQueue();
        if (buildQueue.CanZone(m_eDistrict, m_kPrevLocation, results, false, false, false)) return city->EditBuildQueue().CreateDistrict(m_eDistrict, m_kPrevLocation, m_uiPrevConstructionPercent);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d59570
bool CommandRemoveDistrict::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::City
