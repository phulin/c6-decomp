#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class WMD final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_WeaponTypeHash;
    int32 m_BlastRadius;
    int32 m_FalloutDuration;
    int32 m_ICBMStrikeRange;
    int32 m_Maintenance;
    ::String::Basic m_Name;
    ::String::Basic m_WeaponType;
    bool m_AffectBuildings : 1;
    bool m_AffectImprovements : 1;
    bool m_AffectPopulation : 1;
    bool m_AffectResources : 1;
    bool m_AffectRoutes : 1;
    bool m_AffectUnits : 1;
public:
    // XP2 declaration 0x22778d0
    WMD() = default;
    // XP2 declaration 0x2281da0
    // XP2 declaration 0x2281dd0
    WMD(const GameCore::Definition::WMD &);
    WMD(GameCore::Definition::WMD &&);
    GameCore::Definition::WMD & operator=(const GameCore::Definition::WMD &);
    GameCore::Definition::WMD & operator=(GameCore::Definition::WMD &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277930
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e3280
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2319960
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2319e90
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e3270
    const char * GetTypeName() const;
    // XP2 declaration 0x28e0df0
    bool IsAffectBuildings() const;
    // XP2 declaration 0x2277940
    void SetIsAffectBuildings(bool affectBuildings);
    // XP2 declaration 0x28e0e00
    bool IsAffectImprovements() const;
    // XP2 declaration 0x2277950
    void SetIsAffectImprovements(bool affectImprovements);
    // XP2 declaration 0x28e0de0
    bool IsAffectPopulation() const;
    // XP2 declaration 0x2277960
    void SetIsAffectPopulation(bool affectPopulation);
    bool IsAffectResources() const;
    // XP2 declaration 0x2277970
    void SetIsAffectResources(bool affectResources);
    // XP2 declaration 0x28e0e10
    bool IsAffectRoutes() const;
    // XP2 declaration 0x2277980
    void SetIsAffectRoutes(bool affectRoutes);
    // XP2 declaration 0x28e0e20
    bool IsAffectUnits() const;
    // XP2 declaration 0x2277990
    void SetIsAffectUnits(bool affectUnits);
    // XP2 declaration 0x20df540
    int32 GetBlastRadius() const;
    // XP2 declaration 0x22779a0
    void SetBlastRadius(int32 blastRadius);
    // XP2 declaration 0x28e0e90
    int32 GetFalloutDuration() const;
    // XP2 declaration 0x22779b0
    void SetFalloutDuration(int32 falloutDuration);
    // XP2 declaration 0x281fc30
    int32 GetICBMStrikeRange() const;
    // XP2 declaration 0x22779c0
    void SetICBMStrikeRange(int32 iCBMStrikeRange);
    // XP2 declaration 0x2b9cdd0
    int32 GetMaintenance() const;
    // XP2 declaration 0x22779d0
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x295c090
    const char * GetName() const;
    // XP2 declaration 0x221f370
    void SetName(const char * name);
    const char * GetWeaponType() const;
    uint32 GetWeaponTypeHash() const;
    // XP2 declaration 0x221f390
    void SetWeaponType(const char * weaponType);
    // XP2 declaration 0x231f440
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class WMD; }

namespace GameCore::Definition {

class WMDCollectionBuilder {
public:
    // XP2 declaration 0x221f3d0
    static GameCore::Definition::WMD * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f590
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f5a0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20e3280
inline uint32 WMD::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2b9cdd0
inline int32 WMD::GetMaintenance() const {
    return m_Maintenance;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x28e0de0
inline bool GameCore::Definition::WMD::IsAffectPopulation() const {
    return m_AffectPopulation;
}

// Linux XP2 RVA 0x28e0df0
inline bool GameCore::Definition::WMD::IsAffectBuildings() const {
    return m_AffectBuildings;
}

// Linux XP2 RVA 0x28e0e00
inline bool GameCore::Definition::WMD::IsAffectImprovements() const {
    return m_AffectImprovements;
}

// Linux XP2 RVA 0x28e0e10
inline bool GameCore::Definition::WMD::IsAffectRoutes() const {
    return m_AffectRoutes;
}

// Linux XP2 RVA 0x28e0e20
inline bool GameCore::Definition::WMD::IsAffectUnits() const {
    return m_AffectUnits;
}

// Linux XP2 RVA 0x28e0e90
inline int32 GameCore::Definition::WMD::GetFalloutDuration() const {
    return m_FalloutDuration;
}

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::WMD::GetBlastRadius() const {
    return m_BlastRadius;
}
inline void GameCore::Definition::WMD::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::WMD::SetIsAffectBuildings(bool affectBuildings) {
    this->m_AffectBuildings = affectBuildings;
}
inline void GameCore::Definition::WMD::SetIsAffectImprovements(bool affectImprovements) {
    this->m_AffectImprovements = affectImprovements;
}
inline void GameCore::Definition::WMD::SetIsAffectPopulation(bool affectPopulation) {
    this->m_AffectPopulation = affectPopulation;
}
inline void GameCore::Definition::WMD::SetIsAffectResources(bool affectResources) {
    this->m_AffectResources = affectResources;
}
inline void GameCore::Definition::WMD::SetIsAffectRoutes(bool affectRoutes) {
    this->m_AffectRoutes = affectRoutes;
}
inline void GameCore::Definition::WMD::SetIsAffectUnits(bool affectUnits) {
    this->m_AffectUnits = affectUnits;
}
inline void GameCore::Definition::WMD::SetBlastRadius(int32 blastRadius) {
    this->m_BlastRadius = blastRadius;
}
inline void GameCore::Definition::WMD::SetFalloutDuration(int32 falloutDuration) {
    this->m_FalloutDuration = falloutDuration;
}
inline void GameCore::Definition::WMD::SetICBMStrikeRange(int32 iCBMStrikeRange) {
    this->m_ICBMStrikeRange = iCBMStrikeRange;
}
inline void GameCore::Definition::WMD::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}
inline void GameCore::Definition::WMD::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::WMD::GetTypeHash() const {
    return m_WeaponTypeHash;
}
inline int32 GameCore::Definition::WMD::GetICBMStrikeRange() const {
    return m_ICBMStrikeRange;
}
namespace GameCore::Definition {
inline const char * WMD::GetTypeName() const {
    return m_WeaponType.c_str();
}
}

namespace GameCore::Definition {
inline void WMD::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * WMD::GetName() const {
    return m_Name.c_str();
}
}
