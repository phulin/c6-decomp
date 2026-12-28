#pragma once
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InstanceArray.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline TeleportTo * TeleportTo::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.cpp",
        34, 51, 0) TeleportTo();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes TeleportTo::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline TeleportTo::TeleportTo() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline TeleportTo::ClassParameters * TeleportTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const TeleportTo::ClassParameters * TeleportTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
