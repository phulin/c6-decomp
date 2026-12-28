#pragma once
#include "GameCore/Unit/Commands/WonderProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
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
inline WonderProduction* WonderProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_WonderProduction.cpp",
        32, 51, 0) WonderProduction();
}
}
namespace GameCore::Unit::Commands {
inline WonderProduction::WonderProduction() {
    m_uiCommandTypeHash = Types::WONDER_PRODUCTION;
}
}
