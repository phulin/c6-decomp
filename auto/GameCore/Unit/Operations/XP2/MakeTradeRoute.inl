#pragma once
#include "GameCore/Unit/Operations/XP2/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_MakeTradeRoute.cpp",
        37, 51, 0) MakeTradeRoute();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline MakeTradeRoute::MakeTradeRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
