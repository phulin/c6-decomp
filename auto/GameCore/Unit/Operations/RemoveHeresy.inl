#pragma once
#include "GameCore/Unit/Operations/RemoveHeresy.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
namespace GameCore::Unit::Operations {
inline RemoveHeresy * RemoveHeresy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.cpp",
        34, 51, 0) RemoveHeresy();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes RemoveHeresy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline RemoveHeresy::RemoveHeresy() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
