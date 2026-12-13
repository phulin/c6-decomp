#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Map_GreatPersonClass : public IProperties {
public:
    std::optional<std::int32_t> m_MaxWorldInstances{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x29d4170
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
    // Linux XP2 RVA 0x29d4150
    [[nodiscard]] std::optional<std::int32_t> GetMaxWorldInstances() const { return m_MaxWorldInstances; }

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClass
    // XP2 declaration 0x223e990
    Map_GreatPersonClass();
    // XP2 declaration 0x227de90
    // XP2 declaration 0x227dec0
    virtual ~Map_GreatPersonClass();  // virtual slot 0
    // No separate body
    Map_GreatPersonClass(const GameCore::Definition::Map_GreatPersonClass &);
    // No separate body
    Map_GreatPersonClass(GameCore::Definition::Map_GreatPersonClass &&);
    // No separate body
    GameCore::Definition::Map_GreatPersonClass & operator=(const GameCore::Definition::Map_GreatPersonClass &);
    // No separate body
    GameCore::Definition::Map_GreatPersonClass & operator=(GameCore::Definition::Map_GreatPersonClass &&);
    // XP2 declaration 0x2299950
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e9f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e4900
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x2202420
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // No separate body
    const char * GetMapSizeType() const;
    // XP2 declaration 0x2202440
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223ea00
    void SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances);
    // XP2 declaration 0x2299c70
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // No separate body
    const GameCore::Definition::Map * GetMapSizeReference() const;
    // XP2 declaration 0x2299cf0
    void SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference);
    // XP2 declaration 0x231ce10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GreatPersonClassType;  // offset 0x20
    String::Basic m_MapSizeType;  // offset 0x28
    const GameCore::Definition::Map * m_MapSizeReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClassCollectionBuilder
namespace GameCore::Definition {
class Map_GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x2202460
    static GameCore::Definition::Map_GreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202580
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c30
    static const char * GetPropertySql();
    // XP2 declaration 0x2299c60
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder
namespace GameCore::Definition {
class Map_GreatPersonClassMapSizeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ce0
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference);
};
}
#endif // XP2 scaffold
