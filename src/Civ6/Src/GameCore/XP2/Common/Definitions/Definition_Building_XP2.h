#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Building_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    int32 m_CostMultiplierPerSeaLevel;
    int32 m_CostMultiplierPerTile;
    int32 m_EntertainmentBonusWithPower;
    int32 m_RequiredPower;
    ::String::Basic m_BuildingType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceTypeConvertedToPower;
    bool m_BlocksCoastalFlooding : 1;
    bool m_Bridge : 1;
    bool m_CanalWonder : 1;
    bool m_NuclearReactor : 1;
    bool m_Pillage : 1;
    bool m_PreventsDrought : 1;
    bool m_PreventsFloods : 1;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Resource * m_ResourceTypeConvertedToPowerReference;
public:
    // XP2 declaration 0x2227980
    Building_XP2() = default;
    // XP2 declaration 0x22796d0
    // XP2 declaration 0x2279700
    Building_XP2(const GameCore::Definition::Building_XP2 &);
    Building_XP2(GameCore::Definition::Building_XP2 &&);
    GameCore::Definition::Building_XP2 & operator=(const GameCore::Definition::Building_XP2 &);
    GameCore::Definition::Building_XP2 & operator=(GameCore::Definition::Building_XP2 &&);
    // XP2 declaration 0x2287b70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22279e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b2920
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20a3030
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b0b0
    const char * GetTypeName() const;
    // XP2 declaration 0x21d5410
    bool IsBlocksCoastalFlooding() const;
    // XP2 declaration 0x22279f0
    void SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding);
    // XP2 declaration 0x28696c0
    bool IsBridge() const;
    // XP2 declaration 0x2227a00
    void SetIsBridge(bool bridge);
    const char * GetBuildingType() const;
    // XP2 declaration 0x277ebc0
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee370
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2a3e3f0
    bool IsCanalWonder() const;
    // XP2 declaration 0x2227a10
    void SetIsCanalWonder(bool canalWonder);
    // XP2 declaration 0x285f830
    int32 GetCostMultiplierPerSeaLevel() const;
    // XP2 declaration 0x2227a20
    void SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel);
    // XP2 declaration 0x285f820
    int32 GetCostMultiplierPerTile() const;
    // XP2 declaration 0x2227a30
    void SetCostMultiplierPerTile(int32 costMultiplierPerTile);
    // XP2 declaration 0x288c740
    int32 GetEntertainmentBonusWithPower() const;
    // XP2 declaration 0x2227a40
    void SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower);
    // XP2 declaration 0x242d240
    bool IsNuclearReactor() const;
    // XP2 declaration 0x2227a50
    void SetIsNuclearReactor(bool nuclearReactor);
    // XP2 declaration 0x28e1190
    bool IsPillage() const;
    // XP2 declaration 0x2227a60
    void SetIsPillage(bool pillage);
    bool IsPreventsDrought() const;
    // XP2 declaration 0x2227a70
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x2dea3d0
    bool IsPreventsFloods() const;
    // XP2 declaration 0x2227a80
    void SetIsPreventsFloods(bool preventsFloods);
    // XP2 declaration 0x21d5400
    int32 GetRequiredPower() const;
    // XP2 declaration 0x2227a90
    void SetRequiredPower(int32 requiredPower);
    const char * GetResourceTypeConvertedToPower() const;
    // XP2 declaration 0x21ee3b0
    void SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower);
    // XP2 declaration 0x20a12b0
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287b90
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x20a1270
    const GameCore::Definition::Resource * GetResourceTypeConvertedToPowerReference() const;
    // XP2 declaration 0x2287bc0
    void SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
    // XP2 declaration 0x231b080
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_XP2; }

namespace GameCore::Definition {

class Building_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee410
    static GameCore::Definition::Building_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee610
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee620
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x242d240
inline bool Building_XP2::IsNuclearReactor() const {
    return m_NuclearReactor;
}

// Linux XP2 RVA 0x277ebc0
inline uint32 Building_XP2::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x20a12b0
inline const Building * Building_XP2::GetBuildingReference() const {
    return m_BuildingReference;
}

// Linux XP2 RVA 0x20a1270
inline const Resource * Building_XP2::GetResourceTypeConvertedToPowerReference() const {
    return m_ResourceTypeConvertedToPowerReference;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void Building_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Building_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Building_XP2::GetTypeHash() const {
    return m_BuildingTypeHash;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsBlocksCoastalFlooding() const {
    return m_BlocksCoastalFlooding;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding) {
    m_BlocksCoastalFlooding = blocksCoastalFlooding;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsBridge() const {
    return m_Bridge;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsBridge(bool bridge) {
    m_Bridge = bridge;
}
}

namespace GameCore::Definition {
inline bool Building_XP2::IsCanalWonder() const {
    return m_CanalWonder;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsCanalWonder(bool canalWonder) {
    m_CanalWonder = canalWonder;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel) {
    m_CostMultiplierPerSeaLevel = costMultiplierPerSeaLevel;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetCostMultiplierPerTile(int32 costMultiplierPerTile) {
    m_CostMultiplierPerTile = costMultiplierPerTile;
}
}
namespace GameCore::Definition {
inline int32 Building_XP2::GetEntertainmentBonusWithPower() const {
    return m_EntertainmentBonusWithPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower) {
    m_EntertainmentBonusWithPower = entertainmentBonusWithPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsNuclearReactor(bool nuclearReactor) {
    m_NuclearReactor = nuclearReactor;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsPillage() const {
    return m_Pillage;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsPillage(bool pillage) {
    m_Pillage = pillage;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsPreventsDrought(bool preventsDrought) {
    m_PreventsDrought = preventsDrought;
}
}
namespace GameCore::Definition {
inline bool Building_XP2::IsPreventsFloods() const {
    return m_PreventsFloods;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetIsPreventsFloods(bool preventsFloods) {
    m_PreventsFloods = preventsFloods;
}
}
namespace GameCore::Definition {
inline int32 Building_XP2::GetRequiredPower() const {
    return m_RequiredPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetRequiredPower(int32 requiredPower) {
    m_RequiredPower = requiredPower;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetBuildingReference(const Building * buildingReference) {
    m_BuildingReference = buildingReference;
}
}
namespace GameCore::Definition {
inline void Building_XP2::SetResourceTypeConvertedToPowerReference(const Resource * resourceTypeConvertedToPowerReference) {
    m_ResourceTypeConvertedToPowerReference = resourceTypeConvertedToPowerReference;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x285f820
inline int32 Building_XP2::GetCostMultiplierPerTile() const {
    return m_CostMultiplierPerTile;
}

// Linux XP2 RVA 0x285f830
inline int32 Building_XP2::GetCostMultiplierPerSeaLevel() const {
    return m_CostMultiplierPerSeaLevel;
}

// Linux XP2 RVA 0x231b0b0
inline const char * Building_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ee630
void ResolveReferences_Building_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & building_XP2, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21ee640
void ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & building_XP2, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition
