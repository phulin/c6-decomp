#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Building_CitizenYieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2226f30
    Building_CitizenYieldChange() = default;
    // XP2 declaration 0x22794f0
    // XP2 declaration 0x2279520
    Building_CitizenYieldChange(const GameCore::Definition::Building_CitizenYieldChange &);
    Building_CitizenYieldChange(GameCore::Definition::Building_CitizenYieldChange &&);
    GameCore::Definition::Building_CitizenYieldChange & operator=(const GameCore::Definition::Building_CitizenYieldChange &);
    GameCore::Definition::Building_CitizenYieldChange & operator=(GameCore::Definition::Building_CitizenYieldChange &&);
    // XP2 declaration 0x2284700
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2226f90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b14d0
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21edb80
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2bf69a0
    int32 GetYieldChange() const;
    // XP2 declaration 0x2226fa0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf6990
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21edbc0
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x22875c0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b000
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_CitizenYieldChange; }

namespace GameCore::Definition {

class Building_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21edc00
    static GameCore::Definition::Building_CitizenYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edcc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edcd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2bf6990
inline uint32 GameCore::Definition::Building_CitizenYieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2bf69a0
inline int32 GameCore::Definition::Building_CitizenYieldChange::GetYieldChange() const {
    return m_YieldChange;
}

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Building_CitizenYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_CitizenYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Building_CitizenYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_CitizenYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
