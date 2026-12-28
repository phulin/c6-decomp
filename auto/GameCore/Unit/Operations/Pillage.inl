#pragma once
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "FAutoVariableAccess.inl"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline Pillage * Pillage::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.cpp",
        45, 51, 0) Pillage();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes Pillage::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline ImprovementTypes Pillage::GetRequestImprovementType(const SharedParameters::InstanceRef pkOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(pkOperationRequest.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}
}
namespace GameCore::Unit::Operations {
inline void Pillage::SetAsRequestImprovementType(SharedParameters::InstanceRef pkOperationRequest, ImprovementTypes improvement) {
    if (pkOperationRequest) static_cast<ClassParameters *>(pkOperationRequest.get())->eImprovementType = improvement;
}
}
namespace GameCore::Unit::Operations {
inline Pillage::ClassParameters * Pillage::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const Pillage::ClassParameters * Pillage::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
