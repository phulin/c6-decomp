#include "GameCore/Exports/GameGreatPeople.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88300
void GameGreatPeople::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88310
void* GameGreatPeople::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c88320
GameGreatPeople::GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople)
    : m_pkGameGreatPeople(pkGameGreatPeople), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88350
GameGreatPeople::~GameGreatPeople() = default;

// Linux XP2 RVA 0x2c88360
void * GameGreatPeople::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameGreatPeople1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameGreatPeople1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c883c0
void GameGreatPeople::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c883d0
int GameGreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c883d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c883d4: jmp    1fb9108 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    xp2::unimplemented(0x2c883d0);
}

// XP2 pending 0x2c883e0
bool GameGreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c883e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c883e4: jmp    1fb8a70 <GameCore::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    xp2::unimplemented(0x2c883e0);
}

// XP2 pending 0x2c883f0
int GameGreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c883f0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c883f4: jmp    1fb91d8 <GameCore::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    xp2::unimplemented(0x2c883f0);
}

// XP2 pending 0x2c88400
bool GameGreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    /* XP2 assembly
    0x2c88400: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88404: jmp    1fb9240 <GameCore::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    */
    xp2::unimplemented(0x2c88400);
}

// XP2 pending 0x2c88410
int GameGreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    /* XP2 assembly
    0x2c88410: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88414: jmp    1fb8ac0 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    */
    xp2::unimplemented(0x2c88410);
}

// XP2 pending 0x2c88420
bool GameGreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    /* XP2 assembly
    0x2c88420: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88424: jmp    1fb96a8 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    */
    xp2::unimplemented(0x2c88420);
}

// XP2 pending 0x2c88430
unsigned int GameGreatPeople::GetTimelineSize() {
    /* XP2 assembly
    0x2c88430: xor    eax,eax
    0x2c88432: ret
    */
    xp2::unimplemented(0x2c88430);
}

// XP2 pending 0x2c88440
void GameGreatPeople::GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2c88440: ret
    */
    xp2::unimplemented(0x2c88440);
}

// Linux XP2 RVA 0x2c88490
unsigned int GameGreatPeople::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c884a0
unsigned int GameGreatPeople::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
