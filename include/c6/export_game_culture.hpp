#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameCulture
namespace GameCore::Exports {
class GameCulture : public GameCore::Interfaces::IGameCulture1 {
public:
    // XP2 declaration 0x2c87eb0
    GameCulture(const GameCore::Game::Culture & kGameCulture);
    // XP2 declaration 0x2c87ef0
    GameCulture(const GameCore::Cache::Game::Culture & kCacheGameCulture);
    // No separate body
    ~GameCulture();
    // XP2 declaration 0x2c87f30
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c87fa0
    virtual bool HasCivic(GameCore::CivicTypes eCivic) const;  // virtual slot 2
    // XP2 declaration 0x2c87fd0
    virtual uint GetNumCivics() const;  // virtual slot 3
    // XP2 declaration 0x2c88000
    virtual int GetCivicCost(GameCore::CivicTypes eCivic) const;  // virtual slot 4
    // XP2 declaration 0x2c88030
    virtual int GetActiveCivics(GameCore::Interfaces::CivicList * pkOuput) const;  // virtual slot 5
    // XP2 declaration 0x2c880d0
    virtual int GetCivicPrerequisites(GameCore::CivicTypes eCivic, GameCore::Interfaces::CivicList * pkOuput) const;  // virtual slot 6
protected:
    // XP2 declaration 0x2c87f90
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c88190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c881a0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c87e90
    static void operator delete(void * p);
    // XP2 declaration 0x2c87ea0
    static void * operator new(size_t bytes);
    const GameCore::Game::Culture * m_pkGameCulture;  // offset 0x10
    const GameCore::Cache::Game::Culture * m_pkCacheGameCulture;  // offset 0x18
};
}
#endif // XP2 scaffold
