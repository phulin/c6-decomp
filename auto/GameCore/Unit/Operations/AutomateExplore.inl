#pragma once
#include "GameCore/Unit/Operations/AutomateExplore.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline AutomateExplore * AutomateExplore::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AutomateExplore.cpp",
        31, 51, 0) AutomateExplore();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes AutomateExplore::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline AutomateExplore::AutomateExplore() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline AutomateExplore::ClassParameters * AutomateExplore::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const AutomateExplore::ClassParameters * AutomateExplore::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
