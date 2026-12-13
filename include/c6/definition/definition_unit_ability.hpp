#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbility
    // XP2 declaration 0x2275210
    UnitAbility();
    // XP2 declaration 0x2281450
    // XP2 declaration 0x2281490
    virtual ~UnitAbility();  // virtual slot 0
    // No separate body
    UnitAbility(const GameCore::Definition::UnitAbility &);
    // No separate body
    UnitAbility(GameCore::Definition::UnitAbility &&);
    // No separate body
    GameCore::Definition::UnitAbility & operator=(const GameCore::Definition::UnitAbility &);
    // No separate body
    GameCore::Definition::UnitAbility & operator=(GameCore::Definition::UnitAbility &&);
    // XP2 declaration 0x23249a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22752a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2311d60
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221c1a0
    void SetDescription(const char * description);
    // XP2 declaration 0x22752b0
    void SetIsInactive(bool inactive);
    // XP2 declaration 0x295b9e0
    const char * GetName() const;
    // XP2 declaration 0x221c200
    void SetName(const char * name);
    // XP2 declaration 0x22752c0
    void SetIsPermanent(bool permanent);
    // No separate body
    bool IsShowFloatTextWhenEarned() const;
    // XP2 declaration 0x22752d0
    void SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned);
    // No separate body
    uint32 GetUnitAbilityTypeHash() const;
    // XP2 declaration 0x221c260
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x20dfbb0
    const GameCore::Definition::UnitAbilityModifierReferenceCollection & GetUnitAbilityModifierCollection() const;
    // XP2 declaration 0x2324c80
    void SetUnitAbilityModifierCollection(GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
    // XP2 declaration 0x231ee70
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    bool m_ShowFloatTextWhenEarned : 1;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Name;  // offset 0x40
    GameCore::Definition::UnitAbilityModifierReferenceCollection m_UnitAbilityModifierCollection;  // offset 0x50
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityCollectionBuilder
namespace GameCore::Definition {
class UnitAbilityCollectionBuilder {
public:
    // XP2 declaration 0x221c2a0
    static GameCore::Definition::UnitAbility * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c400
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c410
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> > {
public:
    // XP2 declaration 0x2324990
    static const char * GetPropertySql();
    // XP2 declaration 0x2324a30
    static void AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
};
}
#endif // XP2 scaffold
