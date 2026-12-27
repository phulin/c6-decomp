#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Messages/BaseMessage.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "uint.hpp"

namespace GameCore::Messages {

class GenericUnitMessage : public GameCore::Messages::BaseMessage {
protected:
    GameCore::Player::ComponentID m_kUnit;
    int m_iX;
    int m_iY;
public:
    // XP2 declaration 0x2dcb3a0
    GenericUnitMessage(uint msgHash, const char * msgName);
    // XP2 declaration 0x2d237e0
    void Init(const GameCore::Player::ComponentID & kUnit, int iX, int iY);
    // XP2 declaration 0x2d23900
    virtual bool GetUnreadiesTurn() const;
protected:
    // XP2 declaration 0x2d23810
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d23850
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d23890
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
