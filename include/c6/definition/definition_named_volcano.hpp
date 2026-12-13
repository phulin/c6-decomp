#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedVolcano : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_VolcanoCivilizations{};

    // Linux XP2 RVA 0x295dee0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2dd96e0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetVolcanoCivilizations() const { return m_VolcanoCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedVolcanoTypeHash{};

    // Linux XP2 RVA 0x2907600
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ed6a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedVolcanoTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcano
    // XP2 declaration 0x2240c90
    NamedVolcano();
    // XP2 declaration 0x227e640
    // XP2 declaration 0x227e680
    virtual ~NamedVolcano();  // virtual slot 0
    // No separate body
    NamedVolcano(const GameCore::Definition::NamedVolcano &);
    // No separate body
    NamedVolcano(GameCore::Definition::NamedVolcano &&);
    // No separate body
    GameCore::Definition::NamedVolcano & operator=(const GameCore::Definition::NamedVolcano &);
    // No separate body
    GameCore::Definition::NamedVolcano & operator=(GameCore::Definition::NamedVolcano &&);
    // XP2 declaration 0x229a580
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240d00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ed170
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d300
    const char * GetTypeName() const;
    // XP2 declaration 0x2204520
    void SetName(const char * name);
    // No separate body
    const char * GetNamedVolcanoType() const;
    // No separate body
    uint32 GetNamedVolcanoTypeHash() const;
    // XP2 declaration 0x2204540
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x229a5a0
    void SetVolcanoCivilizations(GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
    // XP2 declaration 0x231d2d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NamedVolcanoType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCollectionBuilder
namespace GameCore::Definition {
class NamedVolcanoCollectionBuilder {
public:
    // XP2 declaration 0x2204580
    static GameCore::Definition::NamedVolcano * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204630
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204640
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedVolcanoVolcanoCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a550
    static const char * GetPropertySql();
    // XP2 declaration 0x229a590
    static void AssignProperty(GameCore::Definition::NamedVolcano * namedVolcano, GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
};
}
#endif // XP2 scaffold
