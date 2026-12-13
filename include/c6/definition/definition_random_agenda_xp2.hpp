#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomAgenda_XP2 : public IProperties {
public:
    bool m_RequiresReligion{};

    // Linux XP2 RVA 0x29fbbf0
    [[nodiscard]] bool IsRequiresReligion() const { return m_RequiresReligion; }

    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x22f6ed0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2
    // XP2 declaration 0x2244e40
    RandomAgenda_XP2();
    // XP2 declaration 0x227f310
    // XP2 declaration 0x227f350
    virtual ~RandomAgenda_XP2();  // virtual slot 0
    // No separate body
    RandomAgenda_XP2(const GameCore::Definition::RandomAgenda_XP2 &);
    // No separate body
    RandomAgenda_XP2(GameCore::Definition::RandomAgenda_XP2 &&);
    // No separate body
    GameCore::Definition::RandomAgenda_XP2 & operator=(const GameCore::Definition::RandomAgenda_XP2 &);
    // No separate body
    GameCore::Definition::RandomAgenda_XP2 & operator=(GameCore::Definition::RandomAgenda_XP2 &&);
    // XP2 declaration 0x229c760
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244eb0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f69a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d8f0
    const char * GetTypeName() const;
    // No separate body
    const char * GetAgendaTag() const;
    // XP2 declaration 0x22083b0
    void SetAgendaTag(const char * agendaTag);
    // No separate body
    const char * GetAgendaType() const;
    // No separate body
    uint32 GetAgendaTypeHash() const;
    // XP2 declaration 0x22083d0
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244ec0
    void SetIsRequiresReligion(bool requiresReligion);
    // No separate body
    const GameCore::Definition::Agenda * GetAgendaReference() const;
    // XP2 declaration 0x229c780
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    // No separate body
    const GameCore::Definition::RandomAgendaReferenceCollection & GetRandomAgendaCollection() const;
    // XP2 declaration 0x229c7b0
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x231d8c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AgendaTag;  // offset 0x20
    String::Basic m_AgendaType;  // offset 0x28
    const GameCore::Definition::Agenda * m_AgendaReference;  // offset 0x38
    GameCore::Definition::RandomAgendaReferenceCollection m_RandomAgendaCollection;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder
namespace GameCore::Definition {
class RandomAgenda_XP2AgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c730
    static const char * GetPropertySql();
    // XP2 declaration 0x229c770
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, const GameCore::Definition::Agenda * agendaReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2CollectionBuilder
namespace GameCore::Definition {
class RandomAgenda_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2208410
    static GameCore::Definition::RandomAgenda_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22084e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22084f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
public:
    // XP2 declaration 0x229c790
    static const char * GetPropertySql();
    // XP2 declaration 0x229c7a0
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};
}
#endif // XP2 scaffold
