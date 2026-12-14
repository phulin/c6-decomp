#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DistrictReplace : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x228f240
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2230010
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c4d90
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x228f9d0
    void SetBaseDistrictReference(const District* baseDistrictReference) { m_BaseDistrictReference = baseDistrictReference; }
    // Linux XP2 RVA 0x228fa00
    void SetReplacementDistrictReference(const District* replacementDistrictReference) { m_ReplacementDistrictReference = replacementDistrictReference; }

    std::string m_ReplacesDistrictType{};
    const District* m_BaseDistrictReference{};
    const District* m_ReplacementDistrictReference{};

    // Linux XP2 RVA 0x20dd960
    [[nodiscard]] const District* GetBaseDistrictReference() const { return m_BaseDistrictReference; }
    // Linux XP2 RVA 0x20f32b0
    [[nodiscard]] const District* GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }
    // Linux XP2 RVA 0x2baaff0
    [[nodiscard]] const char* GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }

    std::uint32_t m_CivUniqueDistrictTypeHash{};

    // Linux XP2 RVA 0x2939440
    [[nodiscard]] std::uint32_t GetCivUniqueDistrictTypeHash() const { return m_CivUniqueDistrictTypeHash; }
    // Linux XP2 RVA 0x22c52c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivUniqueDistrictTypeHash; }

    // XP2 declaration 0x21f5320
    void SetCivUniqueDistrictType(const char * civUniqueDistrictType);
    // XP2 declaration 0x21f5360
    void SetReplacesDistrictType(const char * replacesDistrictType);
    // XP2 declaration 0x222ffb0
    static void Construct();
    // XP2 declaration 0x227b0a0
    // XP2 declaration 0x227b0d0
    void Destruct();
    // XP2 declaration 0x231bb40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bb70
    const char * GetTypeName() const;
};
}
