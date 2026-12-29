#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::District::EventStream { class Entry; }
namespace GameCore::Cache::District { class Instance; }
namespace GameCore::City { class Districts; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityDistricts_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::City {

class Districts {
public:
    struct Values;
private:
    using DistrictIDList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct Values {
        GameCore::CityDistricts::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::Districts::DistrictIDList m_kDistricts;
    GameCore::Cache::City::Districts::Values m_kValues;
public:
    // XP2 declaration 0x2715630
    Districts(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2715640
    ~Districts();
    // XP2 declaration 0x2715650
    void Initialize(const GameCore::City::Districts * pkCityDistricts, bool bInitailizeChildObjects);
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
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Begin() const;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator End() const;
    // XP2 declaration 0x277a700
    const GameCore::Cache::City::Districts::DistrictIDList & GetList() const;
    // XP2 declaration 0x2715850
    bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;
    // XP2 declaration 0x27159b0
    int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const;
    // XP2 declaration 0x2715a20
    bool IsComplete(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const;
    // XP2 declaration 0x2715b70
    bool IsPillaged(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const;
    // XP2 declaration 0x2715c10
    bool IsContaminated(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2715ac0
    const GameCore::Cache::District::Instance * GetDistrictAt(int plotid) const;
    // XP2 declaration 0x2715940
    const GameCore::Cache::District::Instance * GetDistrict(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2715c60
    int GetNumZonedDistrictsRequiringPopulation() const;
    // XP2 declaration 0x2715c70
    int GetNumAllowedDistrictsRequiringPopulation() const;
    // XP2 declaration 0x2715690
    static void Fill(const GameCore::City::Districts * pkCityDistricts, GameCore::Cache::City::Districts::Values & kValues);
    // XP2 declaration 0x2715c80
    static void Check(const GameCore::City::Districts * pkCityDistricts, const GameCore::Cache::City::Districts::Values & kValues);
};

} // namespace GameCore::Cache::City

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}
}
