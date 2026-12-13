#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedSea : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_SeaCivilizations{};

    // Linux XP2 RVA 0x2df29a0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2ff0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetSeaCivilizations() const { return m_SeaCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedSeaTypeHash{};

    // Linux XP2 RVA 0x2df2f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ecb70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedSeaTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSea
    // XP2 declaration 0x2240970
    NamedSea();
    // XP2 declaration 0x227e590
    // XP2 declaration 0x227e5d0
    virtual ~NamedSea();  // virtual slot 0
    // No separate body
    NamedSea(const GameCore::Definition::NamedSea &);
    // No separate body
    NamedSea(GameCore::Definition::NamedSea &&);
    // No separate body
    GameCore::Definition::NamedSea & operator=(const GameCore::Definition::NamedSea &);
    // No separate body
    GameCore::Definition::NamedSea & operator=(GameCore::Definition::NamedSea &&);
    // XP2 declaration 0x229a470
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22409e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ec640
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d2b0
    const char * GetTypeName() const;
    // XP2 declaration 0x22042d0
    void SetName(const char * name);
    // No separate body
    const char * GetNamedSeaType() const;
    // No separate body
    uint32 GetNamedSeaTypeHash() const;
    // XP2 declaration 0x22042f0
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x229a490
    void SetSeaCivilizations(GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
    // XP2 declaration 0x231d280
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NamedSeaType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCollectionBuilder
namespace GameCore::Definition {
class NamedSeaCollectionBuilder {
public:
    // XP2 declaration 0x2204330
    static GameCore::Definition::NamedSea * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22043e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22043f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedSeaSeaCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a440
    static const char * GetPropertySql();
    // XP2 declaration 0x229a480
    static void AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
};
}
#endif // XP2 scaffold
