#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Messages/BaseMessage.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Messages {

class PlayerSwap : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 88706729, };
protected:
    GameCore::PlayerTypes m_firstPlayer;
    GameCore::PlayerTypes m_secondPlayer;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d27a30
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d27770
    PlayerSwap();
    // XP2 declaration 0x2d277b0
    PlayerSwap(GameCore::PlayerTypes eFirstPlayer, GameCore::PlayerTypes eSecondPlayer);
    // XP2 declaration 0x2d27a70
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d277f0
    virtual void Execute() const;
    // XP2 declaration 0x2d27a00
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d27980
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d279b0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d279e0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
