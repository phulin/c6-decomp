#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class MajorStartingUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DistrictHash;
    int32 m_Quantity;
    float m_DifficultyDelta;
    ::String::Basic m_District;
    ::String::Basic m_Era;
    ::String::Basic m_Unit;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinDifficulty;
    bool m_AiOnly : 1;
    bool m_NotStartTile : 1;
    bool m_OnDistrictCreated : 1;
    const GameCore::Definition::Difficulty * m_DifficultyReference;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x223e210
    MajorStartingUnit() = default;
    // XP2 declaration 0x227dd30
    // XP2 declaration 0x227dd70
    MajorStartingUnit(const GameCore::Definition::MajorStartingUnit &);
    MajorStartingUnit(GameCore::Definition::MajorStartingUnit &&);
    GameCore::Definition::MajorStartingUnit & operator=(const GameCore::Definition::MajorStartingUnit &);
    GameCore::Definition::MajorStartingUnit & operator=(GameCore::Definition::MajorStartingUnit &&);
    // XP2 declaration 0x2291390
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223e2a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e3dd0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2b2c310
    bool IsAiOnly() const;
    // XP2 declaration 0x223e2b0
    void SetIsAiOnly(bool aiOnly);
    // XP2 declaration 0x2b2c350
    float GetDifficultyDelta() const;
    // XP2 declaration 0x223e2c0
    void SetDifficultyDelta(float difficultyDelta);
    const char * GetDistrict() const;
    // XP2 declaration 0x2b2c370
    uint32 GetDistrictHash() const;
    // XP2 declaration 0x2201b90
    void SetDistrict(const char * district);
    const char * GetEra() const;
    // XP2 declaration 0x2201bd0
    void SetEra(const char * era);
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x2201bf0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2b2c380
    bool IsNotStartTile() const;
    // XP2 declaration 0x223e2d0
    void SetIsNotStartTile(bool notStartTile);
    // XP2 declaration 0x2b2c360
    bool IsOnDistrictCreated() const;
    // XP2 declaration 0x223e2e0
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    // XP2 declaration 0x2b2c330
    int32 GetQuantity() const;
    // XP2 declaration 0x223e2f0
    void SetQuantity(int32 quantity);
    const char * GetUnit() const;
    // XP2 declaration 0x2201c50
    void SetUnit(const char * unit);
    // XP2 declaration 0x2b2c340
    const GameCore::Definition::Difficulty * GetDifficultyReference() const;
    // XP2 declaration 0x2299810
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2299840
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c320
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2299870
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231cdc0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MajorStartingUnit; }

namespace GameCore::Definition {

class MajorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x2201c70
    static GameCore::Definition::MajorStartingUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201e10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::MajorStartingUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MajorStartingUnit::SetIsAiOnly(bool aiOnly) {
    this->m_AiOnly = aiOnly;
}
inline void GameCore::Definition::MajorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    this->m_DifficultyDelta = difficultyDelta;
}
inline void GameCore::Definition::MajorStartingUnit::SetIsNotStartTile(bool notStartTile) {
    this->m_NotStartTile = notStartTile;
}
inline void GameCore::Definition::MajorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    this->m_OnDistrictCreated = onDistrictCreated;
}
inline void GameCore::Definition::MajorStartingUnit::SetQuantity(int32 quantity) {
    this->m_Quantity = quantity;
}
inline int32 GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::MajorStartingUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::MajorStartingUnit::IsAiOnly() const {
    return m_AiOnly;
}
inline int32 GameCore::Definition::MajorStartingUnit::GetQuantity() const {
    return m_Quantity;
}
inline float GameCore::Definition::MajorStartingUnit::GetDifficultyDelta() const {
    return m_DifficultyDelta;
}
inline bool GameCore::Definition::MajorStartingUnit::IsOnDistrictCreated() const {
    return m_OnDistrictCreated;
}
inline uint32 GameCore::Definition::MajorStartingUnit::GetDistrictHash() const {
    return m_DistrictHash;
}
inline bool GameCore::Definition::MajorStartingUnit::IsNotStartTile() const {
    return m_NotStartTile;
}

namespace GameCore::Definition {
inline void MajorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void MajorStartingUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * MajorStartingUnit::GetUnitReference() const { return m_UnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Difficulty * MajorStartingUnit::GetDifficultyReference() const { return m_DifficultyReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2201e20
void ResolveReferences_MajorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & majorStartingUnit, const GameCore::Definition::DifficultyCollection & difficultyDefinitions);
// XP2 declaration 0x2201e30
void ResolveReferences_MajorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & majorStartingUnit, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x2201e40
void ResolveReferences_MajorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & majorStartingUnit, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
