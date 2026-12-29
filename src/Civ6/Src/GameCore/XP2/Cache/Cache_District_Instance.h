#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District::EventStream { class Entry; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_District_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::District {

class Instance {
    using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::District::Reflection::Constants1 m_kConstants;
    GameCore::District::Reflection::Variants1 m_kVariants;
public:
    // XP2 declaration 0x2728100
    Instance();
    // XP2 declaration 0x2728120
    void Initialize(const GameCore::District::Instance * pkDistrict, bool bInitializeChildObjects);
    // XP2 declaration 0x2728250
    void Uninitialize();
    // XP2 declaration 0x2728260
    void Update(const GameCore::District::Instance * pkDistrict, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27282f0
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2781ff0
    int GetX() const;
    // XP2 declaration 0x2782000
    int GetY() const;
    // XP2 declaration 0x2715cf0
    GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x271b360
    uint GetID() const;
    // XP2 declaration 0x2728750
    GameCore::Player::DistrictID GetComponentID() const;
    // XP2 declaration 0x2770c50
    GameCore::Player::CityID GetCityID() const;
    // XP2 declaration 0x2715cd0
    bool IsComplete() const;
    // XP2 declaration 0x2770c40
    bool IsCityCenter() const;
    // XP2 declaration 0x2715ce0
    bool IsPillaged() const;
    // XP2 declaration 0x27822e0
    bool IsUnderSiege() const;
    // XP2 declaration 0x2728320
    int GetDamage(GameCore::DefenseTypes eDefenseType) const;
    // XP2 declaration 0x2728340
    int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const;
    // XP2 declaration 0x2728380
    GameCore::FixedPoint GetBaseDefenseStrength() const;
    // XP2 declaration 0x27283d0
    GameCore::FixedPoint GetDefenseStrength() const;
    // XP2 declaration 0x2728420
    GameCore::FixedPoint GetAttackStrength() const;
    // XP2 declaration 0x2728470
    bool CanAttack() const;
    // XP2 declaration 0x2728610
    int GetAirUnitCount() const;
    // XP2 declaration 0x2728620
    bool GetAirUnits(GameCore::Cache::District::Instance::ComponentIDArray & kUnitList);
    // XP2 declaration 0x2728710
    int GetAirSlots() const;
    // XP2 declaration 0x27284b0
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2728510
    GameCore::FixedPoint GetAdjacencyYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2728570
    GameCore::FixedPoint GetBaseYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27285d0
    int GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2715cc0
    GameCore::DistrictTypes GetType() const;
    // XP2 declaration 0x2728310
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x277ebe0
    int GetExtraRegionalRange() const;
    // XP2 declaration 0x27822d0
    int GetExtraRegionalEntertainment() const;
    // XP2 declaration 0x2728150
    static void Fill(const GameCore::District::Instance * pkDistrict, GameCore::District::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27281a0
    static void Fill(const GameCore::District::Instance * pkDistrict, GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged);
};

} // namespace GameCore::Cache::District

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Cache::District {
inline GameCore::DistrictTypes Instance::GetType() const {
    return m_kConstants.m_eDistrictType;
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsComplete() const {
    return m_kVariants.m_bIsComplete;
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsPillaged() const {
    return m_kVariants.m_bIsPillaged;
}
}
namespace GameCore::Cache::District {
inline uint Instance::GetID() const {
    return m_kConstants.m_id;
}
}
namespace GameCore::Cache::District {
inline GameCore::Player::CityID Instance::GetCityID() const {
    return {m_kVariants.m_eOwner, m_kVariants.m_iCityID};
}
}
namespace GameCore::Cache::District {
inline int Instance::GetExtraRegionalRange() const {
    return m_kVariants.m_iExtraRegionalRange;
}
}
namespace GameCore::Cache::District {
inline int Instance::GetExtraRegionalEntertainment() const {
    return m_kVariants.m_iExtraRegionalEntertainment;
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsUnderSiege() const {
    return m_kVariants.m_bUnderSiege;
}
}
namespace GameCore::Cache::District {
inline int Instance::GetX() const {
    return m_kConstants.m_kLocation.x;
}
}
namespace GameCore::Cache::District {
inline int Instance::GetY() const {
    return m_kConstants.m_kLocation.y;
}
}
namespace GameCore::Cache::District {
inline GameCore::PlotCoord Instance::GetLocation() const {
    return m_kConstants.m_kLocation;
}
}
namespace GameCore::Cache::District {
inline GameCore::Player::DistrictID Instance::GetComponentID() const {
    return GameCore::Player::DistrictID(m_kVariants.m_eOwner, m_kConstants.m_id);
}
}

namespace GameCore::Cache::District {
inline bool Instance::IsCityCenter() const {
    return m_kConstants.m_bIsCityCenter;
}
}
