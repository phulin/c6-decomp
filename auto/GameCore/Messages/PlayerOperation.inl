#pragma once
#include "GameCore/Messages/PlayerOperation.hpp"
#include "AutoVariableString.hpp"
#include "Platform/String.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
namespace GameCore::Messages {
inline void PlayerOperation::Init(
    GameCore::PlayerTypes ePlayer,
    const GameCore::Player::Operations::Request& kRequest) {
    m_ePlayer = ePlayer;
    m_kRequest = kRequest;
}
}
namespace GameCore::Messages {
inline const char * PlayerOperation::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h",
                28, 51, 0) PlayerOperation();
}
}
