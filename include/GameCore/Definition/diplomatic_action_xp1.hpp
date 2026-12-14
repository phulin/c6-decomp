#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction_XP1 : public IProperties {
public:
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

public:
    // XP2 declaration 0x21f2d40
    void SetAllianceType(const char * allianceType);
    // XP2 declaration 0x21f2da0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x21f2de0
    void SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType);
    // XP2 declaration 0x222c2c0
    static void Construct();
    // XP2 declaration 0x222c340
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222c350
    void SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd);
    // XP2 declaration 0x222c360
    void SetIsRequiresBrokenPromise(bool requiresBrokenPromise);
    // XP2 declaration 0x222c370
    void SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment);
    // XP2 declaration 0x227a720
    // XP2 declaration 0x227a760
    void Destruct();
    // XP2 declaration 0x228c090
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228c0b0
    void SetAllianceReference(const GameCore::Definition::Alliance * allianceReference);
    // XP2 declaration 0x228c0e0
    void SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
    // XP2 declaration 0x22be3a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b830
    const char * GetTypeName() const;
};
}
