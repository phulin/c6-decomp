#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class PseudoYield : public IProperties {
public:
    std::string m_PseudoYieldType{};

    std::int32_t m_DatabaseRowId{};
    float m_DefaultValue{};

    // Linux XP2 RVA 0x210f090
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22441f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f5130
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x206f390
    [[nodiscard]] float GetDefaultValue() const { return m_DefaultValue; }
    // Linux XP2 RVA 0x2244200
    void SetDefaultValue(float defaultValue) { m_DefaultValue = defaultValue; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PseudoYieldTypeHash{};

    // Linux XP2 RVA 0x1fe4ca0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff8340
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PseudoYieldTypeHash; }

    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x22441b0
    static void Construct();
    // XP2 declaration 0x227f000
    // XP2 declaration 0x227f030
    void Destruct();
    // XP2 declaration 0x231d7e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
