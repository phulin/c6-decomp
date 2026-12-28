#pragma once
#include "GameCore/Unit/Operations/Retrain.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameEffects/Instance.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline GameCore::Unit::Operations::Retrain * Retrain::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Retrain.cpp",
        21, 51, 0) Retrain();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes Retrain::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline Retrain::Retrain() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
