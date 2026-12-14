#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IQuestsManager1.hpp"

namespace GameCore::Exports {

class QuestsManager : public GameCore::Interfaces::IQuestsManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    QuestsManager(GameCore::Quests::Manager * pkQuestsManager);
    ~QuestsManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c92ac0
    bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) override;
    // XP2 declaration 0x2c92ad0
    // DWARF: virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData);
    void FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Constants1"> * pkData) override;
    // XP2 declaration 0x2c92ae0
    // DWARF: virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Variants1"> * pkData, bool bOnlyChanged) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Quests::Manager * m_pkQuestsManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
