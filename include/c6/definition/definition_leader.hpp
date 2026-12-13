#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Leader : public IProperties {
public:
    std::string m_LeaderType{};
    std::string m_Name{};
    std::string m_Sex{};
    DefinitionReferenceCollection<Civilization> m_CivilizationCollection{};
    const Leader* m_InheritLeaderReference{};
    DefinitionReferenceCollection<AgendaPreferredLeader> m_PreferredAgendaCollection{};
    DefinitionReferenceCollection<Trait> m_TraitCollection{};

    // Linux XP2 RVA 0x21043a0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetCivilizationCollection() const { return m_CivilizationCollection; }
    // Linux XP2 RVA 0x214f690
    [[nodiscard]] const Leader* GetInheritLeaderReference() const { return m_InheritLeaderReference; }
    // Linux XP2 RVA 0x1fcc310
    [[nodiscard]] const char* GetLeaderType() const { return m_LeaderType.c_str(); }
    // Linux XP2 RVA 0x2792a40
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29fbc40
    [[nodiscard]] const DefinitionReferenceCollection<AgendaPreferredLeader>& GetPreferredAgendaCollection() const { return m_PreferredAgendaCollection; }
    // Linux XP2 RVA 0x242a3d0
    [[nodiscard]] const char* GetSex() const { return m_Sex.c_str(); }
    // Linux XP2 RVA 0x2425a40
    [[nodiscard]] const DefinitionReferenceCollection<Trait>& GetTraitCollection() const { return m_TraitCollection; }
    // Linux XP2 RVA 0x231ccc0
    [[nodiscard]] const char* GetTypeName() const { return m_LeaderType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_LeaderTypeHash{};

    // Linux XP2 RVA 0x2104030
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2426500
    [[nodiscard]] std::uint32_t GetLeaderTypeHash() const { return m_LeaderTypeHash; }
    // Linux XP2 RVA 0x22e2790
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_LeaderTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Leader
    // XP2 declaration 0x223d960
    Leader();
    // XP2 declaration 0x227db30
    // XP2 declaration 0x227dbb0
    virtual ~Leader();  // virtual slot 0
    // No separate body
    Leader(const GameCore::Definition::Leader &);
    // No separate body
    Leader(GameCore::Definition::Leader &&);
    // No separate body
    GameCore::Definition::Leader & operator=(const GameCore::Definition::Leader &);
    // No separate body
    GameCore::Definition::Leader & operator=(GameCore::Definition::Leader &&);
    // XP2 declaration 0x2282d80
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223da40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e2270
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetInheritFrom() const;
    // XP2 declaration 0x2201350
    void SetInheritFrom(const char * inheritFrom);
    // XP2 declaration 0x2104020
    bool IsIsBarbarianLeader() const;
    // XP2 declaration 0x223da50
    void SetIsIsBarbarianLeader(bool isBarbarianLeader);
    // XP2 declaration 0x22013b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22013f0
    void SetName(const char * name);
    // XP2 declaration 0x214f660
    const char * GetOperationList() const;
    // XP2 declaration 0x2201410
    void SetOperationList(const char * operationList);
    // No separate body
    int32 GetSameSexPercentage() const;
    // XP2 declaration 0x223da60
    void SetSameSexPercentage(int32 sameSexPercentage);
    // No separate body
    int32 GetSceneLayers() const;
    // XP2 declaration 0x223da70
    void SetSceneLayers(int32 sceneLayers);
    // XP2 declaration 0x2201470
    void SetSex(const char * sex);
    // XP2 declaration 0x2299330
    void SetCivilizationCollection(GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
    // XP2 declaration 0x22993f0
    void SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference);
    // XP2 declaration 0x22996d0
    void SetPreferredAgendaCollection(GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
    // XP2 declaration 0x217a460
    const GameCore::Definition::ReligionReferenceCollection & GetReligionCollection() const;
    // XP2 declaration 0x2299790
    void SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection);
    // XP2 declaration 0x22997c0
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231cc90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_SameSexPercentage;  // offset 0x1c
    int32 m_SceneLayers;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_InheritFrom;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_OperationList;  // offset 0x50
    bool m_IsBarbarianLeader : 1;  // offset 0x60
    GameCore::Definition::ReligionReferenceCollection m_ReligionCollection;  // offset 0xa0
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder
namespace GameCore::Definition {
class LeaderCivilizationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299040
    static const char * GetPropertySql();
    // XP2 declaration 0x22990f0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderCollectionBuilder
namespace GameCore::Definition {
class LeaderCollectionBuilder {
public:
    // XP2 declaration 0x2201490
    static GameCore::Definition::Leader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201650
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder
namespace GameCore::Definition {
class LeaderInheritLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22993d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22993e0
    static void AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder
namespace GameCore::Definition {
class LeaderPreferredAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader> > {
public:
    // XP2 declaration 0x2299400
    static const char * GetPropertySql();
    // XP2 declaration 0x2299490
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderReligionCollectionPropertyBuilder
namespace GameCore::Definition {
class LeaderReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
public:
    // XP2 declaration 0x2299770
    static const char * GetPropertySql();
    // XP2 declaration 0x2299780
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderTraitCollectionPropertyBuilder
namespace GameCore::Definition {
class LeaderTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x22997a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22997b0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection);
};
}
#endif // XP2 scaffold
