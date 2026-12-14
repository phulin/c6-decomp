#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20a12b0
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x21ee370
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee3b0
    void SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower);
    // XP2 declaration 0x2227980
    Building_XP2();
    // XP2 declaration 0x22279e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22279f0
    void SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding);
    // XP2 declaration 0x2227a00
    void SetIsBridge(bool bridge);
    // XP2 declaration 0x2227a10
    void SetIsCanalWonder(bool canalWonder);
    // XP2 declaration 0x2227a20
    void SetCostMultiplierPerSeaLevel(int32_t costMultiplierPerSeaLevel);
    // XP2 declaration 0x2227a30
    void SetCostMultiplierPerTile(int32_t costMultiplierPerTile);
    // XP2 declaration 0x2227a40
    void SetEntertainmentBonusWithPower(int32_t entertainmentBonusWithPower);
    // XP2 declaration 0x2227a50
    void SetIsNuclearReactor(bool nuclearReactor);
    // XP2 declaration 0x2227a60
    void SetIsPillage(bool pillage);
    // XP2 declaration 0x2227a70
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x2227a80
    void SetIsPreventsFloods(bool preventsFloods);
    // XP2 declaration 0x2227a90
    void SetRequiredPower(int32_t requiredPower);
    // XP2 declaration 0x22796d0
    // XP2 declaration 0x2279700
    virtual ~Building_XP2();
    // XP2 declaration 0x2287b70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287b90
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2287bc0
    void SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
    // XP2 declaration 0x22b2920
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b080
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b0b0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    int32_t m_CostMultiplierPerSeaLevel;  // 0x1c
    int32_t m_CostMultiplierPerTile;  // 0x20
    int32_t m_EntertainmentBonusWithPower;  // 0x24
    int32_t m_RequiredPower;  // 0x28
    String::Basic m_BuildingType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceTypeConvertedToPower;  // 0x38
    bool m_BlocksCoastalFlooding;  // 0x48
    bool m_Bridge;  // 0x48
    bool m_CanalWonder;  // 0x48
    bool m_NuclearReactor;  // 0x48
    bool m_Pillage;  // 0x48
    bool m_PreventsDrought;  // 0x48
    bool m_PreventsFloods;  // 0x48
    const GameCore::Definition::Building * m_BuildingReference;  // 0x50
    const GameCore::Definition::Resource * m_ResourceTypeConvertedToPowerReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
