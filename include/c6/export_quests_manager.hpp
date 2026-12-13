#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::QuestsManager
namespace GameCore::Exports {
class QuestsManager : public GameCore::Interfaces::IQuestsManager1 {
public:
    // XP2 declaration 0x2c92a10
    QuestsManager(GameCore::Quests::Manager * pkQuestsManager);
    // XP2 declaration 0x2c92a40
    ~QuestsManager();
    // XP2 declaration 0x2c92a50
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c92ac0
    virtual bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest);  // virtual slot 2
    // XP2 declaration 0x2c92ad0
    virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData);  // virtual slot 3
    // XP2 declaration 0x2c92ae0
    virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 4
protected:
    GameCore::Quests::Manager * m_pkQuestsManager;  // offset 0x8
    // XP2 declaration 0x2c92ab0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c92b30
    unsigned int IncrementReference();
    // XP2 declaration 0x2c92b40
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c929f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c92a00
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
