#pragma once
#include "GameCore/Unit/Operations/XP2/RemoveImprovement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_RemoveImprovement.cpp"),
        32, 51, 0) RemoveImprovement();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
