#include "GameCore/Unit/Commands/XP2/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d939b0
void PlunderTradeRoute::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93a30
PlunderTradeRoute* PlunderTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_PlunderTradeRoute.cpp",
        31, 51, 0) PlunderTradeRoute();
}

// Linux XP2 RVA 0x2d93aa0
PlunderTradeRoute::PlunderTradeRoute() {
    m_uiCommandTypeHash = Types::PLUNDER_TRADE_ROUTE;
}

} // namespace GameCore::Unit::Commands::XP2
