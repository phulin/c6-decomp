#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x208edf0
uint32 GameCore::Definition::DiplomaticAction_XP1::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}

// Linux XP2 RVA 0x222c340
void GameCore::Definition::DiplomaticAction_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222c350
void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) {
    this->m_RequiresAllianceSoonToEnd = requiresAllianceSoonToEnd;
}

// Linux XP2 RVA 0x222c360
void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool requiresBrokenPromise) {
    this->m_RequiresBrokenPromise = requiresBrokenPromise;
}

// Linux XP2 RVA 0x222c370
void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) {
    this->m_RequiresDifferentLateGovernment = requiresDifferentLateGovernment;
}

// Linux XP2 RVA 0x228c090
int32 GameCore::Definition::DiplomaticAction_XP1::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22be3a0
void GameCore::Definition::DiplomaticAction_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2ab6ff0
bool GameCore::Definition::DiplomaticAction_XP1::IsRequiresAllianceSoonToEnd() const {
    return m_RequiresAllianceSoonToEnd;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x208ed20
const GameCore::Definition::Alliance * DiplomaticAction_XP1::GetAllianceReference() const { return m_AllianceReference; }

// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
}

// Linux XP2 RVA 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType) {
    if (requiresGoldenAgeCommemorationType) m_RequiresGoldenAgeCommemorationType = requiresGoldenAgeCommemorationType;
    else m_RequiresGoldenAgeCommemorationType.Clear();
}

// Linux XP2 RVA 0x228c0b0
void DiplomaticAction_XP1::SetAllianceReference(const GameCore::Definition::Alliance * allianceReference) { m_AllianceReference = allianceReference; }

// Linux XP2 RVA 0x228c0e0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference) { m_RequiresGoldenAgeCommemorationTypeReference = requiresGoldenAgeCommemorationTypeReference; }

// Linux XP2 RVA 0x231b800
void DiplomaticAction_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b830
const char * DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x2ab6da0
const GameCore::Definition::CommemorationType * DiplomaticAction_XP1::GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }

// Linux XP2 RVA 0x2ab7000
const char * DiplomaticAction_XP1::GetAllianceType() const { return m_AllianceType.IsValid() ? m_AllianceType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x222c2c0
DiplomaticAction_XP1::DiplomaticAction_XP1() = default;

// Linux XP2 RVA 0x227a720
// Linux XP2 RVA 0x227a760
DiplomaticAction_XP1::~DiplomaticAction_XP1() = default;

} // namespace GameCore::Definition
