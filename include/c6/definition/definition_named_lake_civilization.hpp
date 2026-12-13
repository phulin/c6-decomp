#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedLakeCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedLake* m_NamedLakeReference{};

    // Linux XP2 RVA 0x2df2cd0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2ce0
    [[nodiscard]] const NamedLake* GetNamedLakeReference() const { return m_NamedLakeReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCivilization
    // XP2 declaration 0x223fea0
    NamedLakeCivilization();
    // XP2 declaration 0x227e330
    // XP2 declaration 0x227e360
    virtual ~NamedLakeCivilization();  // virtual slot 0
    // No separate body
    NamedLakeCivilization(const GameCore::Definition::NamedLakeCivilization &);
    // No separate body
    NamedLakeCivilization(GameCore::Definition::NamedLakeCivilization &&);
    // No separate body
    GameCore::Definition::NamedLakeCivilization & operator=(const GameCore::Definition::NamedLakeCivilization &);
    // No separate body
    GameCore::Definition::NamedLakeCivilization & operator=(GameCore::Definition::NamedLakeCivilization &&);
    // XP2 declaration 0x229a090
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223ff00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ea190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2203ad0
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedLakeType() const;
    // XP2 declaration 0x2203af0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x229a100
    void SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference);
    // XP2 declaration 0x231d180
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_NamedLakeType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedLakeCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203b10
    static GameCore::Definition::NamedLakeCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203bc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder
namespace GameCore::Definition {
class NamedLakeCivilizationNamedLakeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a060
    static const char * GetPropertySql();
    // XP2 declaration 0x229a0f0
    static void AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference);
};
}
#endif // XP2 scaffold
