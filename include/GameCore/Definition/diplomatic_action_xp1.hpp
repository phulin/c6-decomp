#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticAction_XP1 : public IProperties {
public:
    std::string m_DiplomaticActionType{};
    std::optional<std::string> m_RequiresGoldenAgeCommemorationType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_RequiresBrokenPromise{};
    bool m_RequiresDifferentLateGovernment{};

    // Linux XP2 RVA 0x228c090
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222c340
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22be3a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222c350
    void SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) { m_RequiresAllianceSoonToEnd = requiresAllianceSoonToEnd; }
    // Linux XP2 RVA 0x222c360
    void SetIsRequiresBrokenPromise(bool requiresBrokenPromise) { m_RequiresBrokenPromise = requiresBrokenPromise; }
    // Linux XP2 RVA 0x222c370
    void SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) { m_RequiresDifferentLateGovernment = requiresDifferentLateGovernment; }
    // Linux XP2 RVA 0x228c0b0
    void SetAllianceReference(const Alliance* allianceReference) { m_AllianceReference = allianceReference; }
    // Linux XP2 RVA 0x228c0e0
    void SetRequiresGoldenAgeCommemorationTypeReference(const CommemorationType* requiresGoldenAgeCommemorationTypeReference) { m_RequiresGoldenAgeCommemorationTypeReference = requiresGoldenAgeCommemorationTypeReference; }

    std::optional<std::string> m_AllianceType{};
    bool m_RequiresAllianceSoonToEnd{};
    const Alliance* m_AllianceReference{};
    const CommemorationType* m_RequiresGoldenAgeCommemorationTypeReference{};

    // Linux XP2 RVA 0x208ed20
    [[nodiscard]] const Alliance* GetAllianceReference() const { return m_AllianceReference; }
    // Linux XP2 RVA 0x2ab7000
    [[nodiscard]] const char* GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2ab6da0
    [[nodiscard]] const CommemorationType* GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }
    // Linux XP2 RVA 0x2ab6ff0
    [[nodiscard]] bool IsRequiresAllianceSoonToEnd() const { return m_RequiresAllianceSoonToEnd; }

    std::uint32_t m_DiplomaticActionTypeHash{};

    // Linux XP2 RVA 0x208edf0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }

    void SetAllianceType(const char * allianceType);
    void SetDiplomaticActionType(const char * diplomaticActionType);
    void SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType);
    // XP2 declaration 0x222c2c0
    static void Construct();
    // XP2 declaration 0x227a720
    // XP2 declaration 0x227a760
    void Destruct();
    // XP2 declaration 0x231b800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
