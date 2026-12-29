#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "au/GameCore/WorldBuilder/City/CommandCreateDistrict.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d591f0
const char * CommandCreateDistrict::GetName() const {
    return "City Create District";
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59240
bool CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(m_eDistrict))) {
        if (eType == GameCore::WorldBuilder::Command::REDO) {
            if (city->GetBuildQueue().CanZone(m_eDistrict, m_kLocation, kResults, false, false, false)) return city->EditBuildQueue().CreateDistrict(m_eDistrict, m_kLocation, m_uiConstructionPercent);
            return false;
        }
        city->EditDistricts().RemoveDistrict(m_eDistrict);
        city->EditBuildQueue().RemoveDistrict(m_eDistrict);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d59310
bool CommandCreateDistrict::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d59210
bool CommandCreateDistrict::Redo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::REDO, results);
}

// Linux XP2 RVA 0x2d59320
bool CommandCreateDistrict::Undo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::UNDO, results);
}

} // namespace GameCore::WorldBuilder::City
