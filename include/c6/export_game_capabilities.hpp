#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameCapabilities
namespace GameCore::Exports {
class GameCapabilities : public GameCore::Interfaces::IGameCapabilities1 {
public:
    // XP2 declaration 0x293b1e0
    GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities);
    // XP2 declaration 0x293b210
    ~GameCapabilities();
    // XP2 declaration 0x293b220
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x293b290
    virtual bool HasCapability(const char * pszCapability) const;  // virtual slot 2
    // XP2 declaration 0x293b2b0
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types eType) const;  // virtual slot 3
protected:
    const GameCore::Game::Capabilities::Manager * m_pkGameCapabilities;  // offset 0x8
    // XP2 declaration 0x293b280
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x293b330
    unsigned int IncrementReference();
    // XP2 declaration 0x293b340
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x293b1c0
    static void operator delete(void * p);
    // XP2 declaration 0x293b1d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
