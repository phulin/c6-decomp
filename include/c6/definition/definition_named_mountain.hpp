#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class NamedMountain : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_MountainCivilizations{};

    // Linux XP2 RVA 0x2df2c30
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetMountainCivilizations() const { return m_MountainCivilizations; }
    // Linux XP2 RVA 0x295dc80
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedMountainTypeHash{};

    // Linux XP2 RVA 0x295db10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ea9e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedMountainTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountain
    // XP2 declaration 0x2240010
    NamedMountain();
    // XP2 declaration 0x227e380
    // XP2 declaration 0x227e3c0
    virtual ~NamedMountain();  // virtual slot 0
    // No separate body
    NamedMountain(const GameCore::Definition::NamedMountain &);
    // No separate body
    NamedMountain(GameCore::Definition::NamedMountain &&);
    // No separate body
    GameCore::Definition::NamedMountain & operator=(const GameCore::Definition::NamedMountain &);
    // No separate body
    GameCore::Definition::NamedMountain & operator=(GameCore::Definition::NamedMountain &&);
    // XP2 declaration 0x229a140
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240080
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ea4b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d1c0
    const char * GetTypeName() const;
    // XP2 declaration 0x2203be0
    void SetName(const char * name);
    // No separate body
    const char * GetNamedMountainType() const;
    // No separate body
    uint32 GetNamedMountainTypeHash() const;
    // XP2 declaration 0x2203c00
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x229a160
    void SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
    // XP2 declaration 0x231d190
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_NamedMountainType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCollectionBuilder
namespace GameCore::Definition {
class NamedMountainCollectionBuilder {
public:
    // XP2 declaration 0x2203c40
    static GameCore::Definition::NamedMountain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203cf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203d00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedMountainMountainCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a110
    static const char * GetPropertySql();
    // XP2 declaration 0x229a150
    static void AssignProperty(GameCore::Definition::NamedMountain * namedMountain, GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
};
}
#endif // XP2 scaffold
