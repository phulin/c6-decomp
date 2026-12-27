#pragma once

#include "Libraries.hpp"

namespace GameCore::Quests { class Manager; }
namespace GameCore::QuestsManager::Reflection { struct Constants1; }
namespace GameCore::QuestsManager::Reflection { struct Variants1; }

#include "GameCore/Interfaces/IQuestsManager1.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/QuestTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class QuestsManager : public GameCore::Interfaces::IQuestsManager1 {
protected:
    GameCore::Quests::Manager * m_pkQuestsManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c92a10
    QuestsManager(GameCore::Quests::Manager * pkQuestsManager);
    // XP2 declaration 0x2c92a40
    ~QuestsManager() = default;
    // XP2 declaration 0x2c92a50
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c92ac0
    virtual bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest);
    // XP2 declaration 0x2c92ad0
    virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c92ae0
    virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c92ab0
    virtual void Destroy();
    // XP2 declaration 0x2c92b30
    unsigned int IncrementReference();
    // XP2 declaration 0x2c92b40
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c929f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c92a00
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
