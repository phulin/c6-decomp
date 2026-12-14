#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BonusMinorStartingUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eb310
    void SetDistrict(const char * district);
    // XP2 declaration 0x21eb350
    void SetEra(const char * era);
    // XP2 declaration 0x21eb370
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x21eb3d0
    void SetUnit(const char * unit);
    // XP2 declaration 0x2223150
    BonusMinorStartingUnit();
    // XP2 declaration 0x22231e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22231f0
    void SetDifficultyDelta(float difficultyDelta);
    // XP2 declaration 0x2223200
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x2223210
    void SetQuantity(int32_t quantity);
    // XP2 declaration 0x2278c70
    // XP2 declaration 0x2278cb0
    virtual ~BonusMinorStartingUnit();
    // XP2 declaration 0x2284140
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2284160
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x22841f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2284220
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22af8a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231af10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DistrictHash;  // 0x18
    int32_t m_Quantity;  // 0x1c
    float m_DifficultyDelta;  // 0x20
    String::Basic m_District;  // 0x28
    String::Basic m_Era;  // 0x30
    String::Basic m_Unit;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinDifficulty;  // 0x40
    bool m_OnDistrictCreated;  // 0x50
    const GameCore::Definition::Difficulty * m_DifficultyReference;  // 0x58
    const GameCore::Definition::Era * m_EraReference;  // 0x60
    const GameCore::Definition::Unit * m_UnitReference;  // 0x68
};

} // namespace xp2::GameCore::Definition
