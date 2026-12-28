#pragma once
#include "GameCore/Unit/Operations/XP2/SpreadReligion.hpp"
#include "GameCore/Unit/IInstanceCoordinates.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.inl"
#include "GameCore/City/ReligiousFollowerChangeReason.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Religion.inl"
#include "GameCore/Unit/ReligionInitiation.inl"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline SpreadReligion * SpreadReligion::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpreadReligion.cpp",
        36, 51, 0) SpreadReligion();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes SpreadReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline SpreadReligion::SpreadReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
