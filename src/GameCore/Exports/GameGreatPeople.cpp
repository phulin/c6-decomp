#include "GameCore/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameGreatPeople.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameGreatPeople.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88320
GameGreatPeople::GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople)
    : m_pkGameGreatPeople(pkGameGreatPeople), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c883c0
void GameGreatPeople::Destroy() {
    DecrementReference();
}





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88300
void GameGreatPeople::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88310
void * GameGreatPeople::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c88360
void * GameGreatPeople::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameGreatPeople1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameGreatPeople1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88420
bool GameGreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    return m_pkGameGreatPeople->CanPatronizePerson(ePlayer, eIndividual, eYield);
}

// Linux XP2 RVA 0x2c883e0
bool GameGreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    return m_pkGameGreatPeople->CanRecruitPerson(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x2c88400
bool GameGreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    return m_pkGameGreatPeople->CanRejectPerson(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x2c88410
int GameGreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    return m_pkGameGreatPeople->GetPatronizeCost(ePlayer, eIndividual, eYield);
}

// Linux XP2 RVA 0x2c883d0
int GameGreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    return m_pkGameGreatPeople->GetRecruitCost(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x2c883f0
int GameGreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) {
    return m_pkGameGreatPeople->GetRejectCost(ePlayer, eIndividual);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88440
void GameGreatPeople::GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, uint uiBufferSize) {

}

// Linux XP2 RVA 0x2c88430
uint GameGreatPeople::GetTimelineSize() {
    return 0;
}

} // namespace GameCore::Exports
