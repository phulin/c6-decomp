#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Adjacent_AppealYieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e7d50
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21e7d90
    void SetDescription(const char * description);
    // XP2 declaration 0x21e7db0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21e7dd0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22205b0
    Adjacent_AppealYieldChange();
    // XP2 declaration 0x2220640
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2220650
    void SetMaximumValue(int32_t maximumValue);
    // XP2 declaration 0x2220660
    void SetMinimumValue(int32_t minimumValue);
    // XP2 declaration 0x2220670
    void SetIsUnimproved(bool unimproved);
    // XP2 declaration 0x2220680
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x22780f0
    // XP2 declaration 0x2278130
    virtual ~Adjacent_AppealYieldChange();
    // XP2 declaration 0x2282240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2282260
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22a6b10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231a980
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    int32_t m_MaximumValue;  // 0x1c
    int32_t m_MinimumValue;  // 0x20
    int32_t m_YieldChange;  // 0x24
    String::Basic m_BuildingType;  // 0x28
    String::Basic m_Description;  // 0x30
    String::Basic m_DistrictType;  // 0x38
    String::Basic m_YieldType;  // 0x40
    bool m_Unimproved;  // 0x48
    const GameCore::Definition::Yield * m_YieldReference;  // 0x50
};

} // namespace xp2::GameCore::Definition
