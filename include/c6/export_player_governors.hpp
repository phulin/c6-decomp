#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerGovernors
namespace GameCore::Exports {
class PlayerGovernors : public GameCore::Interfaces::IPlayerGovernors1 {
public:
    // XP2 declaration 0x2c8f6b0
    PlayerGovernors(const GameCore::Player::Governors & governors);
    // No separate body
    ~PlayerGovernors();
    // XP2 declaration 0x2c8f6e0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8f750
    virtual int GetMinGovernorPromotionsEarned() const;  // virtual slot 2
    // XP2 declaration 0x2c8f820
    virtual int GetMaxGovernorPromotionsEarned() const;  // virtual slot 3
    // XP2 declaration 0x2c8f8f0
    virtual float GetAverageGovernorPromotionsEarned() const;  // virtual slot 4
protected:
    // XP2 declaration 0x2c8f740
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c8f9e0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f9f0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8f690
    static void operator delete(void * p);
    // XP2 declaration 0x2c8f6a0
    static void * operator new(size_t bytes);
    const GameCore::Player::Governors & m_Governors;  // offset 0x10
};
}
#endif // XP2 scaffold
