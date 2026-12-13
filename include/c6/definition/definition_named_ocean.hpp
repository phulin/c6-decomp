#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedOcean : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_OceanCivilizations{};

    // Linux XP2 RVA 0x2df2a30
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2eb0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetOceanCivilizations() const { return m_OceanCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedOceanTypeHash{};

    // Linux XP2 RVA 0x2df2e30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22eb510
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedOceanTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOcean
    // XP2 declaration 0x2240330
    NamedOcean();
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    virtual ~NamedOcean();  // virtual slot 0
    // No separate body
    NamedOcean(const GameCore::Definition::NamedOcean &);
    // No separate body
    NamedOcean(GameCore::Definition::NamedOcean &&);
    // No separate body
    GameCore::Definition::NamedOcean & operator=(const GameCore::Definition::NamedOcean &);
    // No separate body
    GameCore::Definition::NamedOcean & operator=(GameCore::Definition::NamedOcean &&);
    // XP2 declaration 0x229a250
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22403a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22eafe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    // No separate body
    const char * GetNamedOceanType() const;
    // No separate body
    uint32 GetNamedOceanTypeHash() const;
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x229a270
    void SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
    // XP2 declaration 0x231d1e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NamedOceanType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCollectionBuilder
namespace GameCore::Definition {
class NamedOceanCollectionBuilder {
public:
    // XP2 declaration 0x2203e90
    static GameCore::Definition::NamedOcean * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203f40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203f50
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedOceanOceanCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a220
    static const char * GetPropertySql();
    // XP2 declaration 0x229a260
    static void AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
};
}
#endif // XP2 scaffold
