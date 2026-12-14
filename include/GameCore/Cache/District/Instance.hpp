#pragma once

#include "XP2/Types.hpp"
#include "GameCore/District/Reflection/Variants1.hpp"
#include "GameCore/District/Reflection/Constants1.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::District {

class Instance {
public:
    using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>>;

    GameCore::DistrictTypes GetType() const;
    bool IsComplete() const;
    bool IsPillaged() const;
    Simulation::PlotCoord GetLocation() const;
    unsigned int GetID() const;
    Instance();
    // XP2 declaration 0x2728120
    void Initialize(const GameCore::District::Instance * pkDistrict, bool bInitializeChildObjects);
    // XP2 declaration 0x2728150
    static void Fill(const GameCore::District::Instance * pkDistrict, GameCore::District::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27281a0
    static void Fill(const GameCore::District::Instance * pkDistrict, GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void Uninitialize();
    // XP2 declaration 0x2728260
    void Update(const GameCore::District::Instance * pkDistrict, bool bUpdateChildObjects, bool bSyncCheck);
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    GameCore::PlayerTypes GetOwner() const;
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
    // XP2 declaration 0x27284b0
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2728510
    GameCore::FixedPoint GetAdjacencyYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2728570
    GameCore::FixedPoint GetBaseYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27285d0
    int GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const;
    int GetAirUnitCount() const;
    // XP2 declaration 0x2728620
    // DWARF: bool GetAirUnits(GameCore::Cache::District::Instance::ComponentIDArray & kUnitList);
    bool GetAirUnits(ComponentIDArray & kUnitList);
    int GetAirSlots() const;
    // XP2 declaration 0x2728750
    GameCore::Player::DistrictID GetComponentID() const;
    bool IsCityCenter() const;
    GameCore::Player::CityID GetCityID() const;
    int GetExtraRegionalRange() const;
    int GetX() const;
    int GetY() const;
    int GetExtraRegionalEntertainment() const;
    bool IsUnderSiege() const;
    ~Instance();
protected:
    GameCore::District::Reflection::Constants1 m_kConstants;  // 0x0
    GameCore::District::Reflection::Variants1 m_kVariants;  // 0x18
};

} // namespace GameCore::Cache::District
