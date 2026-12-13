#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameHistoryManager
namespace GameCore::Exports {
class GameHistoryManager : public GameCore::Interfaces::IGameHistoryManager1 {
public:
    // XP2 declaration 0x2c884e0
    GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager);
    // XP2 declaration 0x2c88510
    ~GameHistoryManager();
    // XP2 declaration 0x2c88520
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c88590
    virtual int GetMajorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 2
    // XP2 declaration 0x2c88650
    virtual int GetMinorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 3
protected:
    const GameCore::Game::History::Manager & m_GameHistoryManager;  // offset 0x8
    // XP2 declaration 0x2c88610
    bool IsMajor(const GameCore::Game::History::Moment & moment) const;
    // XP2 declaration 0x2c88580
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c886f0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88700
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c884c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c884d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
