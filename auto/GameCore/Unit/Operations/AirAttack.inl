#pragma once
#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/CombatTypes.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline AirAttack * AirAttack::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.cpp",
        27, 51, 0) AirAttack();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes AirAttack::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline AirAttack::AirAttack() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline AirAttack::ClassParameters * AirAttack::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const AirAttack::ClassParameters * AirAttack::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
