#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameStats
namespace GameCore::Exports {
class GameStats : public GameCore::Interfaces::IGameStats1 {
public:
    // XP2 declaration 0x2c88c90
    GameStats(const GameCore::Game::Stats & stats);
    // No separate body
    ~GameStats();
    // XP2 declaration 0x2c88cc0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c88d30
    virtual int GetTotalAlliancesFormed() const;  // virtual slot 2
    // XP2 declaration 0x2c88d40
    virtual int GetTotalEmergencyAlliances() const;  // virtual slot 3
    // XP2 declaration 0x2c88d50
    virtual int GetTotalFreeCities() const;  // virtual slot 4
    // XP2 declaration 0x2c88d60
    virtual int GetSmallestEmergencyAllianceSize() const;  // virtual slot 5
    // XP2 declaration 0x2c88d70
    virtual int GetLargestEmergencyAllianceSize() const;  // virtual slot 6
    // XP2 declaration 0x2c88d80
    virtual float GetAverageEmergencyAllianceSize() const;  // virtual slot 7
protected:
    // XP2 declaration 0x2c88d20
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c88db0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88dc0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88c70
    static void operator delete(void * p);
    // XP2 declaration 0x2c88c80
    static void * operator new(size_t bytes);
    const GameCore::Game::Stats & m_Stats;  // offset 0x10
};
}
#endif // XP2 scaffold
