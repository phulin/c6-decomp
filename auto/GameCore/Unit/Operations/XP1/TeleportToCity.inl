#pragma once
#include "GameCore/Unit/Operations/XP1/TeleportToCity.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.inl"
#include "GameCore/Player/Instance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP1 {
inline void TeleportToCity::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::Unit::Operations::XP1 {
inline TeleportToCity * TeleportToCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_TeleportToCity.cpp",
        34, 51, 0) TeleportToCity();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline UnitOperationTypes TeleportToCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP1 {
inline TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
