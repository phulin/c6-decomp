#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomAgendaForCivic : public IProperties {
public:
    std::int32_t m_NumAgendas{};

    // Linux XP2 RVA 0x2b02770
    [[nodiscard]] std::int32_t GetNumAgendas() const { return m_NumAgendas; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivic
    // XP2 declaration 0x22446c0
    RandomAgendaForCivic();
    // XP2 declaration 0x227f220
    // XP2 declaration 0x227f260
    virtual ~RandomAgendaForCivic();  // virtual slot 0
    // No separate body
    RandomAgendaForCivic(const GameCore::Definition::RandomAgendaForCivic &);
    // No separate body
    RandomAgendaForCivic(GameCore::Definition::RandomAgendaForCivic &&);
    // No separate body
    GameCore::Definition::RandomAgendaForCivic & operator=(const GameCore::Definition::RandomAgendaForCivic &);
    // No separate body
    GameCore::Definition::RandomAgendaForCivic & operator=(GameCore::Definition::RandomAgendaForCivic &&);
    // XP2 declaration 0x229c240
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244730
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f77d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f7d00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d990
    const char * GetTypeName() const;
    // No separate body
    const char * GetCivicType() const;
    // No separate body
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x22080b0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x2244740
    void SetNumAgendas(int32 numAgendas);
    // No separate body
    const char * GetVisibilityType() const;
    // XP2 declaration 0x22080f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2b02780  stock definition
    const GameCore::Definition::AgendaTagReferenceCollection & GetAgendaTagCollection() const;
    // XP2 declaration 0x229c510
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x2b02760  stock definition
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x229c5d0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2b02790  stock definition
    const GameCore::Definition::Visibility * GetVisibilityReference() const;
    // XP2 declaration 0x229c660
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x231d960
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivicTypeHash;  // offset 0x18
    String::Basic m_CivicType;  // offset 0x20
    String::Basic m_VisibilityType;  // offset 0x28
    GameCore::Definition::AgendaTagReferenceCollection m_AgendaTagCollection;  // offset 0x30
    const GameCore::Definition::Civic * m_CivicReference;  // offset 0x48
    const GameCore::Definition::Visibility * m_VisibilityReference;  // offset 0x50
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomAgendaForCivicAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> > {
public:
    // XP2 declaration 0x229c210
    static const char * GetPropertySql();
    // XP2 declaration 0x229c2d0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder
namespace GameCore::Definition {
class RandomAgendaForCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c5c0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Civic * civicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicCollectionBuilder
namespace GameCore::Definition {
class RandomAgendaForCivicCollectionBuilder {
public:
    // XP2 declaration 0x2208110
    static GameCore::Definition::RandomAgendaForCivic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22081e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22081f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder
namespace GameCore::Definition {
class RandomAgendaForCivicVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c5e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c640
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Visibility * visibilityReference);
};
}
#endif // XP2 scaffold
