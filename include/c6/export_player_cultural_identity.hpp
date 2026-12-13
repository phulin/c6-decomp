#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCulturalIdentity
namespace GameCore::Exports {
class PlayerCulturalIdentity : public GameCore::Interfaces::IPlayerCulturalIdentity1 {
public:
    // XP2 declaration 0x2c8d800
    PlayerCulturalIdentity(const GameCore::Player::Instance & player);
    // No separate body
    ~PlayerCulturalIdentity();
    // XP2 declaration 0x2c8d830
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8d8a0
    virtual int GetMinIdentityPerTurn() const;  // virtual slot 2
    // XP2 declaration 0x2c8d9a0
    virtual int GetMaxIdentityPerTurn() const;  // virtual slot 3
    // XP2 declaration 0x2c8daa0
    virtual float GetAverageIdentityPerTurn() const;  // virtual slot 4
    // XP2 declaration 0x2c8dbb0
    virtual int GetMinLoyalty() const;  // virtual slot 5
    // XP2 declaration 0x2c8dcb0
    virtual int GetMaxLoyalty() const;  // virtual slot 6
    // XP2 declaration 0x2c8ddb0
    virtual float GetAverageLoyalty() const;  // virtual slot 7
    // XP2 declaration 0x2c8dea0
    virtual int GetMinLoyaltyPerTurn() const;  // virtual slot 8
    // XP2 declaration 0x2c8dfa0
    virtual int GetMaxLoyaltyPerTurn() const;  // virtual slot 9
    // XP2 declaration 0x2c8e0a0
    virtual float GetAverageLoyaltyPerTurn() const;  // virtual slot 10
protected:
    // XP2 declaration 0x2c8d890
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c8e1b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8e1c0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8d7e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8d7f0
    static void * operator new(size_t bytes);
    const GameCore::Player::Instance & m_Player;  // offset 0x10
};
}
#endif // XP2 scaffold
