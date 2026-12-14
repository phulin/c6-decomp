#include "GameCore/Exports/QuestsManager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c929f0
void QuestsManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c92a00
void* QuestsManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c92a10
QuestsManager::QuestsManager(GameCore::Quests::Manager * pkQuestsManager)
    : m_pkQuestsManager(pkQuestsManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92a40
QuestsManager::~QuestsManager() = default;

// Linux XP2 RVA 0x2c92a50
void * QuestsManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IQuestsManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IQuestsManager1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c92ab0
void QuestsManager::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c92ac0
bool QuestsManager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) {
    /* XP2 assembly
    0x2c92ac0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c92ac4: jmp    1fb8d08 <GameCore::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    */
    xp2::unimplemented(0x2c92ac0);
}

// XP2 pending 0x2c92ad0
void QuestsManager::FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Constants1"> * pkData) {
    /* XP2 assembly
    0x2c92ad0: ret
    */
    xp2::unimplemented(0x2c92ad0);
}

// XP2 pending 0x2c92ae0
void QuestsManager::FillCache(xp2::Type<"GameCore::QuestsManager::Reflection::Variants1"> * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c92ae0: ret
    */
    xp2::unimplemented(0x2c92ae0);
}

// Linux XP2 RVA 0x2c92b30
unsigned int QuestsManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c92b40
unsigned int QuestsManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
