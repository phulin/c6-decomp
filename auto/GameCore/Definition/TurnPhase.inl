#pragma once
#include "GameCore/Definition/TurnPhase.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/TurnSegment.hpp"
namespace GameCore::Definition {
inline void TurnPhase::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline TurnPhase::~TurnPhase() = default;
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
inline uint32 TurnPhase::GetTurnPhaseTypeHash() const {
    return m_TurnPhaseTypeHash;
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
