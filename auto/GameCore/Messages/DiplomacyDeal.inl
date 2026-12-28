#pragma once
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Platform/String.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/MemoryOStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
namespace GameCore::Messages {
inline DiplomacyDeal::DiplomacyDeal(
    GameCore::Diplomacy::Deal::ProposalAction eActionType,
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const GameCore::Diplomacy::Deal::Instance& kDeal)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eActionType, eFromPlayer, eToPlayer, kDeal);
}
}
namespace GameCore::Messages {
inline const char * DiplomacyDeal::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* DiplomacyDeal::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h",
                31, 51, 0) DiplomacyDeal;
}
}
