#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class UnitRetreat_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitRetreatTypeHash;
    uint32 m_UnitTypeHash;
    uint32 m_BuildingTypeHash;
    uint32 m_ImprovementTypeHash;
    ::String::Basic m_UnitRetreatType;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BuildingType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ImprovementType;
public:
    // XP2 declaration 0x2276ca0
    UnitRetreat_XP1() = default;
    // XP2 declaration 0x22819e0
    // XP2 declaration 0x2281a20
    UnitRetreat_XP1(const GameCore::Definition::UnitRetreat_XP1 &);
    UnitRetreat_XP1(GameCore::Definition::UnitRetreat_XP1 &&);
    GameCore::Definition::UnitRetreat_XP1 & operator=(const GameCore::Definition::UnitRetreat_XP1 &);
    GameCore::Definition::UnitRetreat_XP1 & operator=(GameCore::Definition::UnitRetreat_XP1 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276d30
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2316a60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x28e1360
    const char * GetBuildingType() const;
    // XP2 declaration 0x28e13b0
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x221df90
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x28e13c0
    const char * GetImprovementType() const;
    // XP2 declaration 0x28e1410
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x221e010
    void SetImprovementType(const char * improvementType);
    const char * GetUnitRetreatType() const;
    uint32 GetUnitRetreatTypeHash() const;
    // XP2 declaration 0x221e090
    void SetUnitRetreatType(const char * unitRetreatType);
    const char * GetUnitType() const;
    // XP2 declaration 0x28e05a0
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221e0d0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231f200
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitRetreat_XP1; }

namespace GameCore::Definition {

class UnitRetreat_XP1CollectionBuilder {
public:
    // XP2 declaration 0x221e110
    static GameCore::Definition::UnitRetreat_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e240
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x28e05a0
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

inline void GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitRetreat_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {
inline void UnitRetreat_XP1::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1::GetBuildingType() const { return m_BuildingType.IsValid() ? m_BuildingType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1::GetImprovementType() const { return m_ImprovementType.IsValid() ? m_ImprovementType.Get().c_str() : nullptr; }
}
