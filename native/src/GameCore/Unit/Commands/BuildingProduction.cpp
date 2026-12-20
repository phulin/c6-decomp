#include "GameCore/Unit/Commands/BuildingProduction.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7e950
void BuildingProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7e9d0
BuildingProduction* BuildingProduction::Create() {
    return new BuildingProduction();
}

// Linux XP2 RVA 0x2d7ea30
BuildingProduction::BuildingProduction() {
    m_uiCommandTypeHash = Types::BUILDING_PRODUCTION;
}

// Linux XP2 RVA 0x2d7ea10
GameCore::UnitCommandTypes BuildingProduction::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::BUILDING_PRODUCTION);
}

} // namespace GameCore::Unit::Commands
