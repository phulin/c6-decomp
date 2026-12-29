#pragma once
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::City::Operations::XP2 {
inline GameCore::City::Operations::XP2::Build * Build::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_CITY_OPERATIONS("XP2_City_Operations_Build.cpp"),
        29, 51, 0) Build();
}
}
namespace GameCore::City::Operations::XP2 {
inline Build::Build() {
    m_uiOperationTypeHash = 0x2c0f4a46u;
}
}
