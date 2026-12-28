#include "GameCore/City/Instance.inl"
#include "auto/GameCore/City/Instance.inl"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "auto/GameCore/Requirements/Results.inl"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/CommandCreateDistrict.hpp"
#include "au/GameCore/WorldBuilder/City/CommandCreateDistrict.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d591f0
const char * CommandCreateDistrict::GetName() const {
    return "City Create District";
}



} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59240
bool CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(m_eDistrict))) {
        if (eType == static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1)) {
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
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1), GameCore::Requirements::Results());
}

// Linux XP2 RVA 0x2d59320
bool CommandCreateDistrict::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0), GameCore::Requirements::Results());
}

} // namespace GameCore::WorldBuilder::City
