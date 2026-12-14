#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class MajorStartingUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2201b90
    void SetDistrict(const char * district);
    // XP2 declaration 0x2201bd0
    void SetEra(const char * era);
    // XP2 declaration 0x2201bf0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2201c50
    void SetUnit(const char * unit);
    // XP2 declaration 0x223e210
    MajorStartingUnit();
    // XP2 declaration 0x223e2a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223e2b0
    void SetIsAiOnly(bool aiOnly);
    // XP2 declaration 0x223e2c0
    void SetDifficultyDelta(float difficultyDelta);
    // XP2 declaration 0x223e2d0
    void SetIsNotStartTile(bool notStartTile);
    // XP2 declaration 0x223e2e0
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x223e2f0
    void SetQuantity(int32_t quantity);
    // XP2 declaration 0x227dd30
    // XP2 declaration 0x227dd70
    virtual ~MajorStartingUnit();
    // XP2 declaration 0x2291390
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299810
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x2299840
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2299870
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22e3dd0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cdc0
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
    bool m_AiOnly;  // 0x50
    bool m_NotStartTile;  // 0x50
    bool m_OnDistrictCreated;  // 0x50
    const GameCore::Definition::Difficulty * m_DifficultyReference;  // 0x58
    const GameCore::Definition::Era * m_EraReference;  // 0x60
    const GameCore::Definition::Unit * m_UnitReference;  // 0x68
};

} // namespace xp2::GameCore::Definition
