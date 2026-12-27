#pragma once
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Improvement_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
namespace GameCore::Definition {
inline void Improvement_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Improvement_XP2::~Improvement_XP2() = default;
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Improvement_XP2::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
}
namespace GameCore::Definition {
inline bool Improvement_XP2::IsAllowImpassableMovement() const {
    return m_AllowImpassableMovement;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsAllowImpassableMovement(bool allowImpassableMovement) {
    m_AllowImpassableMovement = allowImpassableMovement;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot) {
    m_BuildOnAdjacentPlot = buildOnAdjacentPlot;
}
}
namespace GameCore::Definition {
inline bool Improvement_XP2::IsDisasterResistant() const {
    return m_DisasterResistant;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsDisasterResistant(bool disasterResistant) {
    m_DisasterResistant = disasterResistant;
}
}
namespace GameCore::Definition {
inline uint32 Improvement_XP2::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
}
namespace GameCore::Definition {
inline bool Improvement_XP2::IsPreventsDrought() const {
    return m_PreventsDrought;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsPreventsDrought(bool preventsDrought) {
    m_PreventsDrought = preventsDrought;
}
}
