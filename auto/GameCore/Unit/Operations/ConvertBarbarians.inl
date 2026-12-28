#pragma once
#include "GameCore/Unit/Operations/ConvertBarbarians.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline ConvertBarbarians * ConvertBarbarians::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ConvertBarbarians.cpp",
        28, 51, 0) ConvertBarbarians();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes ConvertBarbarians::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline ConvertBarbarians::ConvertBarbarians() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
