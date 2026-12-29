#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Messages {

class DiplomacySession : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 145149791, };
protected:
    GameCore::Diplomacy::SessionID m_id;
    GameCore::Diplomacy::Session::CommandTypes::Type m_eCommand;
    GameCore::PlayerTypes m_eFromPlayer;
    ::Data::TypedVariantVectorMap m_kValues;
    ::Data::TypedVariantVectorMap m_kStatement;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d22cf0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d22850
    DiplomacySession();
    // XP2 declaration 0x2d228d0
    DiplomacySession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2d22960
    DiplomacySession(GameCore::Diplomacy::SessionID id, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2d229f0
    DiplomacySession(GameCore::Diplomacy::Session::CommandTypes::Type eCommand, const GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2d22950
    void Init(GameCore::Diplomacy::SessionID id, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2d22a80
    void Init(GameCore::Diplomacy::Session::CommandTypes::Type eCommand, const GameCore::Diplomacy::Statement::Instance * pkStatement);
    GameCore::Diplomacy::Session::CommandTypes::Type GetCommand() const;
    void SetCommand(GameCore::Diplomacy::Session::CommandTypes::Type);
    GameCore::PlayerTypes GetFromPlayer() const;
    void SetFromPlayer(GameCore::PlayerTypes);
    ::Data::TypedVariantVectorMap & EditValues();
    const ::Data::TypedVariantVectorMap & GetValues() const;
    // XP2 declaration 0x2d22d60
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d22ac0
    virtual void Execute() const;
    // XP2 declaration 0x2d22c80
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d22b90
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d22be0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d22c30
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetPromise.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
                C6_SRC_CORE_COMMON_MESSAGES("Messages_DiplomacySession.h"),
                31, 51, 0) DiplomacySession();
}
}
