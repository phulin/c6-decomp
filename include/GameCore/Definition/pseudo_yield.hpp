#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class PseudoYield : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PseudoYieldTypeHash{};

    // Linux XP2 RVA 0x1fe4ca0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff8340
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PseudoYieldTypeHash; }

public:
    // XP2 declaration 0x206f390
    float GetDefaultValue() const;
    // XP2 declaration 0x210f090
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22078c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x22441b0
    static void Construct();
    // XP2 declaration 0x22441f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244200
    void SetDefaultValue(float defaultValue);
    // XP2 declaration 0x227f000
    // XP2 declaration 0x227f030
    void Destruct();
    // XP2 declaration 0x22f5130
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d7e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d810
    const char * GetTypeName() const;
};
}
