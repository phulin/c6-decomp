#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgenda
namespace GameCore::Definition {
class ExclusiveAgenda : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2233400
    ExclusiveAgenda();
    // XP2 declaration 0x227bbf0
    // XP2 declaration 0x227bc20
    virtual ~ExclusiveAgenda();  // virtual slot 0
    // No separate body
    ExclusiveAgenda(const GameCore::Definition::ExclusiveAgenda &);
    // No separate body
    ExclusiveAgenda(GameCore::Definition::ExclusiveAgenda &&);
    // No separate body
    GameCore::Definition::ExclusiveAgenda & operator=(const GameCore::Definition::ExclusiveAgenda &);
    // No separate body
    GameCore::Definition::ExclusiveAgenda & operator=(GameCore::Definition::ExclusiveAgenda &&);
    // XP2 declaration 0x2292930
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2233460
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca5e0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAgendaOne() const;
    // XP2 declaration 0x21f8620
    void SetAgendaOne(const char * agendaOne);
    // No separate body
    const char * GetAgendaTwo() const;
    // XP2 declaration 0x21f8640
    void SetAgendaTwo(const char * agendaTwo);
    // No separate body
    const GameCore::Definition::Agenda * GetAgendaOneReference() const;
    // XP2 declaration 0x2292950
    void SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference);
    // No separate body
    const GameCore::Definition::Agenda * GetAgendaTwoReference() const;
    // XP2 declaration 0x2292980
    void SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference);
    // XP2 declaration 0x231bec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AgendaOne;  // offset 0x18
    String::Basic m_AgendaTwo;  // offset 0x20
    const GameCore::Definition::Agenda * m_AgendaOneReference;  // offset 0x28
    const GameCore::Definition::Agenda * m_AgendaTwoReference;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder
namespace GameCore::Definition {
class ExclusiveAgendaAgendaOneReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292900
    static const char * GetPropertySql();
    // XP2 declaration 0x2292940
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder
namespace GameCore::Definition {
class ExclusiveAgendaAgendaTwoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292960
    static const char * GetPropertySql();
    // XP2 declaration 0x2292970
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExclusiveAgendaCollectionBuilder
namespace GameCore::Definition {
class ExclusiveAgendaCollectionBuilder {
public:
    // XP2 declaration 0x21f8660
    static GameCore::Definition::ExclusiveAgenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8710
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
