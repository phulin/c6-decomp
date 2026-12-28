#pragma once
#include "GameCore/Unit/Operations/XP2/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline RemoveFeature * RemoveFeature::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveFeature.cpp",
        35, 51, 0) RemoveFeature();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes RemoveFeature::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline RemoveFeature::RemoveFeature() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
