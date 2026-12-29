#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameGreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameGreatPeople_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameGreatPeople.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameGreatPeople.inl"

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
