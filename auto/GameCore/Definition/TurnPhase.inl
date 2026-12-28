#pragma once
#include "GameCore/Definition/TurnPhase.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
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
inline void TurnPhase::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 TurnPhase::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 TurnPhase::GetActiveSegmentTypeHash() const {
    return m_ActiveSegmentTypeHash;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    if (activeSegmentType) {
        m_ActiveSegmentType = activeSegmentType;
        m_ActiveSegmentTypeHash = GameCore::Utilities::MakeHash(activeSegmentType);
    } else {
        m_ActiveSegmentType.Empty();
        m_ActiveSegmentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}
}
namespace GameCore::Definition {
inline int32 TurnPhase::GetPhaseOrder() const {
    return m_PhaseOrder;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetPhaseOrder(int32 phaseOrder) {
    m_PhaseOrder = phaseOrder;
}
}
namespace GameCore::Definition {
inline uint32 TurnPhase::GetTurnModeHash() const {
    return m_TurnModeHash;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetTurnMode(const char * turnMode) {
    if (turnMode) {
        m_TurnMode = turnMode;
        m_TurnModeHash = GameCore::Utilities::MakeHash(turnMode);
    } else {
        m_TurnMode.Empty();
        m_TurnModeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline uint32 TurnPhase::GetTurnPhaseTypeHash() const {
    return m_TurnPhaseTypeHash;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    if (turnPhaseType) {
        m_TurnPhaseType = turnPhaseType;
        m_TurnPhaseTypeHash = GameCore::Utilities::MakeHash(turnPhaseType);
    } else {
        m_TurnPhaseType.Empty();
        m_TurnPhaseTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline const TurnSegment * TurnPhase::GetActiveSegment() const {
    return m_ActiveSegment;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetActiveSegment(const TurnSegment * activeSegment) {
    m_ActiveSegment = activeSegment;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetInactiveSegment(const TurnSegment * inactiveSegment) {
    m_InactiveSegment = inactiveSegment;
}
}
