#pragma once
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/String.hpp"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "Platform/Memory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::Messages {
inline CityCommand::CityCommand(
    const GameCore::Player::ComponentID& kCityOrDistrict,
    const GameCore::City::Commands::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kCityOrDistrict, kRequest);
}
}
namespace GameCore::Messages {
inline const char * CityCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CityCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h",
                28, 51, 0) CityCommand();
}
}
