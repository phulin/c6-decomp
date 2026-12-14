#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::City {

class Buildings {
public:
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
    using BuildingLocationArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>>;
    using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>;

    class Values {
    public:
        // XP2 declaration 0x270e490
        Values();
        // XP2 declaration 0x270e540
        ~Values();
    private:
        xp2::Type<"GameCore::CityBuildings::Reflection::Variants1"> m_kVariants;  // 0x0
        BuildingLocationArray m_aiBuildingLoc;  // 0x8
        BoolArray m_abPillaged;  // 0x20
    };

    // XP2 declaration 0x270dcd0
    Buildings(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x270dce0
    void Initialize(const GameCore::City::Buildings * pkCityBuildings, bool bInitailizeChildObjects);
    // XP2 declaration 0x270dcf0
    void Update(const GameCore::City::Buildings * pkCityBuildings, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // XP2 declaration 0x270dd20
    // DWARF: static void Check(const GameCore::City::Buildings * pkCityBuildings, const GameCore::Cache::City::Buildings::Values & kValues);
    static void Check(const GameCore::City::Buildings * pkCityBuildings, const Values & kValues);
    // XP2 declaration 0x270dd70
    // DWARF: static void Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues);
    static void Fill(const GameCore::City::Buildings * pkCityBuildings, Values & kValues);
public:
    // XP2 declaration 0x270de00
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x270de50
    bool HasBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270de90
    int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270ded0
    int GetNumBuildingsAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x270df20
    // DWARF: void GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const;
    void GetBuildingsAtLocation(int iPlotIndex, BuildingTypeArray & kBuildings) const;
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
    // XP2 declaration 0x271b290
    ~Buildings();
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
