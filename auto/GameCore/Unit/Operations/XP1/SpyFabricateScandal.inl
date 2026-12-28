#pragma once
#include "GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceEditEspionage.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/EspionageEscaping.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Governor/Instance.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Random.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "String/BasicT.inl"
#include "FixedPointT.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP1 {
inline SpyFabricateScandal * SpyFabricateScandal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFabricateScandal.cpp",
        40, 51, 0) SpyFabricateScandal();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline SpyFabricateScandal::SpyFabricateScandal() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
