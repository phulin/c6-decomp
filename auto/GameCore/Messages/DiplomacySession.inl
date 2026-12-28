#pragma once
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "Platform/String.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Localization/String.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::Messages {
inline void DiplomacySession::Init(
    GameCore::Diplomacy::SessionID id,
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    GameCore::PlayerTypes eFromPlayer) {
    m_id = id;
    m_eCommand = eCommand;
    m_eFromPlayer = eFromPlayer;
}
}
namespace GameCore::Messages {
inline void DiplomacySession::Init(
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    const GameCore::Diplomacy::Statement::Instance* pkStatement) {
    m_id = pkStatement->GetSessionID();
    m_eCommand = eCommand;
    m_eFromPlayer = pkStatement->GetFromPlayer();
    pkStatement->ToVariants(m_kStatement, nullptr);
}
}
namespace GameCore::Messages {
inline const char * DiplomacySession::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* DiplomacySession::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h",
                31, 51, 0) DiplomacySession();
}
}
