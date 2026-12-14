#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitAbility : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    bool m_ShowFloatTextWhenEarned{};
    UnitAbilityModifierReferenceCollection m_UnitAbilityModifierCollection{};

    // Linux XP2 RVA 0x23249a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22752a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2311d60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22752b0
    void SetIsInactive(bool inactive) { m_Inactive = inactive; }
    // Linux XP2 RVA 0x22752c0
    void SetIsPermanent(bool permanent) { m_Permanent = permanent; }
    // Linux XP2 RVA 0x22752d0
    void SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) { m_ShowFloatTextWhenEarned = showFloatTextWhenEarned; }
    // Linux XP2 RVA 0x20dfbb0
    [[nodiscard]] const UnitAbilityModifierReferenceCollection& GetUnitAbilityModifierCollection() const { return m_UnitAbilityModifierCollection; }
    // Linux XP2 RVA 0x2324c80
    void SetUnitAbilityModifierCollection(UnitAbilityModifierReferenceCollection&& unitAbilityModifierCollection) { m_UnitAbilityModifierCollection = std::move(unitAbilityModifierCollection); }

    std::string m_UnitAbilityType{};
    bool m_Inactive{};
    bool m_Permanent{};

    // Linux XP2 RVA 0x20e3330
    [[nodiscard]] const char* GetTypeName() const { return m_UnitAbilityType.c_str(); }
    // Linux XP2 RVA 0x242f970
    [[nodiscard]] const char* GetUnitAbilityType() const { return m_UnitAbilityType.c_str(); }
    // Linux XP2 RVA 0x2c2c5e0
    [[nodiscard]] bool IsInactive() const { return m_Inactive; }
    // Linux XP2 RVA 0x2d81980
    [[nodiscard]] bool IsPermanent() const { return m_Permanent; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitAbilityTypeHash{};

    // Linux XP2 RVA 0x20e3340
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2312290
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitAbilityTypeHash; }

    // XP2 declaration 0x221c1a0
    void SetDescription(const char * description);
    // XP2 declaration 0x221c200
    void SetName(const char * name);
    // XP2 declaration 0x221c260
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x2275210
    static void Construct();
    // XP2 declaration 0x2281450
    // XP2 declaration 0x2281490
    void Destruct();
    // XP2 declaration 0x231ee70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295b9e0
    const char * GetName() const;
};
}
