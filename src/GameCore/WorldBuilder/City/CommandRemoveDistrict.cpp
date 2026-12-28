#include "auto/GameCore/Requirements/Results.inl"
#include "GameCore/City/Instance.inl"
#include "auto/GameCore/City/Instance.inl"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/CommandRemoveDistrict.hpp"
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

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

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
