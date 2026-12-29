#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Quests { class Manager; }
namespace GameCore::QuestsManager::Reflection { struct Constants1; }
namespace GameCore::QuestsManager::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IQuestsManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ~QuestsManager();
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

inline unsigned int QuestsManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int QuestsManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline QuestsManager::~QuestsManager() = default;
}
