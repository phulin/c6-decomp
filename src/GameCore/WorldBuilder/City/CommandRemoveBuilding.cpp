#include "GameCore/City/Instance.inl"
#include "auto/GameCore/Requirements/Results.inl"
#include "auto/GameCore/City/Instance.inl"
#include "GameCore/WorldBuilder/Command/ApplyTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/CommandRemoveBuilding.hpp"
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

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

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
