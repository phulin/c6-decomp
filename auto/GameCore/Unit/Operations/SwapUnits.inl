#pragma once
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/InstanceArray.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline SwapUnits * SwapUnits::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.cpp",
        21, 51, 0) SwapUnits();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes SwapUnits::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline SwapUnits::SwapUnits() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline SwapUnits::ClassParameters * SwapUnits::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const SwapUnits::ClassParameters * SwapUnits::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
