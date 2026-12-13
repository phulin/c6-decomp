#pragma once

#if 0 // XP2 scaffold
// GameCore::Messages::GenericUnitMessage
namespace GameCore::Messages {
class GenericUnitMessage : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x2d238f0
    virtual ~GenericUnitMessage();  // virtual slot 0
    // XP2 declaration 0x2dcb3a0
    GenericUnitMessage(uint msgHash, const char * msgName);
    // XP2 declaration 0x2d237e0
    void Init(const GameCore::Player::ComponentID & kUnit, int iX, int iY);
    // XP2 declaration 0x2d23900
    virtual bool GetUnreadiesTurn() const;  // virtual slot 3
protected:
    // XP2 declaration 0x2d23810
    virtual void PutInBufferBody(Serialization::OStream & kStream) const;  // virtual slot 5
    // XP2 declaration 0x2d23850
    virtual void SetFromBufferBody(Serialization::IStream & kStream);  // virtual slot 6
    // XP2 declaration 0x2d23890
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
    GameCore::Player::ComponentID m_kUnit;  // offset 0x18
    int m_iX;  // offset 0x20
    int m_iY;  // offset 0x24
};
}
#endif // XP2 scaffold
