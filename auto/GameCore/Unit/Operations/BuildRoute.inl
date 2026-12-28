#pragma once
#include "GameCore/Unit/Operations/BuildRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/FieldStreams.inl"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::Unit::Operations {
inline BuildRoute * BuildRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildRoute.cpp",
        30, 51, 0) BuildRoute();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes BuildRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
