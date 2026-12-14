#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitAbility : public IProperties {
public:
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

public:
    // XP2 declaration 0x20dfbb0
    const GameCore::Definition::UnitAbilityModifierReferenceCollection & GetUnitAbilityModifierCollection() const;
    // XP2 declaration 0x221c1a0
    void SetDescription(const char * description);
    // XP2 declaration 0x221c200
    void SetName(const char * name);
    // XP2 declaration 0x221c260
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x2275210
    static void Construct();
    // XP2 declaration 0x22752a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22752b0
    void SetIsInactive(bool inactive);
    // XP2 declaration 0x22752c0
    void SetIsPermanent(bool permanent);
    // XP2 declaration 0x22752d0
    void SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned);
    // XP2 declaration 0x2281450
    // XP2 declaration 0x2281490
    void Destruct();
    // XP2 declaration 0x2311d60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ee70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x23249a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2324c80
    void SetUnitAbilityModifierCollection(GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
    // XP2 declaration 0x295b9e0
    const char * GetName() const;
};
}
