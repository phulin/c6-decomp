#pragma once
#include "GameCore/Unit/Operations/TeleportToCity.hpp"
namespace GameCore::Unit::Operations {
inline TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
#include "Data/TypedVariant.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.inl"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/UnitID.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline TeleportToCity * TeleportToCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportToCity.cpp",
        35, 51, 0) TeleportToCity();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes TeleportToCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline TeleportToCity::ClassParameters * TeleportToCity::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const TeleportToCity::ClassParameters * TeleportToCity::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
