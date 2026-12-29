#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class PlayerTurnComplete : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -675272826, };
    using Reason = GameCore::Events::TurnRequest::RequestSubTypes;
protected:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Messages::PlayerTurnComplete::Reason m_eReason;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d280f0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d27a80
    PlayerTurnComplete();
    // XP2 declaration 0x2d27ac0
    PlayerTurnComplete(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d27b00
    PlayerTurnComplete(GameCore::PlayerTypes ePlayer, GameCore::Messages::PlayerTurnComplete::Reason eReason);
    // XP2 declaration 0x2d27b40
    void Init(GameCore::PlayerTypes ePlayer, GameCore::Messages::PlayerTurnComplete::Reason eReason);
    // XP2 declaration 0x2d28130
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d27b50
    virtual void Execute() const;
    // XP2 declaration 0x2d28080
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d28000
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d28030
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d28060
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
