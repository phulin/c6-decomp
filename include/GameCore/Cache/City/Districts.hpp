#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/CityDistricts/Reflection/Variants1.hpp"

namespace GameCore::Cache::City {

class Districts {
public:
    using DistrictIDList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>;

    struct Values {
        GameCore::CityDistricts::Reflection::Variants1 m_kVariants;
    };

    Districts(GameCore::Cache::City::Instance * pkParent);
    ~Districts();
    void Initialize(const GameCore::City::Instance* city, bool, int populationPerDistrict);
    // DWARF: static void Fill(const GameCore::City::Districts * pkCityDistricts, GameCore::Cache::City::Districts::Values & kValues);
    static void Fill(const GameCore::City::Instance* city, Values& values, int populationPerDistrict);
    void Uninitialize();
    void Update(const GameCore::City::Instance* city, bool, bool, int populationPerDistrict);
    // XP2 declaration 0x2715720
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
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
    int GetNumZonedDistrictsRequiringPopulation() const;
    int GetNumAllowedDistrictsRequiringPopulation() const;
    // DWARF: static void Check(const GameCore::City::Districts * pkCityDistricts, const GameCore::Cache::City::Districts::Values & kValues);
    static void Check(const GameCore::City::Instance* city, const Values&, int populationPerDistrict);
    // DWARF: const GameCore::Cache::City::Districts::DistrictIDList & GetList() const;
    const DistrictIDList & GetList() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    DistrictIDList m_kDistricts;  // 0x8
    Values m_kValues;  // 0x20
};

} // namespace GameCore::Cache::City
