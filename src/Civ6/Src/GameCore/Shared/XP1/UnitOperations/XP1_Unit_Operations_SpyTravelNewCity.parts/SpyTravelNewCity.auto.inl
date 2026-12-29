#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyTravelNewCity.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
namespace GameCore::Unit::Operations::XP1 {
inline SpyTravelNewCity * SpyTravelNewCity::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_OPERATIONS("XP1_Unit_Operations_SpyTravelNewCity.cpp"),
        36, 51, 0) SpyTravelNewCity();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline UnitOperationTypes SpyTravelNewCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP1 {
inline SpyTravelNewCity::SpyTravelNewCity() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
