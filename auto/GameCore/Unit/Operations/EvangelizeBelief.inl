#pragma once
#include "GameCore/Unit/Operations/EvangelizeBelief.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline EvangelizeBelief * EvangelizeBelief::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_EvangelizeBelief.cpp"),
        32, 51, 0) EvangelizeBelief();
}
}
namespace GameCore::Unit::Operations {
inline EvangelizeBelief::EvangelizeBelief() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
