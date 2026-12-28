#pragma once
#include "GameCore/Unit/Operations/ReligiousHeal.hpp"
#include "GameCore/Unit/IInstanceCoordinates.inl"
#include "GameCore/Unit/IInstance.inl"
#include "Types/Vector.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.inl"
#include "GameCore/Unit/ReligionHealCharges.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline ReligiousHeal * ReligiousHeal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.cpp",
        33, 51, 0) ReligiousHeal();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes ReligiousHeal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline ReligiousHeal::ReligiousHeal() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
