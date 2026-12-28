#pragma once
#include "GameCore/Messages/UnitOperation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Unit/Operations/Request.inl"
#include "Platform/String.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
namespace GameCore::Messages {
inline const char * UnitOperation::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* UnitOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h",
                29, 51, 0) UnitOperation();
}
}
