#pragma once
#include "GameCore/Unit/Commands/BuildingProduction.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline BuildingProduction* BuildingProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_BuildingProduction.cpp",
        32, 51, 0) BuildingProduction();
}
}
namespace GameCore::Unit::Commands {
inline BuildingProduction::BuildingProduction() {
    m_uiCommandTypeHash = Types::BUILDING_PRODUCTION;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes BuildingProduction::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::BUILDING_PRODUCTION);
}
}
