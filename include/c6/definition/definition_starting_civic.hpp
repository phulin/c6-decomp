#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class StartingCivic : public IProperties {
public:
    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x2b2c4f0
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivic
    // XP2 declaration 0x226fa70
    StartingCivic();
    // XP2 declaration 0x2280730
    // XP2 declaration 0x2280760
    virtual ~StartingCivic();  // virtual slot 0
    // No separate body
    StartingCivic(const GameCore::Definition::StartingCivic &);
    // No separate body
    StartingCivic(GameCore::Definition::StartingCivic &&);
    // No separate body
    GameCore::Definition::StartingCivic & operator=(const GameCore::Definition::StartingCivic &);
    // No separate body
    GameCore::Definition::StartingCivic & operator=(GameCore::Definition::StartingCivic &&);
    // XP2 declaration 0x22892e0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226fad0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307f30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivic() const;
    // XP2 declaration 0x22189a0
    void SetCivic(const char * civic);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x22189c0
    void SetEra(const char * era);
    // XP2 declaration 0x2321290
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23212c0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e6b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Civic;  // offset 0x18
    String::Basic m_Era;  // offset 0x20
    const GameCore::Definition::Era * m_EraReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivicCivicReferencePropertyBuilder
namespace GameCore::Definition {
class StartingCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321270
    static const char * GetPropertySql();
    // XP2 declaration 0x2321280
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Civic * civicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivicCollectionBuilder
namespace GameCore::Definition {
class StartingCivicCollectionBuilder {
public:
    // XP2 declaration 0x22189e0
    static GameCore::Definition::StartingCivic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218a80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218a90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingCivicEraReferencePropertyBuilder
namespace GameCore::Definition {
class StartingCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23212a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212b0
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold
