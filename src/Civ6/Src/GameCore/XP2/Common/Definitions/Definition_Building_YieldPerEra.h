#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Building_YieldPerEra final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_YieldType;
public:
    // XP2 declaration 0x2228330
    Building_YieldPerEra() = default;
    // XP2 declaration 0x2279820
    // XP2 declaration 0x2279850
    Building_YieldPerEra(const GameCore::Definition::Building_YieldPerEra &);
    Building_YieldPerEra(GameCore::Definition::Building_YieldPerEra &&);
    GameCore::Definition::Building_YieldPerEra & operator=(const GameCore::Definition::Building_YieldPerEra &);
    GameCore::Definition::Building_YieldPerEra & operator=(GameCore::Definition::Building_YieldPerEra &&);
    // XP2 declaration 0x2287130
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2228390
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3a20
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x289c3a0
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21eea60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x289c3c0
    int32 GetYieldChange() const;
    // XP2 declaration 0x22283a0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x289c3b0
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21eeaa0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x231b110
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_YieldPerEra; }

namespace GameCore::Definition {

class Building_YieldPerEraCollectionBuilder {
public:
    // XP2 declaration 0x21eeae0
    static GameCore::Definition::Building_YieldPerEra * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eeba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eebb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Building_YieldPerEra::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_YieldPerEra::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Building_YieldPerEra::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_YieldPerEra::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Building_YieldPerEra::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::Building_YieldPerEra::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
inline int32 GameCore::Definition::Building_YieldPerEra::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {
inline void Building_YieldPerEra::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
