#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameTechs
namespace GameCore::Exports {
class GameTechs : public GameCore::Interfaces::IGameTechs1 {
public:
    // XP2 declaration 0x2c89330
    GameTechs(const GameCore::Game::Techs & kGameTechs);
    // XP2 declaration 0x2c89370
    GameTechs(const GameCore::Cache::Game::Techs & kCacheGameTechs);
    // No separate body
    ~GameTechs();
    // XP2 declaration 0x2c893b0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c89420
    virtual bool HasTech(GameCore::TechTypes eTech) const;  // virtual slot 2
    // XP2 declaration 0x2c89450
    virtual uint GetNumTechs() const;  // virtual slot 3
    // XP2 declaration 0x2c89480
    virtual int GetTechCost(GameCore::TechTypes eTech) const;  // virtual slot 4
    // XP2 declaration 0x2c894b0
    virtual int GetActiveTechs(GameCore::Interfaces::TechList * pkOuput) const;  // virtual slot 5
    // XP2 declaration 0x2c89550
    virtual int GetTechPrerequisites(GameCore::TechTypes eTech, GameCore::Interfaces::TechList * pkOuput) const;  // virtual slot 6
protected:
    // XP2 declaration 0x2c89410
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c89610
    unsigned int IncrementReference();
    // XP2 declaration 0x2c89620
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c89310
    static void operator delete(void * p);
    // XP2 declaration 0x2c89320
    static void * operator new(size_t bytes);
    const GameCore::Game::Techs * m_pkGameTechs;  // offset 0x10
    const GameCore::Cache::Game::Techs * m_pkCacheGameTechs;  // offset 0x18
};
}
#endif // XP2 scaffold
