#pragma once
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::DiplomaticAction_XP1::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) {
    this->m_RequiresAllianceSoonToEnd = requiresAllianceSoonToEnd;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool requiresBrokenPromise) {
    this->m_RequiresBrokenPromise = requiresBrokenPromise;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) {
    this->m_RequiresDifferentLateGovernment = requiresDifferentLateGovernment;
}
inline int32 GameCore::Definition::DiplomaticAction_XP1::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::DiplomaticAction_XP1::IsRequiresAllianceSoonToEnd() const {
    return m_RequiresAllianceSoonToEnd;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Alliance * DiplomaticAction_XP1::GetAllianceReference() const { return m_AllianceReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP1::SetDiplomaticActionType(const char * diplomaticActionType) {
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
inline void DiplomaticAction_XP1::SetAllianceReference(const GameCore::Definition::Alliance * allianceReference) { m_AllianceReference = allianceReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference) { m_RequiresGoldenAgeCommemorationTypeReference = requiresGoldenAgeCommemorationTypeReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::CommemorationType * DiplomaticAction_XP1::GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP1::GetAllianceType() const { return m_AllianceType.IsValid() ? m_AllianceType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline DiplomaticAction_XP1::~DiplomaticAction_XP1() = default;
}
