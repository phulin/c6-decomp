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

} // namespace GameCore::Definition
