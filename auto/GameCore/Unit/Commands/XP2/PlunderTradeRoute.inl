#pragma once
#include "GameCore/Unit/Commands/XP2/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/FavorChangeReason.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
namespace GameCore::Unit::Commands::XP2 {
inline PlunderTradeRoute* PlunderTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_PlunderTradeRoute.cpp",
        31, 51, 0) PlunderTradeRoute();
}
}
namespace GameCore::Unit::Commands::XP2 {
inline PlunderTradeRoute::PlunderTradeRoute() {
    m_uiCommandTypeHash = Types::PLUNDER_TRADE_ROUTE;
}
}
