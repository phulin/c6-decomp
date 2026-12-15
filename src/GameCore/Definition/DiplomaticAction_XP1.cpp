#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
}

// Linux XP2 RVA 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? GameCore::Utilities::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char* requiresGoldenAgeCommemorationType) {
    if (requiresGoldenAgeCommemorationType) m_RequiresGoldenAgeCommemorationType = requiresGoldenAgeCommemorationType;
    else m_RequiresGoldenAgeCommemorationType.reset();
}

// Linux XP2 RVA 0x222c2c0
DiplomaticAction_XP1::DiplomaticAction_XP1() = default;

// Linux XP2 RVA 0x227a720
// Linux XP2 RVA 0x227a760
DiplomaticAction_XP1::~DiplomaticAction_XP1() = default;

// Linux XP2 RVA 0x231b800
void DiplomaticAction_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b830
const char* DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228c090
    [[nodiscard]] std::int32_t DiplomaticAction_XP1::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222c340
    void DiplomaticAction_XP1::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22be3a0
    void DiplomaticAction_XP1::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222c350
    void DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) { m_RequiresAllianceSoonToEnd = requiresAllianceSoonToEnd; }

    // Linux XP2 RVA 0x222c360
    void DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool requiresBrokenPromise) { m_RequiresBrokenPromise = requiresBrokenPromise; }

    // Linux XP2 RVA 0x222c370
    void DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) { m_RequiresDifferentLateGovernment = requiresDifferentLateGovernment; }

    // Linux XP2 RVA 0x228c0b0
    void DiplomaticAction_XP1::SetAllianceReference(const Alliance* allianceReference) { m_AllianceReference = allianceReference; }

    // Linux XP2 RVA 0x228c0e0
    void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(const CommemorationType* requiresGoldenAgeCommemorationTypeReference) { m_RequiresGoldenAgeCommemorationTypeReference = requiresGoldenAgeCommemorationTypeReference; }

    // Linux XP2 RVA 0x208ed20
    [[nodiscard]] const Alliance* DiplomaticAction_XP1::GetAllianceReference() const { return m_AllianceReference; }

    // Linux XP2 RVA 0x2ab7000
    [[nodiscard]] const char* DiplomaticAction_XP1::GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    // Linux XP2 RVA 0x2ab6da0
    [[nodiscard]] const CommemorationType* DiplomaticAction_XP1::GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }

    // Linux XP2 RVA 0x2ab6ff0
    [[nodiscard]] bool DiplomaticAction_XP1::IsRequiresAllianceSoonToEnd() const { return m_RequiresAllianceSoonToEnd; }

    // Linux XP2 RVA 0x208edf0
    [[nodiscard]] std::uint32_t DiplomaticAction_XP1::GetTypeHash() const { return m_DiplomaticActionTypeHash; }

}
