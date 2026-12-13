#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomAgendaInEra : public IProperties {
public:
    std::int32_t m_NumAgendas{};

    // Linux XP2 RVA 0x29fba20
    [[nodiscard]] std::int32_t GetNumAgendas() const { return m_NumAgendas; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEra
    // XP2 declaration 0x2244a80
    RandomAgendaInEra();
    // XP2 declaration 0x227f2b0
    // XP2 declaration 0x227f2f0
    virtual ~RandomAgendaInEra();  // virtual slot 0
    // No separate body
    RandomAgendaInEra(const GameCore::Definition::RandomAgendaInEra &);
    // No separate body
    RandomAgendaInEra(GameCore::Definition::RandomAgendaInEra &&);
    // No separate body
    GameCore::Definition::RandomAgendaInEra & operator=(const GameCore::Definition::RandomAgendaInEra &);
    // No separate body
    GameCore::Definition::RandomAgendaInEra & operator=(GameCore::Definition::RandomAgendaInEra &&);
    // XP2 declaration 0x229c6a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244af0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f8000
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f8530
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d9d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetEraType() const;
    // No separate body
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x2208230
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2244b00
    void SetNumAgendas(int32 numAgendas);
    // No separate body
    const char * GetVisibilityType() const;
    // XP2 declaration 0x2208270
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x29fba30  stock definition
    const GameCore::Definition::AgendaTagReferenceCollection & GetAgendaTagCollection() const;
    // XP2 declaration 0x229c6c0
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x29fba10  stock definition
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x229c6f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x29fba40  stock definition
    const GameCore::Definition::Visibility * GetVisibilityReference() const;
    // XP2 declaration 0x229c720
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x231d9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_EraTypeHash;  // offset 0x18
    String::Basic m_EraType;  // offset 0x20
    String::Basic m_VisibilityType;  // offset 0x28
    GameCore::Definition::AgendaTagReferenceCollection m_AgendaTagCollection;  // offset 0x30
    const GameCore::Definition::Era * m_EraReference;  // offset 0x48
    const GameCore::Definition::Visibility * m_VisibilityReference;  // offset 0x50
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomAgendaInEraAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> > {
public:
    // XP2 declaration 0x229c670
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6b0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraCollectionBuilder
namespace GameCore::Definition {
class RandomAgendaInEraCollectionBuilder {
public:
    // XP2 declaration 0x2208290
    static GameCore::Definition::RandomAgendaInEra * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208360
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208370
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder
namespace GameCore::Definition {
class RandomAgendaInEraEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c6d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6e0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder
namespace GameCore::Definition {
class RandomAgendaInEraVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c700
    static const char * GetPropertySql();
    // XP2 declaration 0x229c710
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference);
};
}
#endif // XP2 scaffold
