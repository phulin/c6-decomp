#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Adjacent_AppealYieldChange();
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
