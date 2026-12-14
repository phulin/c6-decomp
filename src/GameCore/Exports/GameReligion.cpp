#include "GameCore/Exports/GameReligion.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88ab0
void GameReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88ac0
void* GameReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c88ad0
GameReligion::GameReligion(GameCore::Game::Religion * pkGameReligion)
    : m_pkGameReligion(pkGameReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88b00
GameReligion::~GameReligion() = default;

// Linux XP2 RVA 0x2c88b10
void * GameReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameReligion1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c88b70
void GameReligion::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c88b80
unsigned int GameReligion::GetReligionsSize() {
    /* XP2 assembly
    0x2c88b80: xor    eax,eax
    0x2c88b82: ret
    */
    xp2::unimplemented(0x2c88b80);
}

// XP2 pending 0x2c88b90
void GameReligion::GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2c88b90: ret
    */
    xp2::unimplemented(0x2c88b90);
}

// XP2 pending 0x2c88ba0
bool GameReligion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c88ba0: xor    eax,eax
    0x2c88ba2: ret
    */
    xp2::unimplemented(0x2c88ba0);
}

// XP2 pending 0x2c88bb0
bool GameReligion::HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c88bb0: xor    eax,eax
    0x2c88bb2: ret
    */
    xp2::unimplemented(0x2c88bb0);
}

// XP2 pending 0x2c88bc0
bool GameReligion::IsInSomePantheon(GameCore::BeliefTypes eBelief) const {
    /* XP2 assembly
    0x2c88bc0: xor    eax,eax
    0x2c88bc2: ret
    */
    xp2::unimplemented(0x2c88bc0);
}

// XP2 pending 0x2c88bd0
bool GameReligion::IsInSomeReligion(GameCore::BeliefTypes eBelief) const {
    /* XP2 assembly
    0x2c88bd0: xor    eax,eax
    0x2c88bd2: ret
    */
    xp2::unimplemented(0x2c88bd0);
}

// XP2 pending 0x2c88be0
bool GameReligion::IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c88be0: xor    eax,eax
    0x2c88be2: ret
    */
    xp2::unimplemented(0x2c88be0);
}

// XP2 pending 0x2c88bf0
bool GameReligion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c88bf0: xor    eax,eax
    0x2c88bf2: ret
    */
    xp2::unimplemented(0x2c88bf0);
}

// Linux XP2 RVA 0x2c88c40
unsigned int GameReligion::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c88c50
unsigned int GameReligion::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
