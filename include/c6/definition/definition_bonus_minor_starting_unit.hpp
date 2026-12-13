#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BonusMinorStartingUnit : public IProperties {
public:
    std::uint32_t m_DistrictHash{};
    std::int32_t m_Quantity{};

    // Linux XP2 RVA 0x2b2c440
    [[nodiscard]] std::uint32_t GetDistrictHash() const { return m_DistrictHash; }
    // Linux XP2 RVA 0x2b2c400
    [[nodiscard]] std::int32_t GetQuantity() const { return m_Quantity; }

#if 0 // XP2 scaffold
// GameCore::Definition::BonusMinorStartingUnit
    // XP2 declaration 0x2223150
    BonusMinorStartingUnit();
    // XP2 declaration 0x2278c70
    // XP2 declaration 0x2278cb0
    virtual ~BonusMinorStartingUnit();  // virtual slot 0
    // No separate body
    BonusMinorStartingUnit(const GameCore::Definition::BonusMinorStartingUnit &);
    // No separate body
    BonusMinorStartingUnit(GameCore::Definition::BonusMinorStartingUnit &&);
    // No separate body
    GameCore::Definition::BonusMinorStartingUnit & operator=(const GameCore::Definition::BonusMinorStartingUnit &);
    // No separate body
    GameCore::Definition::BonusMinorStartingUnit & operator=(GameCore::Definition::BonusMinorStartingUnit &&);
    // XP2 declaration 0x2284140
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22231e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22af8a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2b2c420  stock definition
    float GetDifficultyDelta() const;
    // XP2 declaration 0x22231f0
    void SetDifficultyDelta(float difficultyDelta);
    // No separate body
    const char * GetDistrict() const;
    // XP2 declaration 0x21eb310
    void SetDistrict(const char * district);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x21eb350
    void SetEra(const char * era);
    // No separate body
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x21eb370
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2b2c430  stock definition
    bool IsOnDistrictCreated() const;
    // XP2 declaration 0x2223200
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x2223210
    void SetQuantity(int32 quantity);
    // No separate body
    const char * GetUnit() const;
    // XP2 declaration 0x21eb3d0
    void SetUnit(const char * unit);
    // XP2 declaration 0x2b2c410  stock definition
    const GameCore::Definition::Difficulty * GetDifficultyReference() const;
    // XP2 declaration 0x2284160
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x22841f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c3f0  stock definition
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2284220
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231af10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    float m_DifficultyDelta;  // offset 0x20
    String::Basic m_District;  // offset 0x28
    String::Basic m_Era;  // offset 0x30
    String::Basic m_Unit;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinDifficulty;  // offset 0x40
    bool m_OnDistrictCreated : 1;  // offset 0x50
    const GameCore::Definition::Difficulty * m_DifficultyReference;  // offset 0x58
    const GameCore::Definition::Era * m_EraReference;  // offset 0x60
    const GameCore::Definition::Unit * m_UnitReference;  // offset 0x68
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BonusMinorStartingUnitCollectionBuilder
namespace GameCore::Definition {
class BonusMinorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x21eb3f0
    static GameCore::Definition::BonusMinorStartingUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb550
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb560
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class BonusMinorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284110
    static const char * GetPropertySql();
    // XP2 declaration 0x2284150
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder
namespace GameCore::Definition {
class BonusMinorStartingUnitEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284170
    static const char * GetPropertySql();
    // XP2 declaration 0x22841d0
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder
namespace GameCore::Definition {
class BonusMinorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284200
    static const char * GetPropertySql();
    // XP2 declaration 0x2284210
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold
