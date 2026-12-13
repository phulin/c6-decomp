#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Agenda : public IProperties {
public:
    std::string m_AgendaType{};
    DefinitionReferenceCollection<Agenda> m_FirstExclusions{};
    DefinitionReferenceCollection<RandomAgenda> m_RandomAgendaCollection{};
    DefinitionReferenceCollection<Agenda> m_SecondExclusions{};

    // Linux XP2 RVA 0x1fce7f0
    [[nodiscard]] const char* GetAgendaType() const { return m_AgendaType.c_str(); }
    // Linux XP2 RVA 0x2b35380
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetFirstExclusions() const { return m_FirstExclusions; }
    // Linux XP2 RVA 0x29fbb30
    [[nodiscard]] const DefinitionReferenceCollection<RandomAgenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }
    // Linux XP2 RVA 0x2b35390
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetSecondExclusions() const { return m_SecondExclusions; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x21040b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2115210
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Agenda
    // XP2 declaration 0x2220790
    Agenda();
    // XP2 declaration 0x2278180
    // XP2 declaration 0x22781f0
    virtual ~Agenda();  // virtual slot 0
    // No separate body
    Agenda(const GameCore::Definition::Agenda &);
    // No separate body
    Agenda(GameCore::Definition::Agenda &&);
    // No separate body
    GameCore::Definition::Agenda & operator=(const GameCore::Definition::Agenda &);
    // No separate body
    GameCore::Definition::Agenda & operator=(GameCore::Definition::Agenda &&);
    // XP2 declaration 0x210b400
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2220850
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22a6e30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231a9c0
    const char * GetTypeName() const;
    // No separate body
    uint32 GetAgendaTypeHash() const;
    // XP2 declaration 0x21e7f80
    void SetAgendaType(const char * agendaType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21e7fc0
    void SetDescription(const char * description);
    // XP2 declaration 0x26ae8e0
    const char * GetName() const;
    // XP2 declaration 0x21e7fe0
    void SetName(const char * name);
    // XP2 declaration 0x214f8a0
    const char * GetOperationList() const;
    // XP2 declaration 0x21e8000
    void SetOperationList(const char * operationList);
    // XP2 declaration 0x2282510
    void SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions);
    // XP2 declaration 0x2282890
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x2282950
    void SetSecondExclusions(GameCore::Definition::AgendaReferenceCollection && secondExclusions);
    // XP2 declaration 0x2915650
    const GameCore::Definition::TraitReferenceCollection & GetTraitCollection() const;
    // XP2 declaration 0x2282c40
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231a990
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Description;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_OperationList;  // offset 0x38
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;  // offset 0x90
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaCollectionBuilder
namespace GameCore::Definition {
class AgendaCollectionBuilder {
public:
    // XP2 declaration 0x21e8060
    static GameCore::Definition::Agenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8190
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaFirstExclusionsPropertyBuilder
namespace GameCore::Definition {
class AgendaFirstExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282270
    static const char * GetPropertySql();
    // XP2 declaration 0x22822d0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder
namespace GameCore::Definition {
class AgendaRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
public:
    // XP2 declaration 0x22825b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282640
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaSecondExclusionsPropertyBuilder
namespace GameCore::Definition {
class AgendaSecondExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282930
    static const char * GetPropertySql();
    // XP2 declaration 0x2282940
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTraitCollectionPropertyBuilder
namespace GameCore::Definition {
class AgendaTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x2282960
    static const char * GetPropertySql();
    // XP2 declaration 0x22829f0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection);
};
}
#endif // XP2 scaffold
