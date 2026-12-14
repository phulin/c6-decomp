#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Defeat : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::optional<bool> m_OneMoreTurn{};

    // Linux XP2 RVA 0x222b660
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bbaf0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222b670
    void SetIsEnabledByDefault(bool enabledByDefault) { m_EnabledByDefault = enabledByDefault; }
    // Linux XP2 RVA 0x222b680
    void SetIsGlobal(bool global) { m_Global = global; }
    // Linux XP2 RVA 0x222b690
    void SetIsOneMoreTurn(const std::optional<bool>& oneMoreTurn) { m_OneMoreTurn = oneMoreTurn; }

    std::string m_DefeatType{};
    std::string m_RequirementSetId{};
    bool m_EnabledByDefault{};
    bool m_Global{};

    // Linux XP2 RVA 0x2a34a10
    [[nodiscard]] const char* GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
    // Linux XP2 RVA 0x231b690
    [[nodiscard]] const char* GetTypeName() const { return m_DefeatType.c_str(); }
    // Linux XP2 RVA 0x2a349e0
    [[nodiscard]] bool IsEnabledByDefault() const { return m_EnabledByDefault; }
    // Linux XP2 RVA 0x2a34a00
    [[nodiscard]] bool IsGlobal() const { return m_Global; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DefeatTypeHash{};

    // Linux XP2 RVA 0x295c750
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bc020
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DefeatTypeHash; }

    // XP2 declaration 0x21f1cd0
    void SetBlurb(const char * blurb);
    // XP2 declaration 0x21f1cf0
    void SetDefeatType(const char * defeatType);
    // XP2 declaration 0x21f1d30
    void SetName(const char * name);
    // XP2 declaration 0x21f1d50
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x222b5c0
    static void Construct();
    // XP2 declaration 0x227a4d0
    // XP2 declaration 0x227a510
    void Destruct();
    // XP2 declaration 0x231b660
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295c8c0
    const char * GetName() const;
};
}
