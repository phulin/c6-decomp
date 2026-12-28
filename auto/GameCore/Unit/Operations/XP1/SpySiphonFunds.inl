#pragma once
#include "GameCore/Unit/Operations/XP1/SpySiphonFunds.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP1 {
inline SpySiphonFunds * SpySiphonFunds::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySiphonFunds.cpp",
        36, 51, 0) SpySiphonFunds();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline UnitOperationTypes SpySiphonFunds::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP1 {
inline SpySiphonFunds::SpySiphonFunds() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
