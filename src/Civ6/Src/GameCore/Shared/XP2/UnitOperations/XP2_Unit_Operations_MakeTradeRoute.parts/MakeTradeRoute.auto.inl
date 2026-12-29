#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_MakeTradeRoute.cpp"),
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
