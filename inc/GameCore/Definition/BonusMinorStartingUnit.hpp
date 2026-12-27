#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DistrictHash;
    int32 m_Quantity;
    float m_DifficultyDelta;
    ::String::Basic m_District;
    ::String::Basic m_Era;
    ::String::Basic m_Unit;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinDifficulty;
    bool m_OnDistrictCreated : 1;
    const GameCore::Definition::Difficulty * m_DifficultyReference;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x2223150
    BonusMinorStartingUnit() = default;
    // XP2 declaration 0x2278c70
    // XP2 declaration 0x2278cb0
    virtual ~BonusMinorStartingUnit();
    BonusMinorStartingUnit(const GameCore::Definition::BonusMinorStartingUnit &);
    BonusMinorStartingUnit(GameCore::Definition::BonusMinorStartingUnit &&);
    GameCore::Definition::BonusMinorStartingUnit & operator=(const GameCore::Definition::BonusMinorStartingUnit &);
    GameCore::Definition::BonusMinorStartingUnit & operator=(GameCore::Definition::BonusMinorStartingUnit &&);
    // XP2 declaration 0x2284140
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22231e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22af8a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2b2c420
    float GetDifficultyDelta() const;
    // XP2 declaration 0x22231f0
    void SetDifficultyDelta(float difficultyDelta);
    const char * GetDistrict() const;
    // XP2 declaration 0x2b2c440
    uint32 GetDistrictHash() const;
    // XP2 declaration 0x21eb310
    void SetDistrict(const char * district);
    const char * GetEra() const;
    // XP2 declaration 0x21eb350
    void SetEra(const char * era);
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x21eb370
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2b2c430
    bool IsOnDistrictCreated() const;
    // XP2 declaration 0x2223200
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x2b2c400
    int32 GetQuantity() const;
    // XP2 declaration 0x2223210
    void SetQuantity(int32 quantity);
    const char * GetUnit() const;
    // XP2 declaration 0x21eb3d0
    void SetUnit(const char * unit);
    // XP2 declaration 0x2b2c410
    const GameCore::Definition::Difficulty * GetDifficultyReference() const;
    // XP2 declaration 0x2284160
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x22841f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c3f0
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2284220
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231af10
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
