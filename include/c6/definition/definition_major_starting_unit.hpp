#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class MajorStartingUnit : public IProperties {
public:
    std::uint32_t m_DistrictHash{};
    std::int32_t m_Quantity{};

    // Linux XP2 RVA 0x2b2c370
    [[nodiscard]] std::uint32_t GetDistrictHash() const { return m_DistrictHash; }
    // Linux XP2 RVA 0x2b2c330
    [[nodiscard]] std::int32_t GetQuantity() const { return m_Quantity; }

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnit
    // XP2 declaration 0x223e210
    MajorStartingUnit();
    // XP2 declaration 0x227dd30
    // XP2 declaration 0x227dd70
    virtual ~MajorStartingUnit();  // virtual slot 0
    // No separate body
    MajorStartingUnit(const GameCore::Definition::MajorStartingUnit &);
    // No separate body
    MajorStartingUnit(GameCore::Definition::MajorStartingUnit &&);
    // No separate body
    GameCore::Definition::MajorStartingUnit & operator=(const GameCore::Definition::MajorStartingUnit &);
    // No separate body
    GameCore::Definition::MajorStartingUnit & operator=(GameCore::Definition::MajorStartingUnit &&);
    // XP2 declaration 0x2291390
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e2a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e3dd0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2b2c310  stock definition
    bool IsAiOnly() const;
    // XP2 declaration 0x223e2b0
    void SetIsAiOnly(bool aiOnly);
    // XP2 declaration 0x2b2c350  stock definition
    float GetDifficultyDelta() const;
    // XP2 declaration 0x223e2c0
    void SetDifficultyDelta(float difficultyDelta);
    // No separate body
    const char * GetDistrict() const;
    // XP2 declaration 0x2201b90
    void SetDistrict(const char * district);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x2201bd0
    void SetEra(const char * era);
    // No separate body
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x2201bf0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2b2c380  stock definition
    bool IsNotStartTile() const;
    // XP2 declaration 0x223e2d0
    void SetIsNotStartTile(bool notStartTile);
    // XP2 declaration 0x2b2c360  stock definition
    bool IsOnDistrictCreated() const;
    // XP2 declaration 0x223e2e0
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x223e2f0
    void SetQuantity(int32 quantity);
    // No separate body
    const char * GetUnit() const;
    // XP2 declaration 0x2201c50
    void SetUnit(const char * unit);
    // XP2 declaration 0x2b2c340  stock definition
    const GameCore::Definition::Difficulty * GetDifficultyReference() const;
    // XP2 declaration 0x2299810
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2299840
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c320  stock definition
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2299870
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231cdc0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    float m_DifficultyDelta;  // offset 0x20
    String::Basic m_District;  // offset 0x28
    String::Basic m_Era;  // offset 0x30
    String::Basic m_Unit;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinDifficulty;  // offset 0x40
    bool m_AiOnly : 1;  // offset 0x50
    bool m_NotStartTile : 1;  // offset 0x50
    bool m_OnDistrictCreated : 1;  // offset 0x50
    const GameCore::Definition::Difficulty * m_DifficultyReference;  // offset 0x58
    const GameCore::Definition::Era * m_EraReference;  // offset 0x60
    const GameCore::Definition::Unit * m_UnitReference;  // offset 0x68
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitCollectionBuilder
namespace GameCore::Definition {
class MajorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x2201c70
    static GameCore::Definition::MajorStartingUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201e10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class MajorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22997d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299800
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder
namespace GameCore::Definition {
class MajorStartingUnitEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299820
    static const char * GetPropertySql();
    // XP2 declaration 0x2299830
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder
namespace GameCore::Definition {
class MajorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299850
    static const char * GetPropertySql();
    // XP2 declaration 0x2299860
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold
