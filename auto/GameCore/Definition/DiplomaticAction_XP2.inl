#pragma once
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DiplomaticAction_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetFavorCost(int32 favorCost) {
    this->m_FavorCost = favorCost;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetGrievanceCost(int32 grievanceCost) {
    this->m_GrievanceCost = grievanceCost;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesForRefusal(int32 grievancesForRefusal) {
    this->m_GrievancesForRefusal = grievancesForRefusal;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesPerIncursion(int32 grievancesPerIncursion) {
    this->m_GrievancesPerIncursion = grievancesPerIncursion;
}
inline void GameCore::Definition::DiplomaticAction_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DiplomaticAction_XP2::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}
inline uint32 GameCore::Definition::DiplomaticAction_XP2::GetPromiseTypeHash() const {
    return m_PromiseTypeHash;
}
inline int32 GameCore::Definition::DiplomaticAction_XP2::GetFavorCost() const {
    return m_FavorCost;
}
inline uint32 GameCore::Definition::DiplomaticAction_XP2::GetRequiredPromiseHash() const {
    return m_RequiredPromiseHash;
}
inline int32 GameCore::Definition::DiplomaticAction_XP2::GetGrievancesForRefusal() const {
    return m_GrievancesForRefusal;
}
inline int32 GameCore::Definition::DiplomaticAction_XP2::GetGrievancesPerIncursion() const {
    return m_GrievancesPerIncursion;
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP2::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP2::GetRequiredPromise() const { return m_RequiredPromise.IsValid() ? m_RequiredPromise.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline DiplomaticAction_XP2::~DiplomaticAction_XP2() = default;
}
