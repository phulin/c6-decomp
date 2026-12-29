#pragma once
namespace GameCore::Cache::CityBuildings::EventStream { class Manager; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::CityBuildings::EventStream { class Entry; }
namespace GameCore::City { class Buildings; }
namespace GameCore::Exports { class CityBuildings; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildings_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::City {

class Buildings {
    friend class ::GameCore::Cache::CityBuildings::EventStream::Manager;
    friend class GameCore::Exports::CityBuildings;
public:
    struct Values;
private:
    using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using BuildingLocationArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Cache::City::Instance * m_pkParent;
public:
    struct Values {
        GameCore::CityBuildings::Reflection::Variants1 m_kVariants;
        GameCore::Cache::City::Buildings::BuildingLocationArray m_aiBuildingLoc;
        GameCore::Cache::City::Buildings::BoolArray m_abPillaged;
    };
protected:
    GameCore::Cache::City::Buildings::Values m_kValues;
public:
    // XP2 declaration 0x270dcd0
    Buildings(GameCore::Cache::City::Instance * pkParent);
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
    // XP2 declaration 0x270dd70
    static void Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues);
    // XP2 declaration 0x270dd20
    static void Check(const GameCore::City::Buildings * pkCityBuildings, const GameCore::Cache::City::Buildings::Values & kValues);
};

} // namespace GameCore::Cache::City
