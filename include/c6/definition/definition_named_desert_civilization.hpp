#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedDesertCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedDesert* m_NamedDesertReference{};

    // Linux XP2 RVA 0x2df2a70
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2a80
    [[nodiscard]] const NamedDesert* GetNamedDesertReference() const { return m_NamedDesertReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCivilization
    // XP2 declaration 0x223fb80
    NamedDesertCivilization();
    // XP2 declaration 0x227e280
    // XP2 declaration 0x227e2b0
    virtual ~NamedDesertCivilization();  // virtual slot 0
    // No separate body
    NamedDesertCivilization(const GameCore::Definition::NamedDesertCivilization &);
    // No separate body
    NamedDesertCivilization(GameCore::Definition::NamedDesertCivilization &&);
    // No separate body
    GameCore::Definition::NamedDesertCivilization & operator=(const GameCore::Definition::NamedDesertCivilization &);
    // No separate body
    GameCore::Definition::NamedDesertCivilization & operator=(GameCore::Definition::NamedDesertCivilization &&);
    // XP2 declaration 0x2299f80
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223fbe0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e9660
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2203880
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedDesertType() const;
    // XP2 declaration 0x22038a0
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x2299ff0
    void SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference);
    // XP2 declaration 0x231d130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_NamedDesertType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedDesertCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22038c0
    static GameCore::Definition::NamedDesertCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203970
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder
namespace GameCore::Definition {
class NamedDesertCivilizationNamedDesertReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299f50
    static const char * GetPropertySql();
    // XP2 declaration 0x2299fe0
    static void AssignProperty(GameCore::Definition::NamedDesertCivilization * namedDesertCivilization, const GameCore::Definition::NamedDesert * namedDesertReference);
};
}
#endif // XP2 scaffold
