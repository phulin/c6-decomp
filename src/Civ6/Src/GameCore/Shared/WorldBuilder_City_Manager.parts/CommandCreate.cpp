#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "au/GameCore/WorldBuilder/City/CommandCreate.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d587f0
const char * CommandCreate::GetName() const {
    return "Create City";
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58800
bool CommandCreate::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d588f0
bool CommandCreate::CanUndo() const {
    return IsValidID();
}

// Linux XP2 RVA 0x2d58900
bool CommandCreate::Undo() {
    auto* city = GetCity();
    if (city) {
        GameCore::City::Manager::Destroy(city, true);
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58760
CommandCreate::CommandCreate(GameCore::City::Instance * pkCity) : GameCore::WorldBuilder::City::BaseCommand(pkCity) {
    if (pkCity) {
        m_kLocation = pkCity->GetLocation();
        m_szName = pkCity->GetName();
    }
}

} // namespace GameCore::WorldBuilder::City
