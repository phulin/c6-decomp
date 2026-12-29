#pragma once
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Reconstruction/inc/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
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
                C6_SRC_CORE_COMMON_MESSAGES("Messages_PlayerOperations.h"),
                28, 51, 0) PlayerOperation();
}
}
