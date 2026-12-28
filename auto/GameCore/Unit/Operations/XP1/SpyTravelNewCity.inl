#pragma once
#include "GameCore/Unit/Operations/XP1/SpyTravelNewCity.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.inl"
namespace GameCore::Unit::Operations::XP1 {
inline SpyTravelNewCity * SpyTravelNewCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyTravelNewCity.cpp",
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
