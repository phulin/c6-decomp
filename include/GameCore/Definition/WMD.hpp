#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class WMD : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20df540
    int32_t GetBlastRadius() const;
    // XP2 declaration 0x20e3270
    const char * GetTypeName() const;
    // XP2 declaration 0x20e3280
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x221f370
    void SetName(const char * name);
    // XP2 declaration 0x221f390
    void SetWeaponType(const char * weaponType);
    // XP2 declaration 0x22778d0
    WMD();
    // XP2 declaration 0x2277930
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277940
    void SetIsAffectBuildings(bool affectBuildings);
    // XP2 declaration 0x2277950
    void SetIsAffectImprovements(bool affectImprovements);
    // XP2 declaration 0x2277960
    void SetIsAffectPopulation(bool affectPopulation);
    // XP2 declaration 0x2277970
    void SetIsAffectResources(bool affectResources);
    // XP2 declaration 0x2277980
    void SetIsAffectRoutes(bool affectRoutes);
    // XP2 declaration 0x2277990
    void SetIsAffectUnits(bool affectUnits);
    // XP2 declaration 0x22779a0
    void SetBlastRadius(int32_t blastRadius);
    // XP2 declaration 0x22779b0
    void SetFalloutDuration(int32_t falloutDuration);
    // XP2 declaration 0x22779c0
    void SetICBMStrikeRange(int32_t iCBMStrikeRange);
    // XP2 declaration 0x22779d0
    void SetMaintenance(int32_t maintenance);
    // XP2 declaration 0x2281da0
    // XP2 declaration 0x2281dd0
    virtual ~WMD();
    // XP2 declaration 0x2319960
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2319e90
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231f440
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x281fc30
    int32_t GetICBMStrikeRange() const;
    // XP2 declaration 0x28e0de0
    bool IsAffectPopulation() const;
    // XP2 declaration 0x28e0df0
    bool IsAffectBuildings() const;
    // XP2 declaration 0x28e0e00
    bool IsAffectImprovements() const;
    // XP2 declaration 0x28e0e10
    bool IsAffectRoutes() const;
    // XP2 declaration 0x28e0e20
    bool IsAffectUnits() const;
    // XP2 declaration 0x28e0e90
    int32_t GetFalloutDuration() const;
    // XP2 declaration 0x295c090
    const char * GetName() const;
    // XP2 declaration 0x2b9cdd0
    int32_t GetMaintenance() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_WeaponTypeHash;  // 0x18
    std::int32_t m_BlastRadius;  // 0x1c
    std::int32_t m_FalloutDuration;  // 0x20
    std::int32_t m_ICBMStrikeRange;  // 0x24
    std::int32_t m_Maintenance;  // 0x28
    std::string m_Name;  // 0x30
    std::string m_WeaponType;  // 0x38
    bool m_AffectBuildings;  // 0x40
    bool m_AffectImprovements;  // 0x40
    bool m_AffectPopulation;  // 0x40
    bool m_AffectResources;  // 0x40
    bool m_AffectRoutes;  // 0x40
    bool m_AffectUnits;  // 0x40
};

} // namespace GameCore::Definition
