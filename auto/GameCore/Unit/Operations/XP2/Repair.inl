#pragma once
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline Repair * Repair::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.cpp",
        36, 51, 0) Repair();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes Repair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
