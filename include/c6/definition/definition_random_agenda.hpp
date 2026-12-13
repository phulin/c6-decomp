#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomAgenda : public IProperties {
public:
    const Agenda* m_AgendaReference{};

    // Linux XP2 RVA 0x29fbc80
    [[nodiscard]] const Agenda* GetAgendaReference() const { return m_AgendaReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};
    std::int32_t m_GameLimit{};

    // Linux XP2 RVA 0x29fbbe0
    [[nodiscard]] std::uint32_t GetAgendaTypeHash() const { return m_AgendaTypeHash; }
    // Linux XP2 RVA 0x29fbce0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x29fbb60
    [[nodiscard]] std::int32_t GetGameLimit() const { return m_GameLimit; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda
    // XP2 declaration 0x2244340
    RandomAgenda();
    // XP2 declaration 0x227f0f0
    // XP2 declaration 0x227f120
    virtual ~RandomAgenda();  // virtual slot 0
    // No separate body
    RandomAgenda(const GameCore::Definition::RandomAgenda &);
    // No separate body
    RandomAgenda(GameCore::Definition::RandomAgenda &&);
    // No separate body
    GameCore::Definition::RandomAgenda & operator=(const GameCore::Definition::RandomAgenda &);
    // No separate body
    GameCore::Definition::RandomAgenda & operator=(GameCore::Definition::RandomAgenda &&);
    // XP2 declaration 0x2282650
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244390
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22f6170
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f66a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d8b0
    const char * GetTypeName() const;
    // No separate body
    const char * GetAgendaType() const;
    // XP2 declaration 0x2207d80
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x22443a0
    void SetGameLimit(int32 gameLimit);
    // XP2 declaration 0x229bee0
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    // No separate body
    const GameCore::Definition::LeaderReferenceCollection & GetLeaderCollection() const;
    // XP2 declaration 0x229c170
    void SetLeaderCollection(GameCore::Definition::LeaderReferenceCollection && leaderCollection);
    // XP2 declaration 0x231d880
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_AgendaType;  // offset 0x20
    GameCore::Definition::LeaderReferenceCollection m_LeaderCollection;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder
namespace GameCore::Definition {
class RandomAgendaAgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bea0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bed0
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaCollectionBuilder
namespace GameCore::Definition {
class RandomAgendaCollectionBuilder {
public:
    // XP2 declaration 0x2207dc0
    static GameCore::Definition::RandomAgenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207e80
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomAgendaLeaderCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> > {
public:
    // XP2 declaration 0x229bef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bf30
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, GameCore::Definition::LeaderReferenceCollection && leaderCollection);
};
}
#endif // XP2 scaffold
