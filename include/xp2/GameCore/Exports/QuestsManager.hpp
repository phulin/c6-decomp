#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IQuestsManager1.hpp"

namespace xp2::GameCore::Exports {

class QuestsManager : public GameCore::Interfaces::IQuestsManager1 {
public:
    // XP2 declaration 0x2c929f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c92a00
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c92a10
    QuestsManager(GameCore::Quests::Manager * pkQuestsManager);
    // XP2 declaration 0x2c92a40
    ~QuestsManager();
    // XP2 declaration 0x2c92a50
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c92ab0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c92ac0
    virtual bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest);
    // XP2 declaration 0x2c92ad0
    // DWARF: virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData);
    virtual void FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x2c92ae0
    // DWARF: virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
    virtual void FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Variants1"> * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c92b30
    unsigned int IncrementReference();
    // XP2 declaration 0x2c92b40
    unsigned int DecrementReference();
private:
    GameCore::Quests::Manager * m_pkQuestsManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
