#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class AgendaTag : public IProperties {
public:
    DefinitionReferenceCollection<Agenda> m_RandomAgendaCollection{};

    // Linux XP2 RVA 0x29fbb00
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTag
    // XP2 declaration 0x2220fa0
    AgendaTag();
    // XP2 declaration 0x22782f0
    // XP2 declaration 0x2278320
    virtual ~AgendaTag();  // virtual slot 0
    // No separate body
    AgendaTag(const GameCore::Definition::AgendaTag &);
    // No separate body
    AgendaTag(GameCore::Definition::AgendaTag &&);
    // No separate body
    GameCore::Definition::AgendaTag & operator=(const GameCore::Definition::AgendaTag &);
    // No separate body
    GameCore::Definition::AgendaTag & operator=(GameCore::Definition::AgendaTag &&);
    // XP2 declaration 0x2282e00
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2220ff0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a7940
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22a7e70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231aa10
    const char * GetTypeName() const;
    // No separate body
    const char * GetAgendaTagType() const;
    // No separate body
    uint32 GetAgendaTagTypeHash() const;
    // XP2 declaration 0x21e8320
    void SetAgendaTagType(const char * agendaTagType);
    // XP2 declaration 0x2282e20
    void SetRandomAgendaCollection(GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x231a9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AgendaTagTypeHash;  // offset 0x18
    String::Basic m_AgendaTagType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTagCollectionBuilder
namespace GameCore::Definition {
class AgendaTagCollectionBuilder {
public:
    // XP2 declaration 0x21e8360
    static GameCore::Definition::AgendaTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e83e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e83f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder
namespace GameCore::Definition {
class AgendaTagRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e10
    static void AssignProperty(GameCore::Definition::AgendaTag * agendaTag, GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
};
}
#endif // XP2 scaffold
