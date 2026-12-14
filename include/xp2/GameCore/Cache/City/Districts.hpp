#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Districts {
public:
    // XP2 declaration 0x2715630
    Districts(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2715640
    ~Districts();
    // XP2 declaration 0x2715650
    void Initialize(const GameCore::City::Districts * pkCityDistricts, bool bInitailizeChildObjects);
    // XP2 declaration 0x2715690
    // DWARF: static void Fill(const GameCore::City::Districts * pkCityDistricts, GameCore::Cache::City::Districts::Values & kValues);
    static void Fill(const GameCore::City::Districts * pkCityDistricts, xp2::Type<"GameCore::Cache::City::Districts::Values"> & kValues);
    // XP2 declaration 0x27156d0
    void Uninitialize();
    // XP2 declaration 0x27156e0
    void Update(const GameCore::City::Districts * pkCityDistricts, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2715720
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27157e0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x2715800
    GameCore::Cache::District::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2715850
    bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;
    // XP2 declaration 0x2715940
    const GameCore::Cache::District::Instance * GetDistrict(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x27159b0
    int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const;
    // XP2 declaration 0x2715a20
    bool IsComplete(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const;
    // XP2 declaration 0x2715ac0
    const GameCore::Cache::District::Instance * GetDistrictAt(int plotid) const;
    // XP2 declaration 0x2715b70
    bool IsPillaged(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const;
    // XP2 declaration 0x2715c10
    bool IsContaminated(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2715c60
    int GetNumZonedDistrictsRequiringPopulation() const;
    // XP2 declaration 0x2715c70
    int GetNumAllowedDistrictsRequiringPopulation() const;
    // XP2 declaration 0x2715c80
    // DWARF: static void Check(const GameCore::City::Districts * pkCityDistricts, const GameCore::Cache::City::Districts::Values & kValues);
    static void Check(const GameCore::City::Districts * pkCityDistricts, const xp2::Type<"GameCore::Cache::City::Districts::Values"> & kValues);
    // XP2 declaration 0x277a700
    // DWARF: const GameCore::Cache::City::Districts::DistrictIDList & GetList() const;
    const xp2::Type<"GameCore::Cache::City::Districts::DistrictIDList"> & GetList() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::Districts::DistrictIDList"> m_kDistricts;  // 0x8
    xp2::Type<"GameCore::Cache::City::Districts::Values"> m_kValues;  // 0x20
};

} // namespace xp2::GameCore::Cache::City
