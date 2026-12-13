#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class StartingGovernment : public IProperties {
public:
    bool m_Change{};
    const Government* m_GovernmentReference{};

    // Linux XP2 RVA 0x2b2c4a0
    [[nodiscard]] const Government* GetGovernmentReference() const { return m_GovernmentReference; }
    // Linux XP2 RVA 0x2b2c4b0
    [[nodiscard]] bool IsChange() const { return m_Change; }

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernment
    // XP2 declaration 0x226fce0
    StartingGovernment();
    // XP2 declaration 0x2280780
    // XP2 declaration 0x22807b0
    virtual ~StartingGovernment();  // virtual slot 0
    // No separate body
    StartingGovernment(const GameCore::Definition::StartingGovernment &);
    // No separate body
    StartingGovernment(GameCore::Definition::StartingGovernment &&);
    // No separate body
    GameCore::Definition::StartingGovernment & operator=(const GameCore::Definition::StartingGovernment &);
    // No separate body
    GameCore::Definition::StartingGovernment & operator=(GameCore::Definition::StartingGovernment &&);
    // XP2 declaration 0x2291e70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226fd40
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308230
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x226fd50
    void SetIsChange(bool change);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x2218aa0
    void SetEra(const char * era);
    // No separate body
    const char * GetGovernment() const;
    // XP2 declaration 0x2218ac0
    void SetGovernment(const char * government);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23212f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2321320
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x231e6e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Era;  // offset 0x18
    String::Basic m_Government;  // offset 0x20
    const GameCore::Definition::Era * m_EraReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernmentCollectionBuilder
namespace GameCore::Definition {
class StartingGovernmentCollectionBuilder {
public:
    // XP2 declaration 0x2218ae0
    static GameCore::Definition::StartingGovernment * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218ba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218bb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder
namespace GameCore::Definition {
class StartingGovernmentEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23212d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212e0
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder
namespace GameCore::Definition {
class StartingGovernmentGovernmentReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321300
    static const char * GetPropertySql();
    // XP2 declaration 0x2321310
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Government * governmentReference);
};
}
#endif // XP2 scaffold
