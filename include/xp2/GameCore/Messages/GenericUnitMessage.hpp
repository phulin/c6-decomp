#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class GenericUnitMessage : public GameCore::Messages::BaseMessage {
protected:
    GenericUnitMessage() = default;
public:
    // XP2 declaration 0x2d237e0
    void Init(const GameCore::Player::ComponentID & kUnit, int iX, int iY);
protected:
    // XP2 declaration 0x2d23810
    virtual void PutInBufferBody(Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d23850
    virtual void SetFromBufferBody(Serialization::IStream & kStream);
    // XP2 declaration 0x2d23890
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d238f0
    virtual ~GenericUnitMessage();
    // XP2 declaration 0x2d23900
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2dcb3a0
    GenericUnitMessage(unsigned int msgHash, const char * msgName);
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_kUnit;  // 0x18
    int m_iX;  // 0x20
    int m_iY;  // 0x24
};

} // namespace xp2::GameCore::Messages
