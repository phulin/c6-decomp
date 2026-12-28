#pragma once
#include "GameCore/Unit/Operations/RemoveImprovement.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::Unit::Operations {
inline RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.cpp",
        30, 51, 0) RemoveImprovement();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
