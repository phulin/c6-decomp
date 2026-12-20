#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231eb50
void TurnPhase::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2272e60
TurnPhase::TurnPhase() = default;

// Linux XP2 RVA 0x2281020
// Linux XP2 RVA 0x2281060
TurnPhase::~TurnPhase() = default;

// Linux XP2 RVA 0x23237a0
int32 TurnPhase::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2272f00
void TurnPhase::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x230db30
void TurnPhase::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a55b80
uint32 TurnPhase::GetActiveSegmentTypeHash() const {
    return m_ActiveSegmentTypeHash;
}

// Linux XP2 RVA 0x221a6e0
void TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    if (activeSegmentType) m_ActiveSegmentType = activeSegmentType;
    else m_ActiveSegmentType.Empty();
    m_ActiveSegmentTypeHash = activeSegmentType ? GameCore::Utilities::MakeHash(activeSegmentType) : 0;
}

// Linux XP2 RVA 0x2272f10
void TurnPhase::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}

// Linux XP2 RVA 0x221a720
void TurnPhase::SetInactiveSegmentType(const char * inactiveSegmentType) {
    if (inactiveSegmentType) m_InactiveSegmentType = ::String::Basic(inactiveSegmentType);
    else m_InactiveSegmentType.Clear();
    m_InactiveSegmentTypeHash = inactiveSegmentType ? GameCore::Utilities::MakeHash(inactiveSegmentType) : 0;
}

// Linux XP2 RVA 0x2a562c0
int32 TurnPhase::GetPhaseOrder() const {
    return m_PhaseOrder;
}

// Linux XP2 RVA 0x2272f20
void TurnPhase::SetPhaseOrder(int32 phaseOrder) {
    m_PhaseOrder = phaseOrder;
}

// Linux XP2 RVA 0x2a55be0
uint32 TurnPhase::GetTurnModeHash() const {
    return m_TurnModeHash;
}

// Linux XP2 RVA 0x221a7a0
void TurnPhase::SetTurnMode(const char * turnMode) {
    if (turnMode) m_TurnMode = turnMode;
    else m_TurnMode.Empty();
    m_TurnModeHash = turnMode ? GameCore::Utilities::MakeHash(turnMode) : 0;
}

// Linux XP2 RVA 0x2a55cf0
uint32 TurnPhase::GetTurnPhaseTypeHash() const {
    return m_TurnPhaseTypeHash;
}

// Linux XP2 RVA 0x221a7e0
void TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    if (turnPhaseType) m_TurnPhaseType = turnPhaseType;
    else m_TurnPhaseType.Empty();
    m_TurnPhaseTypeHash = turnPhaseType ? GameCore::Utilities::MakeHash(turnPhaseType) : 0;
}

// Linux XP2 RVA 0x2a55ba0
const TurnSegment * TurnPhase::GetActiveSegment() const {
    return m_ActiveSegment;
}

// Linux XP2 RVA 0x2323820
void TurnPhase::SetActiveSegment(const TurnSegment * activeSegment) {
    m_ActiveSegment = activeSegment;
}

// Linux XP2 RVA 0x2323850
void TurnPhase::SetInactiveSegment(const TurnSegment * inactiveSegment) {
    m_InactiveSegment = inactiveSegment;
}

} // namespace GameCore::Definition
