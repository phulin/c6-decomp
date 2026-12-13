#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedDesert : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_DesertCivilizations{};

    // Linux XP2 RVA 0x2df2b00
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetDesertCivilizations() const { return m_DesertCivilizations; }
    // Linux XP2 RVA 0x295da60
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedDesertTypeHash{};

    // Linux XP2 RVA 0x295d8f0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9380
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedDesertTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesert
    // XP2 declaration 0x223f9d0
    NamedDesert();
    // XP2 declaration 0x227e220
    // XP2 declaration 0x227e260
    virtual ~NamedDesert();  // virtual slot 0
    // No separate body
    NamedDesert(const GameCore::Definition::NamedDesert &);
    // No separate body
    NamedDesert(GameCore::Definition::NamedDesert &&);
    // No separate body
    GameCore::Definition::NamedDesert & operator=(const GameCore::Definition::NamedDesert &);
    // No separate body
    GameCore::Definition::NamedDesert & operator=(GameCore::Definition::NamedDesert &&);
    // XP2 declaration 0x2299f20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223fa40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e8e50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d120
    const char * GetTypeName() const;
    // XP2 declaration 0x2203740
    void SetName(const char * name);
    // No separate body
    const char * GetNamedDesertType() const;
    // No separate body
    uint32 GetNamedDesertTypeHash() const;
    // XP2 declaration 0x2203760
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x2299f40
    void SetDesertCivilizations(GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
    // XP2 declaration 0x231d0f0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NamedDesertType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCollectionBuilder
namespace GameCore::Definition {
class NamedDesertCollectionBuilder {
public:
    // XP2 declaration 0x22037a0
    static GameCore::Definition::NamedDesert * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203850
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203860
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedDesertDesertCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299ef0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299f30
    static void AssignProperty(GameCore::Definition::NamedDesert * namedDesert, GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
};
}
#endif // XP2 scaffold
