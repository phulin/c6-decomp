#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Buildings
namespace GameCore::Cache::City {
class Buildings {
public:
    // XP2 declaration 0x271b290
    ~Buildings();
    // XP2 declaration 0x270dcd0
    Buildings(GameCore::Cache::City::Instance * pkParent);
private:
    using BuildingTypeArray = Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x270dce0
    void Initialize(const GameCore::City::Buildings * pkCityBuildings, bool bInitailizeChildObjects);
    // XP2 declaration 0x270dcf0
    void Update(const GameCore::City::Buildings * pkCityBuildings, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x270de00
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x270de40
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x270de50
    bool HasBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270de90
    int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270ded0
    int GetNumBuildingsAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x270df20
    void GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const;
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
    bool GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
private:
    using BuildingLocationArray = Types::Vector<short, Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >;
    struct Values;
protected:
    GameCore::Cache::City::Buildings::Values m_kValues;  // offset 0x8
    // XP2 declaration 0x270dd70
    static void Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues);
    // XP2 declaration 0x270dd20
    static void Check(const GameCore::City::Buildings * pkCityBuildings, const GameCore::Cache::City::Buildings::Values & kValues);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Buildings::Values
namespace GameCore::Cache::City {
struct Buildings::Values {
public:
    // XP2 declaration 0x270e490
    Values();
    // XP2 declaration 0x270e540
    ~Values();
    GameCore::CityBuildings::Reflection::Variants1 m_kVariants;  // offset 0x0
    GameCore::Cache::City::Buildings::BuildingLocationArray m_aiBuildingLoc;  // offset 0x8
    GameCore::Cache::City::Buildings::BoolArray m_abPillaged;  // offset 0x20
};
}
#endif // XP2 scaffold
