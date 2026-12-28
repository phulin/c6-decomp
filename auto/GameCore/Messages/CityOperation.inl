#pragma once
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/String.hpp"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::Messages {
inline CityOperation::CityOperation(
    const GameCore::Player::ComponentID& kCity,
    const GameCore::City::Operations::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kCity, kRequest);
}
}
namespace GameCore::Messages {
inline const char * CityOperation::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CityOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h",
                28, 51, 0) CityOperation();
}
}
