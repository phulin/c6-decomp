#pragma once

#include <EASTL/vector.h>
#include "FixedPointT.hpp"
#include "GameCore/City/Turn.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/YieldIndexList.hpp"
#include "Types/Vector.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "Data/TypedVariant.hpp"

namespace Simulation::DistrictConstruction { struct Placed; struct World; }

namespace Simulation::Initialization { struct DistrictStream; }

namespace GameCore::District {

class Instance {
public:
    using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>>;

    Instance(Simulation::DistrictWork& work, Simulation::DistrictConstruction::World* world)
        : work(work), world(world) {}
    const auto& PointChanges() const { return m_aGreatPersonPointChanges.m_value; }
    void ResetPointChanges(unsigned count) { m_aGreatPersonPointChanges.m_value.assign(count, FixedPoint{}); }

    GameCore::Player::ComponentID GetComponentID(const GameCore::Map::Improvement::Yields& plots) const { return work.GetComponentID(plots); }
    [[nodiscard]] GameCore::City::Instance* EditCity();
    unsigned GetCityID() const { return work.GetCityID(); }
    int GetType() const { return work.GetType(); }
    int GetOwner(const GameCore::Map::Improvement::Yields& plots) const { return work.GetOwner(plots); }
    const GameCore::Map::IInstance::Plot* GetPlot(const GameCore::Map::IInstance& map) const { return work.GetPlot(map); }
    void ResetModifiers();
    void ResetYieldLists(std::size_t count);
    std::size_t YieldCount() const { return m_aYieldChanges.m_value.values.size(); }
    void SetExtraRegionalYield(GameCore::YieldTypes yield, int amount);
    void ChangeYieldChange(GameCore::YieldTypes yield, int delta);
    int GetYieldChange(GameCore::YieldTypes yield) const;
    void ChangeBaseYieldChange(GameCore::YieldTypes yield, int delta);
    int GetBaseYieldChange(GameCore::YieldTypes yield) const;
    void ChangeAdjacencyYieldModifier(GameCore::YieldTypes yield, int delta);
    int GetAdjacencyYieldModifier(GameCore::YieldTypes yield) const;
    void AddYieldAdjacencyBonusMirror(GameCore::YieldTypes from, GameCore::YieldTypes to);
    void RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes from, GameCore::YieldTypes to);
    const auto& AdjacencyMirrors() const { return m_aYieldAdjacencyMirrors.m_value; }
    void ChangeExtraRegionalYield(GameCore::YieldTypes yield, int delta);
    int GetExtraRegionalYield(GameCore::YieldTypes yield) const;
    void ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes yield, int delta);
    int GetTourismAdjacencyYieldModifier(GameCore::YieldTypes yield) const;
    void ChangeAirSlotsModifier(int delta);
    int GetAirSlotsModifier() const;
    void ChangeExtraEntertainment(int delta);
    int GetExtraEntertainment() const;
    void ChangeExtraRegionalEntertainment(int delta);
    int GetExtraRegionalEntertainment() const;
    void ChangeExtraRegionalRange(int delta);
    int GetExtraRegionalRange() const;
    void ChangeTourismChange(int delta);
    int GetTourismChange() const;
    void ChangeWithinOneHexEspionageDefenseBonus(int delta);
    int GetWithinOneHexEspionageDefenseBonus() const;
    ::Data::TypedVariantMap& EditDynamicProperties();
    const ::Data::TypedVariantMap& GetDynamicProperties() const;
    ::FAutoArchive & GetAutoArchive();
    ~Instance();
    bool IsBarbarian() const;
    void ChangeGreatPersonPointChange(GreatPersonClassTypes type, FixedPoint delta);
    FixedPoint GetGreatPersonPointChange(GreatPersonClassTypes type) const;
    void ChangeGreatPersonPointMultiplier(FixedPoint delta);
    int GetGreatPersonPointMultiplier() const;
    void ChangeGreatPersonPointAdjuster(FixedPoint delta);
    int GetGreatPersonPointAdjuster() const;
    void SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue);
    int GetAirUnitCount() const;
    // DWARF: bool GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const;
    bool GetAirUnits(ComponentIDArray & kUnitList) const;
    // XP2 declaration 0x2920990
    bool RestoreVisualState();
    // XP2 declaration 0x2920a20
    bool RestoreVisibility();
    // XP2 declaration 0x2920a90
    const char * GetName() const;
private:
    ::FAutoArchiveClassContainer<GameCore::District::Instance> m_syncArchive{*this, "District::Instance"};  // 0x0
    ::FAutoVariable<unsigned int, GameCore::District::Instance> m_id;  // 0x98
    bool m_MarkedForDelete;  // 0xb0
    ::FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance> m_kLocation;  // 0xb8
    ::FAutoVariable<unsigned int, GameCore::District::Instance> m_iCityID;  // 0xd0
    ::FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance> m_eDistrictType;  // 0xe8
    ::FAutoVariable<GameCore::YieldIndexList<int>, GameCore::District::Instance> m_aYieldChanges{"m_aYieldChanges", m_syncArchive};  // 0x100
    ::FAutoVariable<GameCore::YieldIndexList<int>, GameCore::District::Instance> m_aBaseYieldChanges{"m_aBaseYieldChanges", m_syncArchive};  // 0x130
    ::FAutoVariable<GameCore::YieldIndexList<int>, GameCore::District::Instance> m_aYieldAdjacencyModifiers{"m_aYieldAdjacencyModifiers", m_syncArchive};  // 0x160
    ::FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror>, GameCore::District::Instance> m_aYieldAdjacencyMirrors{"m_aYieldAdjacencyMirrors", m_syncArchive};  // 0x190
    ::FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange>, GameCore::District::Instance> m_aAppealYieldChanges;  // 0x1c0
    ::FAutoVariable<eastl::vector<::FixedPointT<8>>, GameCore::District::Instance> m_aGreatPersonPointChanges{"m_aGreatPersonPointChanges", m_syncArchive};  // 0x1f0
    ::FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointMultiplier{"m_iGreatPersonPointMultiplier", m_syncArchive};  // 0x220
    ::FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointAdder{"m_iGreatPersonPointAdder", m_syncArchive};  // 0x238
    ::FAutoVariable<int, GameCore::District::Instance> m_iTourismChange{"m_iTourismChange", m_syncArchive};  // 0x250
    ::FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalRange{"m_iExtraRegionalRange", m_syncArchive};  // 0x268
    ::FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalEntertainment{"m_iExtraRegionalEntertainment", m_syncArchive};  // 0x280
    ::FAutoVariable<int, GameCore::District::Instance> m_iExtraEntertainment{"m_iExtraEntertainment", m_syncArchive};  // 0x298
    ::FAutoVariable<GameCore::YieldIndexList<int>, GameCore::District::Instance> m_aExtraRegionalYields{"m_aExtraRegionalYields", m_syncArchive};  // 0x2b0
    ::FAutoVariable<GameCore::YieldIndexList<int>, GameCore::District::Instance> m_aTourismAdjacencyYieldModifier{"m_aTourismAdjacencyYieldModifier", m_syncArchive};  // 0x2e0
    ::FAutoVariable<int, GameCore::District::Instance> m_iGarrisonDamage;  // 0x310
    ::FAutoVariable<int, GameCore::District::Instance> m_iOuterDefensesDamage;  // 0x328
    ::FAutoVariable<int, GameCore::District::Instance> m_iLastTurnDamaged;  // 0x340
    ::FAutoVariable<int, GameCore::District::Instance> m_iRemainingAttacks;  // 0x358
    ::FAutoVariable<::Data::TypedVariantMap, GameCore::District::Instance> m_kProperties{"m_kProperties", m_syncArchive};  // 0x370
    ::FAutoVariable<int, GameCore::District::Instance> m_iCost;  // 0x3d8
    ::FAutoVariable<bool, GameCore::District::Instance> m_bIsComplete;  // 0x3f0
    ::FAutoVariable<int, GameCore::District::Instance> m_iAirSlotsModifier{"m_iAirSlotsModifier", m_syncArchive};  // 0x408
    ::FAutoVariable<int, GameCore::District::Instance> m_iWithinOneHexEspionageDefenseBonus{"m_iWithinOneHexEspionageDefenseBonus", m_syncArchive};  // 0x420
    ::FAutoVariable<bool, GameCore::District::Instance> m_bUnderSiege;  // 0x438
    ::FAutoVariable<bool, GameCore::District::Instance> m_bPillaged;  // 0x450
    // XP2 Combat stores only ParentPtr<Instance>. The simulator also stores defense state.
    GameCore::District::Combat m_kCombat;  // 0x468

    friend class GameCore::AI::DistrictMatchesRequirement;
    friend class GameCore::AI::AdjustDistrictYieldModifierEffect;
    friend struct Simulation::DistrictConstruction::Placed;
    friend struct Simulation::Initialization::DistrictStream;
    template<class T>
    static auto& StreamValue(FAutoVariable<T, Instance>& field) { return field.m_value; }
    template<class T>
    static const auto& StreamValue(const FAutoVariable<T, Instance>& field) { return field.m_value; }
    Simulation::DistrictWork& work;
    Simulation::DistrictConstruction::World* world;
    int CollectAirUnits(ComponentIDArray*) const;
};

} // namespace GameCore::District
