#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Adjacent_AppealYieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    int32 m_MaximumValue;
    int32 m_MinimumValue;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_Description;
    ::String::Basic m_DistrictType;
    ::String::Basic m_YieldType;
    bool m_Unimproved : 1;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x22205b0
    Adjacent_AppealYieldChange() = default;
    // XP2 declaration 0x22780f0
    // XP2 declaration 0x2278130
    Adjacent_AppealYieldChange(const GameCore::Definition::Adjacent_AppealYieldChange &);
    Adjacent_AppealYieldChange(GameCore::Definition::Adjacent_AppealYieldChange &&);
    GameCore::Definition::Adjacent_AppealYieldChange & operator=(const GameCore::Definition::Adjacent_AppealYieldChange &);
    GameCore::Definition::Adjacent_AppealYieldChange & operator=(GameCore::Definition::Adjacent_AppealYieldChange &&);
    // XP2 declaration 0x2282240
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2220640
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a6b10
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x2bf6b30
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21e7d50
    void SetBuildingType(const char * buildingType);
    const char * GetDescription() const;
    // XP2 declaration 0x21e7d90
    void SetDescription(const char * description);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21e7db0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2bf6b50
    int32 GetMaximumValue() const;
    // XP2 declaration 0x2220650
    void SetMaximumValue(int32 maximumValue);
    // XP2 declaration 0x2bf6b40
    int32 GetMinimumValue() const;
    // XP2 declaration 0x2220660
    void SetMinimumValue(int32 minimumValue);
    // XP2 declaration 0x2bf6b20
    bool IsUnimproved() const;
    // XP2 declaration 0x2220670
    void SetIsUnimproved(bool unimproved);
    // XP2 declaration 0x2bf6b60
    int32 GetYieldChange() const;
    // XP2 declaration 0x2220680
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21e7dd0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2bf6b10
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2282260
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231a980
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Adjacent_AppealYieldChange; }

namespace GameCore::Definition {

class Adjacent_AppealYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e7df0
    static GameCore::Definition::Adjacent_AppealYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e7f50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e7f60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetMaximumValue(int32 maximumValue) {
    this->m_MaximumValue = maximumValue;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetMinimumValue(int32 minimumValue) {
    this->m_MinimumValue = minimumValue;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetIsUnimproved(bool unimproved) {
    this->m_Unimproved = unimproved;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Adjacent_AppealYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Adjacent_AppealYieldChange::IsUnimproved() const {
    return m_Unimproved;
}
inline uint32 GameCore::Definition::Adjacent_AppealYieldChange::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetMinimumValue() const {
    return m_MinimumValue;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetMaximumValue() const {
    return m_MaximumValue;
}
inline int32 GameCore::Definition::Adjacent_AppealYieldChange::GetYieldChange() const {
    return m_YieldChange;
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetBuildingType(const char * buildingType) {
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
inline void Adjacent_AppealYieldChange::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Adjacent_AppealYieldChange::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
}
