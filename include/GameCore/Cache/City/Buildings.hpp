#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::CityBuildings::Reflection {
struct Variants1 {};
}

namespace GameCore::Cache::City {

// Implicit special members.
// Linux XP2 RVA 0x271b290
class Buildings {
public:
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
    using BuildingLocationArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>>;
    using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>;

    // Implicit special members.
    // Linux XP2 RVA 0x270e490 0x270e540
    class Values {
    public:
        GameCore::CityBuildings::Reflection::Variants1 m_kVariants;  // 0x0
        BuildingLocationArray m_aiBuildingLoc;  // 0x8
        BoolArray m_abPillaged;  // 0x20
    };

    Buildings(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Buildings* city, bool);
    void Update(const GameCore::City::Buildings* city, bool, bool syncCheck);
protected:
    // DWARF: static void Check(const GameCore::City::Buildings * pkCityBuildings, const GameCore::Cache::City::Buildings::Values & kValues);
    static void Check(const GameCore::City::Buildings* city, const Values&);
    // DWARF: static void Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues);
    static void Fill(const GameCore::City::Buildings* city, Values& values);
public:
    // XP2 declaration 0x270de00
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x270de50
    bool HasBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270de90
    int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;
    int GetNumBuildingsAtLocation(int plot) const;
    // DWARF: void GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const;
    void GetBuildingsAtLocation(int plot, BuildingTypeArray& buildings) const;
    // XP2 declaration 0x270dfa0
    bool IsPillaged(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270dfe0
    int GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270e060
    GameCore::GreatWorkListIndex GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const;
    // XP2 declaration 0x270e0e0
    GameCore::GreatWorkSlotTypes GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const;
    // XP2 declaration 0x270e160
    GameCore::GreatWorkTypes GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x270e190
    GameCore::PlayerTypes GetPlayerFromIndex(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x270e1b0
    int GetTurnFromIndex(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x270e1d0
    const char * GetCreatorNameFromIndex(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x270e280
    bool IsBuildingThemedCorrectly(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270e300
    int GetBuildingYieldFromGreatWorks(GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270e380
    int GetBuildingTourismFromGreatWorks(bool bReligious, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270e400
    int GetBuildingMaintenance(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270e410
    // DWARF: bool GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const;
    bool GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
