#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldDistrictCopy : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ee8f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee910
    void SetNewYieldType(const char * newYieldType);
    // XP2 declaration 0x21ee930
    void SetOldYieldType(const char * oldYieldType);
    // XP2 declaration 0x2227fa0
    Building_YieldDistrictCopy();
    // XP2 declaration 0x2228020
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22797c0
    // XP2 declaration 0x2279800
    virtual ~Building_YieldDistrictCopy();
    // XP2 declaration 0x2286db0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287cc0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2287cf0
    void SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference);
    // XP2 declaration 0x2287d20
    void SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference);
    // XP2 declaration 0x22b3720
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_BuildingType;  // 0x18
    String::Basic m_NewYieldType;  // 0x20
    String::Basic m_OldYieldType;  // 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // 0x30
    const GameCore::Definition::Yield * m_NewYieldTypeReference;  // 0x38
    const GameCore::Definition::Yield * m_OldYieldTypeReference;  // 0x40
};

} // namespace xp2::GameCore::Definition
