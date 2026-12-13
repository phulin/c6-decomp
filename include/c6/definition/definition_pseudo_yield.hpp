#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class PseudoYield : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PseudoYieldTypeHash{};

    // Linux XP2 RVA 0x1fe4ca0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff8340
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PseudoYieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::PseudoYield
    // XP2 declaration 0x22441b0
    PseudoYield();
    // XP2 declaration 0x227f000
    // XP2 declaration 0x227f030
    virtual ~PseudoYield();  // virtual slot 0
    // No separate body
    PseudoYield(const GameCore::Definition::PseudoYield &);
    // No separate body
    PseudoYield(GameCore::Definition::PseudoYield &&);
    // No separate body
    GameCore::Definition::PseudoYield & operator=(const GameCore::Definition::PseudoYield &);
    // No separate body
    GameCore::Definition::PseudoYield & operator=(GameCore::Definition::PseudoYield &&);
    // XP2 declaration 0x210f090
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22441f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22f5130
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d810
    const char * GetTypeName() const;
    // XP2 declaration 0x206f390
    float GetDefaultValue() const;
    // XP2 declaration 0x2244200
    void SetDefaultValue(float defaultValue);
    // No separate body
    const char * GetPseudoYieldType() const;
    // No separate body
    uint32 GetPseudoYieldTypeHash() const;
    // XP2 declaration 0x22078c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x231d7e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    float m_DefaultValue;  // offset 0x1c
    String::Basic m_PseudoYieldType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::PseudoYieldCollectionBuilder
namespace GameCore::Definition {
class PseudoYieldCollectionBuilder {
public:
    // XP2 declaration 0x2207900
    static GameCore::Definition::PseudoYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22079a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22079b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
