#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedLake : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_LakeCivilizations{};

    // Linux XP2 RVA 0x2df2d70
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetLakeCivilizations() const { return m_LakeCivilizations; }
    // Linux XP2 RVA 0x2df2900
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedLakeTypeHash{};

    // Linux XP2 RVA 0x2df2cf0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9eb0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedLakeTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLake
    // XP2 declaration 0x223fcf0
    NamedLake();
    // XP2 declaration 0x227e2d0
    // XP2 declaration 0x227e310
    virtual ~NamedLake();  // virtual slot 0
    // No separate body
    NamedLake(const GameCore::Definition::NamedLake &);
    // No separate body
    NamedLake(GameCore::Definition::NamedLake &&);
    // No separate body
    GameCore::Definition::NamedLake & operator=(const GameCore::Definition::NamedLake &);
    // No separate body
    GameCore::Definition::NamedLake & operator=(GameCore::Definition::NamedLake &&);
    // XP2 declaration 0x229a030
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223fd60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e9980
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d170
    const char * GetTypeName() const;
    // XP2 declaration 0x2203990
    void SetName(const char * name);
    // No separate body
    const char * GetNamedLakeType() const;
    // No separate body
    uint32 GetNamedLakeTypeHash() const;
    // XP2 declaration 0x22039b0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x229a050
    void SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
    // XP2 declaration 0x231d140
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NamedLakeType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCollectionBuilder
namespace GameCore::Definition {
class NamedLakeCollectionBuilder {
public:
    // XP2 declaration 0x22039f0
    static GameCore::Definition::NamedLake * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203ab0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedLakeLakeCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a000
    static const char * GetPropertySql();
    // XP2 declaration 0x229a040
    static void AssignProperty(GameCore::Definition::NamedLake * namedLake, GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
};
}
#endif // XP2 scaffold
