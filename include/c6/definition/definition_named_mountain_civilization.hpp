#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedMountainCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedMountain* m_NamedMountainReference{};

    // Linux XP2 RVA 0x2df2ba0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2bb0
    [[nodiscard]] const NamedMountain* GetNamedMountainReference() const { return m_NamedMountainReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCivilization
    // XP2 declaration 0x22401c0
    NamedMountainCivilization();
    // XP2 declaration 0x227e3e0
    // XP2 declaration 0x227e410
    virtual ~NamedMountainCivilization();  // virtual slot 0
    // No separate body
    NamedMountainCivilization(const GameCore::Definition::NamedMountainCivilization &);
    // No separate body
    NamedMountainCivilization(GameCore::Definition::NamedMountainCivilization &&);
    // No separate body
    GameCore::Definition::NamedMountainCivilization & operator=(const GameCore::Definition::NamedMountainCivilization &);
    // No separate body
    GameCore::Definition::NamedMountainCivilization & operator=(GameCore::Definition::NamedMountainCivilization &&);
    // XP2 declaration 0x229a1a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240220
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eacc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2203d20
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedMountainType() const;
    // XP2 declaration 0x2203d40
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x229a210
    void SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference);
    // XP2 declaration 0x231d1d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_NamedMountainType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedMountainCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203d60
    static GameCore::Definition::NamedMountainCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203e10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder
namespace GameCore::Definition {
class NamedMountainCivilizationNamedMountainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a170
    static const char * GetPropertySql();
    // XP2 declaration 0x229a200
    static void AssignProperty(GameCore::Definition::NamedMountainCivilization * namedMountainCivilization, const GameCore::Definition::NamedMountain * namedMountainReference);
};
}
#endif // XP2 scaffold
