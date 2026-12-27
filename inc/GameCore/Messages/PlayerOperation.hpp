#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Messages/BaseMessage.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Messages {

class PlayerOperation : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -1000480465, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Player::Operations::Request m_kRequest;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d26f30
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d26c90
    PlayerOperation();
    // XP2 declaration 0x2d26ce0
    PlayerOperation(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2d26d60
    void Init(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2d26fa0
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d26d70
    virtual void Execute() const;
    // XP2 declaration 0x2d26ee0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d26d80
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d26db0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d26de0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
