#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class WMD : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2277930
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x20e3280
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2319960
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2319e90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_WeaponTypeHash; }
    // Linux XP2 RVA 0x28e0df0
    [[nodiscard]] bool IsAffectBuildings() const { return m_AffectBuildings; }
    // Linux XP2 RVA 0x2277940
    void SetIsAffectBuildings(bool affectBuildings) { m_AffectBuildings = affectBuildings; }
    // Linux XP2 RVA 0x28e0e00
    [[nodiscard]] bool IsAffectImprovements() const { return m_AffectImprovements; }
    // Linux XP2 RVA 0x2277950
    void SetIsAffectImprovements(bool affectImprovements) { m_AffectImprovements = affectImprovements; }
    // Linux XP2 RVA 0x28e0de0
    [[nodiscard]] bool IsAffectPopulation() const { return m_AffectPopulation; }
    // Linux XP2 RVA 0x2277960
    void SetIsAffectPopulation(bool affectPopulation) { m_AffectPopulation = affectPopulation; }
    // Linux XP2 RVA 0x2277970
    void SetIsAffectResources(bool affectResources) { m_AffectResources = affectResources; }
    // Linux XP2 RVA 0x28e0e10
    [[nodiscard]] bool IsAffectRoutes() const { return m_AffectRoutes; }
    // Linux XP2 RVA 0x2277980
    void SetIsAffectRoutes(bool affectRoutes) { m_AffectRoutes = affectRoutes; }
    // Linux XP2 RVA 0x28e0e20
    [[nodiscard]] bool IsAffectUnits() const { return m_AffectUnits; }
    // Linux XP2 RVA 0x2277990
    void SetIsAffectUnits(bool affectUnits) { m_AffectUnits = affectUnits; }
    // Linux XP2 RVA 0x20df540
    [[nodiscard]] std::int32_t GetBlastRadius() const { return m_BlastRadius; }
    // Linux XP2 RVA 0x22779a0
    void SetBlastRadius(std::int32_t blastRadius) { m_BlastRadius = blastRadius; }
    // Linux XP2 RVA 0x28e0e90
    [[nodiscard]] std::int32_t GetFalloutDuration() const { return m_FalloutDuration; }
    // Linux XP2 RVA 0x22779b0
    void SetFalloutDuration(std::int32_t falloutDuration) { m_FalloutDuration = falloutDuration; }
    // Linux XP2 RVA 0x281fc30
    [[nodiscard]] std::int32_t GetICBMStrikeRange() const { return m_ICBMStrikeRange; }
    // Linux XP2 RVA 0x22779c0
    void SetICBMStrikeRange(std::int32_t iCBMStrikeRange) { m_ICBMStrikeRange = iCBMStrikeRange; }
    // Linux XP2 RVA 0x2b9cdd0
    [[nodiscard]] std::int32_t GetMaintenance() const { return m_Maintenance; }
    // Linux XP2 RVA 0x22779d0
    void SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }

    // XP2 declaration 0x20e3270
    const char * GetTypeName() const;
    // XP2 declaration 0x221f370
    void SetName(const char * name);
    // XP2 declaration 0x221f390
    void SetWeaponType(const char * weaponType);
    WMD();
    virtual ~WMD();
    // XP2 declaration 0x231f440
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295c090
    const char * GetName() const;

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
