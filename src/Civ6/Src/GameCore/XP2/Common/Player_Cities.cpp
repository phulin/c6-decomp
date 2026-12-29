#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Player/Cities.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingConditionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Player/Cities.cpp.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include <algorithm>
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "au/Serialization/RecycledIDStreams.cpp.h"

namespace Serialization {

static const int CurrentVersion = 15;

// Linux XP2 RVA 0x2a579d0
OStream& operator<<(OStream& stream, const GameCore::Player::Cities& value) {
    stream << CurrentVersion;
    stream << value.m_kCities;
    stream << value.m_bCitiesFreshWaterHousingBonus;
    stream << value.m_iCityUrbanDefenses;
    stream << value.m_eHomeContinent;
    stream << value.m_aeSettledContinents;
    stream << value.m_uiPeakCities;
    stream << value.m_iExtraStartingPopulationOffHomeContinent;
    stream << value.m_iPopulationAfterConquest;
    stream << value.m_bannedBuildings;
    stream << value.m_bannedDistricts;
    stream << value.m_bannedDistrictBuildings;
    stream << value.m_bannedProjects;
    stream << value.m_buildingBuildOverrides;
    return stream;
}

// Linux XP2 RVA 0x2a57ac0
IStream& operator>>(IStream& stream, GameCore::Player::Cities& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_kCities;
    ReadVersioned(stream, value.m_bCitiesFreshWaterHousingBonus, iVersion, 3, 0);
    ReadVersioned(stream, value.m_iCityUrbanDefenses, iVersion, 6, 0);
    ReadVersioned(stream, value.m_eHomeContinent, iVersion, 4,
                  static_cast<GameCore::ContinentTypes>(-1));
    ReadVersioned(stream, value.m_aeSettledContinents, iVersion, 4,
                  value.m_aeSettledContinents);

    if (iVersion >= 9) {
        stream >> value.m_uiPeakCities;
    } else {
        bool hasEverHadACity = false;
        if (iVersion >= 5) stream >> hasEverHadACity;
        value.m_uiPeakCities = value.m_kCities.Size() ? value.m_kCities.Size() : hasEverHadACity;
    }

    if (iVersion <= 9) {
        bool tempBool;
        ReadVersioned(stream, tempBool, iVersion, 7, false);
    }
    ReadVersioned(stream, value.m_iExtraStartingPopulationOffHomeContinent, iVersion, 8, 0);
    ReadVersioned(stream, value.m_iPopulationAfterConquest, iVersion, 13, 0);
    ReadVersioned(stream, value.m_bannedBuildings, iVersion, 11,
                  value.m_bannedBuildings.edit());
    ReadVersioned(stream, value.m_bannedDistricts, iVersion, 11,
                  value.m_bannedDistricts.edit());
    ReadVersioned(stream, value.m_bannedDistrictBuildings, iVersion, 12,
                  value.m_bannedDistrictBuildings.edit());
    ReadVersioned(stream, value.m_bannedProjects, iVersion, 11,
                  value.m_bannedProjects.edit());

    if (iVersion == 14) {
        ::Types::Vector<GameCore::BuildingTypes,
                        ::Types::LinearAlloc::Default<1, 0>> aBuildingFreePasses;
        stream >> aBuildingFreePasses;
        for (GameCore::BuildingTypes eBuilding : aBuildingFreePasses) {
            const auto* const pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
                static_cast<unsigned int>(eBuilding));
            if (pkBuilding) {
                for (const auto* const pkBuildingToReplace : pkBuilding->GetReplacesCollection()) {
                    if (pkBuildingToReplace) {
                        GameCore::BuildingTypes eBuildingToReplace =
                            static_cast<GameCore::BuildingTypes>(pkBuildingToReplace->GetCollectionIndex());
                        eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes> kPair =
                            eastl::make_pair(eBuildingToReplace, eBuilding);
                        value.m_buildingBuildOverrides.edit().push_back(kPair);
                        break;
                    }
                }
            }
        }
    } else if (iVersion >= 15) {
        stream >> value.m_buildingBuildOverrides;
    }

    value.SetCanEverConstruct();
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5a1d0
void Cities::ChangeExtraStartingPopulationOffHomeContinent(int iChange) {
    if (iChange) m_iExtraStartingPopulationOffHomeContinent = static_cast<int>(
        static_cast<uint>(m_iExtraStartingPopulationOffHomeContinent.get()) + iChange);
}

// Linux XP2 RVA 0x2a5a200
void Cities::SetPopulationAfterConquest(int iPercent) {
    if (iPercent) m_iPopulationAfterConquest = iPercent;
}

// Linux XP2 RVA 0x2a5a740
void Cities::SetDistrictBuildingBanned(DistrictTypes eDistrict, bool bBan) {
    if (eDistrict == DistrictTypes(-1)) return;
    if (bBan) {
        m_bannedDistrictBuildings.edit().push_back(eDistrict);
    } else {
        for (auto it = m_bannedDistrictBuildings.edit().begin(); it != m_bannedDistrictBuildings.edit().end(); ++it) {
            if (*it == eDistrict) {
                m_bannedDistrictBuildings.edit().erase(it);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5b280
void Cities::DoTurnDeactivate() {
    CheckUnhandledCityDecisions();
}

// Linux XP2 RVA 0x2a5af10
bool Cities::HasCityOnContinent(ContinentTypes continent) const {
    return std::find(m_aeSettledContinents.get().begin(), m_aeSettledContinents.get().end(), continent) != m_aeSettledContinents.get().end();
}

// Linux XP2 RVA 0x2a5b570
void Cities::RemoveUnassignedProductionOverflow() {
    for (auto it = m_kCities.Begin(); it != m_kCities.End(); ++it) {
        auto* city = Find(it->GetID());
        if (!city->GetBuildQueue().Front()) city->EditBuildQueue().ClearOverflow();
    }
}

// Linux XP2 RVA 0x2a59a90
const City::Instance * Cities::GetOriginalCapitalCity() const {
    const auto owner = m_pPlayer->GetID();
    for (auto* player : Manager::GetInstance().GetWasEverAlive()) {
        auto& cities = player->GetCities();
        CityList::const_iterator it;
        it = cities.Begin();
        while (it != cities.End()) {
            auto* city = &*it;
            if (city->IsOriginalCapital() && city->GetOriginalOwner() == owner) return city;
            it++;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59ba0
City::Instance * Cities::EditOriginalCapitalCity() {
    const auto owner = m_pPlayer->GetID();
    for (auto* player : Manager::GetInstance().GetWasEverAlive()) {
        auto& cities = player->EditCities();
        CityList::iterator it;
        it = cities.Begin();
        while (it != cities.End()) {
            auto* city = &*it;
            if (city->IsOriginalCapital() && city->GetOriginalOwner() == owner) return city;
            it++;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59930
City::Instance * Cities::GetCapitalCity() const {
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        auto* city = &*it;
        if (city->IsCapital()) return const_cast<City::Instance*>(city);
        it++;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a599e0
City::Instance * Cities::EditCapitalCity() {
    CityList::iterator it;
    it = Begin();
    while (it != End()) {
        auto* city = &*it;
        if (city->IsCapital()) return city;
        it++;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a5b0e0
int Cities::GetNumOriginalCapitalsCaptured() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        if (city.GetOwner() != city.GetOriginalOwner() && city.IsOriginalCapital()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a5af60
int Cities::GetNumCapturedCityStates() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        if (city.GetOwner() != city.GetOriginalOwner() &&
            !Context::Globals::GetPlayer(city.GetOriginalOwner()).IsMajor() &&
            !Context::Globals::GetPlayer(city.GetOriginalOwner()).IsBarbarian()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a5b4b0
int Cities::GetNumBuildings(BuildingTypes eBuilding) const {
    int count = 0;
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        if (it->GetBuildings().HasBuilding(eBuilding)) ++count;
        ++it;
    }
    return count;
}

// Linux XP2 RVA 0x2a5b640
void Cities::DoSetTurnComplete(Events::TurnRequest::RequestSubTypes eRequestType) {
    using Request = Events::TurnRequest::RequestSubTypes;
    if ((eRequestType == Request::UserForced || eRequestType == Request::TurnTimerExpired) && GetPlayer().IsHuman()) {
        RemoveUnassignedProductionOverflow();
    }
}

// Linux XP2 RVA 0x2a5a830
bool Cities::HasSlotForGreatWork(GreatWorkListIndex iIndex) const {
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        if ((*it).GetBuildings().CanAddGreatWork(iIndex, nullptr)) return true;
        it++;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a8f0
void Cities::AddGreatWork(GreatWorkListIndex iIndex) {
    CityList::iterator it;
    it = Begin();
    while (it != End()) {
        auto& city = *it;
        if (city.GetBuildings().CanAddGreatWork(iIndex, nullptr)) {
            city.EditBuildings().AddGreatWork(iIndex);
            return;
        }
        it++;
    }
}

} // namespace GameCore::Player

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a58540
Cities::Cities(GameCore::Player::Instance * pPlayer)
    : m_syncArchive(*this, "Player::Cities", AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_kCities(),
      m_Initialized(false),
      m_uiPeakCities(0),
      m_bCitiesFreshWaterHousingBonus(false),
      m_iCityUrbanDefenses(0),
      m_kOnGameStateLocked(),
      m_eHomeContinent("m_eHomeContinent", m_syncArchive, GameCore::ContinentTypes(-1), false),
      m_aeSettledContinents("m_aeSettledContinents", m_syncArchive),
      m_buildingBuildMap("m_buildingBuildMap", m_syncArchive),
      m_buildingBuildOverrides("m_buildingBuildOverrides", m_syncArchive),
      m_iExtraStartingPopulationOffHomeContinent(
          "m_iExtraStartingPopulationOffHomeContinent", m_syncArchive, 0, false),
      m_iPopulationAfterConquest("m_iPopulationAfterConquest", m_syncArchive, 0, false),
      m_bannedBuildings("m_bannedBuildings", m_syncArchive),
      m_bannedDistricts("m_bannedDistricts", m_syncArchive),
      m_bannedDistrictBuildings("m_bannedDistrictBuildings", m_syncArchive),
      m_bannedProjects("m_bannedProjects", m_syncArchive) {}

// Linux XP2 RVA 0x2a58a70
void Cities::Reset() {
    m_kCities.Clear();
    m_buildingBuildOverrides.edit().clear();
    SetCanEverConstruct();
    m_bCitiesFreshWaterHousingBonus = false;
    m_iCityUrbanDefenses = 0;
    m_uiPeakCities = 0;
    m_eHomeContinent = GameCore::ContinentTypes(-1);
    m_aeSettledContinents.edit().clear();
    m_iExtraStartingPopulationOffHomeContinent = 0;
    m_iPopulationAfterConquest = 0;
    m_bannedBuildings.edit().clear();
    m_bannedDistricts.edit().clear();
    m_bannedDistrictBuildings.edit().clear();
    m_bannedProjects.edit().clear();
}

// Linux XP2 RVA 0x2a58b80
void Cities::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = GameCore::ParentPtr<GameCore::Player::Instance>(pPlayer);
    if (m_pPlayer->IsParticipant()) {
        m_syncArchive.SetID(GameCore::Player::ComponentID(
            GetPlayer().GetID(), 0, GameCore::Player::ComponentID::PLAYER_CITIES).GetBits());
    } else {
        m_syncArchive.SetID(uint(-1));
    }
    Reset();
    m_kOnGameStateLocked = GameCore::Game::GetInstance().GetSignals().OnGameStateLocked.Subscribe(
        GameCore::Message::Slot(this, &Cities::OnGameStateLocked));
    m_Initialized = true;
}

// Linux XP2 RVA 0x2a58ca0
void Cities::OnGameStateLocked(bool bState) {
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        (*it).OnGameStateLocked(bState);
    }
}

// Linux XP2 RVA 0x2a58d30
void Cities::Uninitialize() {
    m_syncArchive.SetID(uint(-1));
    auto * pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        auto & gameSignals = pGame->GetSignals();
        for (auto & city : m_kCities) {
            gameSignals.OnCityDestroyed.Dispatch(&city);
        }
    }
    Reset();
    m_kOnGameStateLocked.Unsubscribe();
    m_Initialized = false;
}

// Linux XP2 RVA 0x2a58e10
GameCore::City::Instance * Cities::Create(
    const GameCore::City::InitializationParameters & kParameters) {
    GameCore::City::Instance * pkCity = nullptr;
    const auto id = m_kCities.Add(&pkCity);
    if (pkCity) {
        m_uiPeakCities = Platform::Max(m_uiPeakCities, m_kCities.Size());
        const GameCore::PlayerTypes eOwner = GetPlayer().GetID();
        pkCity->SetComponentID(eOwner, id);
        pkCity->m_eOriginalOwner = kParameters.m_eOriginalOwner == GameCore::PlayerTypes(-1)
                                       ? eOwner
                                       : kParameters.m_eOriginalOwner;
        pkCity->m_bOriginalCapital = kParameters.m_bOriginalCapital;
        pkCity->Initialize(kParameters);
    }
    return pkCity;
}

// Linux XP2 RVA 0x2a58ef0
GameCore::City::Instance * Cities::Create(
    const GameCore::City::InitializationParameters & kParameters,
    const GameCore::City::Placement::Parameters & kPlacement,
    bool bCopyingCity) {
    auto * pkCity = Create(kParameters);
    if (!pkCity) return nullptr;

    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
    GameCore::LocalizationString szName;
    if (!kParameters.m_szName.c_str()[0]) {
        GameCore::Game::NameManager::Edit().GenerateCityName(
            kPlayer, kParameters.m_bCapital, kPlacement.m_kWhere, szName);
    } else {
        szName = kParameters.m_szName;
        GameCore::Game::NameManager::Edit().MarkCityNamedAsUsed(szName);
    }
    pkCity->SetName(szName.c_str());

    if (GameCore::City::Placement::Set(pkCity, kPlacement.m_kWhere, bCopyingCity) != 1) {
        Destroy(pkCity, true);
        return nullptr;
    }

    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    auto & cityBuiltInstance = pGame->GetSignals().OnCityBuilt;
    cityBuiltInstance.Dispatch(pkCity, bCopyingCity);
    auto cityContinent = pkCity->GetPlot()->GetContinentType();
    if (m_kCities.Size() == 1) m_eHomeContinent = cityContinent;
    if (std::find(m_aeSettledContinents.get().begin(), m_aeSettledContinents.get().end(), cityContinent) ==
        m_aeSettledContinents.get().end()) {
        m_aeSettledContinents.edit().push_back(cityContinent);
        if (!bCopyingCity) {
            GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
            auto & cityFoundedNewContinentInstance = pGame->GetSignals().OnCityFoundedNewContinent;
            cityFoundedNewContinentInstance.Dispatch(pkCity, cityContinent);
        }
    }
    if (kParameters.m_bCapital && !GetPlayer().IsFreeCities()) {
        pkCity->SetAsCapital(true);
        if (pkCity->IsCapital()) AddPalace(pkCity);
    }
    pkCity->EditCulturalIdentity().DoCityCreated();
    pkCity->EditBuildQueue().CheckProduction();
    return pkCity;
}

// Linux XP2 RVA 0x2a59150
void Cities::AddPalace(GameCore::City::Instance * pCity) {
    const auto & kBuildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    auto bldgIt = kBuildingDefinitions.begin();
    for (; bldgIt != kBuildingDefinitions.end(); ++bldgIt) {
        if ((*bldgIt)->IsCapital()) {
            const GameCore::PlotCoord & kPlotCoord = pCity->GetLocation();
            const auto eBuilding = static_cast<GameCore::BuildingTypes>((*bldgIt)->GetCollectionIndex());
            pCity->EditBuildQueue().CreateBuilding(eBuilding, kPlotCoord, 100, false, false);
        }
    }
}

// Linux XP2 RVA 0x2a59720
GameCore::City::Instance * Cities::Create(
    const GameCore::City::InitializationParameters & kParameters, int iX, int iY,
    const GameCore::City::Placement::Parameters * pkPlacement) {
    GameCore::City::Placement::Parameters kPlacementParams;
    if (pkPlacement) kPlacementParams = *pkPlacement;
    kPlacementParams.m_kWhere = GameCore::PlotCoord(iX, iY);
    return Create(kParameters, kPlacementParams, false);
}

// Linux XP2 RVA 0x2a59790
GameCore::City::Instance * Cities::CreateAt(GameCore::IDType listID) {
    return m_kCities.AddAt(listID);
}

// Linux XP2 RVA 0x2a597e0
City::Instance * Cities::Find(IDType id) const {
    return m_kCities.Find(id);
}

// Linux XP2 RVA 0x2a597f0
GameCore::City::Instance * Cities::FindClosest(
    const GameCore::Map::Plot::Instance * pkPlot, bool bCheckOwner,
    GameCore::PlayerTypes eOwningPlayer) const {
    if (bCheckOwner && pkPlot->GetOwner() == eOwningPlayer) {
        const auto cityID = pkPlot->GetCityAttributes().GetOwningCity().GetID();
        if (cityID != uint(-1)) {
            auto * pkCity = Find(cityID);
            if (pkCity) return pkCity;
        }
    }
    const auto & kMap = GameCore::Map::GetInstance();
    const auto kFromLocation = pkPlot->GetLocation();
    GameCore::City::Instance * pkClosestCity = nullptr;
    int iClosestDistance = 0x7fffffff;
    decltype(Begin()) it;
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        const int iDistance = kMap.GetPlotDistance(kFromLocation, kCity.GetLocation());
        if (iDistance < iClosestDistance) {
            iClosestDistance = iDistance;
            pkClosestCity = const_cast<GameCore::City::Instance *>(&kCity);
        }
        it++;
    }
    return pkClosestCity;
}

// Linux XP2 RVA 0x2a59cb0
GameCore::IDType Cities::GetNextCapturedCityID() const {
    decltype(Begin()) it;
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        if (kCity.GetJustConqueredFrom() != GameCore::PlayerTypes(-1)) return kCity.GetID();
        it++;
    }
    return GameCore::IDType(-1);
}

// Linux XP2 RVA 0x2a59d70
GameCore::IDType Cities::GetNextRebelledCityID() const {
    decltype(Begin()) it;
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        if (kCity.GetJustRebelledFrom() != GameCore::PlayerTypes(-1)) return kCity.GetID();
        it++;
    }
    return GameCore::IDType(-1);
}

// Linux XP2 RVA 0x2a59e30
GameCore::IDType Cities::GetFirstRangedAttackCityID() const {
    decltype(Begin()) it;
    for (it = Begin(); it != End(); it++) {
        const auto & kCity = *it;
        if (!kCity.GetDistricts().GetDistrictAt(kCity.GetLocation())) continue;

        const auto & kCityCenter = kCity.GetDistrict();
        GameCore::City::Commands::Request kRequest;
        const Data::TypedVariantMap kParameters;
        if (GameCore::City::Commands::Manager::Get().MakeRequest(
                GameCore::City::Commands::Types::RANGE_ATTACK, kParameters, &kRequest)) {
            if (GameCore::City::Commands::Manager::Edit().CanStart(
                    &kCity, const_cast<GameCore::District::Instance *>(&kCityCenter),
                    kRequest, false, nullptr)) {
                return kCity.GetID();
            }
        }
    }
    return GameCore::IDType(-1);
}

// Linux XP2 RVA 0x2a59fd0
uint Cities::GetAICitiesCaptured(bool neverHuman) const {
    uint aiCitiesCaptured = 0;
    decltype(Begin()) it;
    const auto & kGameConfig = GameCore::Context::Globals::GetContext()->GetConfiguration();
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        if (!kCity.IsDelayedDeath()) {
            const auto originalOwner = kCity.GetOriginalOwner();
            if (originalOwner != GameCore::PlayerTypes(-1) && originalOwner != GetPlayer().GetID()) {
                auto & player = GameCore::Context::Globals::GetPlayer(originalOwner);
                if (player.IsAI() && player.IsMajor()) {
                    if (!neverHuman) {
                        ++aiCitiesCaptured;
                    } else {
                        const char * nickname = kGameConfig.GetPlayerConfiguration(
                            static_cast<uint>(originalOwner)).GetNickName();
                        if (!nickname || !nickname[0]) ++aiCitiesCaptured;
                    }
                }
            }
        }
        it++;
    }
    return aiCitiesCaptured;
}

// Linux XP2 RVA 0x2a5a120
int Cities::CityPopulationAfterConquest(int oldPopulation) const {
    if (m_iPopulationAfterConquest != 0) {
        const int population = oldPopulation * m_iPopulationAfterConquest.get();
        return population >= 200 ? static_cast<uint>(population) / 100 : 1;
    }
    const auto loss = GameCore::Context::Globals::GetParameters()->
                          CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE();
    const int population = static_cast<int>((1.0f - loss) * oldPopulation);
    if (population > 1) return static_cast<int>((1.0f - GameCore::Context::Globals::GetParameters()->
                                                CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE()) *
                            oldPopulation);
    return 1;
}

// Linux XP2 RVA 0x2a5a220
void Cities::SetCityProductionBanned(GameCore::BuildingTypes eBuilding, bool bBan) {
    if (eBuilding == GameCore::BuildingTypes(-1)) return;
    if (bBan) {
        m_bannedBuildings.edit().push_back(eBuilding);
        decltype(Begin()) it;
        it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            bool bQueueChanged = false;
            if (kCity.GetBuildQueue().GetCurrentProductionBuilding() == eBuilding) {
                bQueueChanged = kCity.EditBuildQueue().RemoveBuilding(eBuilding);
            }
            if (bQueueChanged) {
                kCity.EditBuildQueue().CheckActiveProduction();
            }
            it++;
        }
    } else {
        auto itr = m_bannedBuildings.edit().begin();
        for (; itr != m_bannedBuildings.edit().end(); ++itr) {
            if (*itr == eBuilding) {
                m_bannedBuildings.edit().erase(itr);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5a390
void Cities::SetCityProductionBanned(GameCore::DistrictTypes eDistrict, bool bBan) {
    if (eDistrict == GameCore::DistrictTypes(-1)) return;
    if (bBan) {
        m_bannedDistricts.edit().push_back(eDistrict);
        decltype(Begin()) it;
        it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            if (kCity.GetBuildQueue().GetCurrentProductionDistrict() == eDistrict) {
                kCity.EditBuildQueue().RemoveDistrict(eDistrict);
            }
            it++;
        }
    } else {
        auto itr = m_bannedDistricts.edit().begin();
        for (; itr != m_bannedDistricts.edit().end(); ++itr) {
            if (*itr == eDistrict) {
                m_bannedDistricts.edit().erase(itr);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5a4f0
void Cities::SetCityProductionBanned(GameCore::ProjectTypes eProject, bool bBan) {
    if (eProject == GameCore::ProjectTypes(-1)) return;
    if (bBan) {
        m_bannedProjects.edit().push_back(eProject);
        decltype(Begin()) it;
        it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            if (kCity.GetBuildQueue().GetCurrentProductionProject() == eProject) {
                kCity.EditBuildQueue().RemoveProject(eProject);
            }
            it++;
        }
    } else {
        auto itr = m_bannedProjects.edit().begin();
        for (; itr != m_bannedProjects.edit().end(); ++itr) {
            if (*itr == eProject) {
                m_bannedProjects.edit().erase(itr);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a57e70
void Cities::SetCanEverConstruct() {
    const GameCore::Definition::BuildingCollection & buildings =
        GameCore::Definitions::GetBuildingDefinitions();
    m_buildingBuildMap.edit().clear();
    m_buildingBuildMap.edit().resize(buildings.GetCount(), GameCore::BuildingTypes(-1));

    const auto & kGameConfig = GameCore::Context::Globals::GetContext()->GetConfiguration();
    GameCore::CivilizationTypes eCivilization = kGameConfig.GetPlayerConfiguration(
        static_cast<uint>(GetPlayer().GetID())).GetCivilizationTypeID();
    const GameCore::Definition::CivilizationCollection & kCivs =
        GameCore::Definitions::GetCivilizationDefinitions();
    const GameCore::Definition::CivilizationReference civ =
        kCivs.Find(static_cast<uint>(eCivilization));
    GameCore::CivilizationLevelTypes eCivilizationLevel = GetPlayer().GetLevel();
    const GameCore::Definition::CivilizationLevelCollection & kCivLevels =
        GameCore::Definitions::GetCivilizationLevelDefinitions();
    const GameCore::Definition::CivilizationLevelReference civLevel =
        kCivLevels.Find(static_cast<uint>(eCivilizationLevel));
    GameCore::LeaderTypes eLeader = kGameConfig.GetPlayerConfiguration(
        static_cast<uint>(GetPlayer().GetID())).GetLeaderTypeID();
    const GameCore::Definition::LeaderCollection & kLeaders =
        GameCore::Definitions::GetLeaderDefinitions();
    const GameCore::Definition::LeaderReference leader =
        kLeaders.Find(static_cast<uint>(eLeader));
    if (civ || leader) {
        eastl::fixed_vector<GameCore::BuildingTypes, 4, true, eastl::allocator> playerUniques;
        for (const auto & bldgDef : buildings) {
            bool bUnlocksFromEffect = false;
            const auto & buildingConditions = GameCore::Definitions::GetBuildingConditionDefinitions();
            for (const auto bldgConditionDef : buildingConditions) {
                if (bldgConditionDef &&
                    bldgDef->GetBuildingTypeHash() == bldgConditionDef->GetBuildingTypeHash() &&
                    bldgConditionDef->IsUnlocksFromEffect()) {
                    bUnlocksFromEffect = true;
                    break;
                }
            }
            if (bUnlocksFromEffect) {
                m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                    GameCore::BuildingTypes(-1);
                continue;
            }

            auto * pkPlayer = &GameCore::Context::Globals::GetPlayer(GetPlayer().GetID());
            bool bOsbolete = GameCore::Player::Initializer::ObsoleteWonders(
                kGameConfig, pkPlayer,
                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()));
            if (bOsbolete == true) {
                m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                    GameCore::BuildingTypes(-1);
            } else {
                if (m_buildingBuildMap.get()[bldgDef->GetCollectionIndex()] != GameCore::BuildingTypes(-1))
                    continue;
                m_buildingBuildMap.edit()[bldgDef->GetCollectionIndex()] =
                    static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
            }
            if (bldgDef->GetTraitReference()) {
                m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                    GameCore::BuildingTypes(-1);
                if (civ) {
                    const auto & civTraitCollection = civ->GetTraitCollection();
                    for (const auto * const & trait : civTraitCollection) {
                        if (trait == bldgDef->GetTraitReference()) {
                            playerUniques.base_type::push_back(
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()));
                            m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            const auto & replaces = bldgDef->GetReplacesCollection();
                            for (const auto * const & buildingReplace : replaces) {
                                if (!buildingReplace) continue;
                                const auto * buildingReference = buildingReplace->GetBaseBuildingReference();
                                if (!buildingReference) continue;
                                const auto replacedBldg = buildingReference->GetCollectionIndex();
                                m_buildingBuildMap.edit()[replacedBldg] =
                                    static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            }
                        }
                    }
                }
                if (leader) {
                    const auto & leaderTraitCollection = leader->GetTraitCollection();
                    for (const auto * const & ldrTrait : leaderTraitCollection) {
                        if (ldrTrait == bldgDef->GetTraitReference()) {
                            playerUniques.base_type::push_back(
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()));
                            m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            const auto & replaces = bldgDef->GetReplacesCollection();
                            for (const auto * const & buildingReplace : replaces) {
                                if (!buildingReplace) continue;
                                const auto * buildingReference = buildingReplace->GetBaseBuildingReference();
                                if (!buildingReference) continue;
                                const auto replacedBldg = buildingReference->GetCollectionIndex();
                                m_buildingBuildMap.edit()[replacedBldg] =
                                    static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            }
                        }
                    }
                }
            }
        }

        for (const auto & kOverridePair : m_buildingBuildOverrides.get()) {
            m_buildingBuildMap.edit()[static_cast<size_t>(kOverridePair.first)] = kOverridePair.second;
            for (GameCore::BuildingTypes uniqueBuilding : playerUniques) {
                const GameCore::Definition::BuildingCollection & uniqueBuildingDefinitions =
                    GameCore::Definitions::GetBuildingDefinitions();
                const GameCore::Definition::Building * const pkUniqueBuildingInfo = uniqueBuildingDefinitions.Find(
                    static_cast<uint>(uniqueBuilding));
                if (!pkUniqueBuildingInfo) continue;
                const auto & replaces = pkUniqueBuildingInfo->GetReplacesCollection();
                for (const auto * const pkReplacementInfo : replaces) {
                    if (!pkReplacementInfo) continue;
                    if (!pkReplacementInfo->GetBaseBuildingReference()) continue;
                    const auto replacedBldg = pkReplacementInfo->GetBaseBuildingReference()->GetCollectionIndex();
                    if (replacedBldg == static_cast<uint>(kOverridePair.first)) {
                        m_buildingBuildMap.edit()[static_cast<uint>(uniqueBuilding)] = kOverridePair.second;
                    }
                }
            }
            m_buildingBuildMap.edit()[static_cast<size_t>(kOverridePair.second)] = kOverridePair.second;
        }
    }
}

// Linux XP2 RVA 0x2a591e0
void Cities::Destroy(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return;
    uint id = pkCity->GetID();
    pkCity->m_bDelayedDeath = true;
    pkCity->m_bTransferring = toStayCity;
    const GameCore::Map::Plot::Instance * const cityPlot = pkCity->GetPlot();
    GameCore::Context::Globals::GetGame()->GetSignals().OnCityDestroyed.Dispatch(pkCity);
    if (!toStayCity) {
        GameCore::Rules::Espionage::Get().DisplaceSpiesOnCityDestroy(pkCity);
    }
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        GameCore::Game::NameManager::Edit().MarkCityNamedAsUnused(pkCity->GetLocalizedName());
    }

    auto & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::IDList playerList = kPlayerManager.GetAliveMajorIDs();
    for (GameCore::PlayerTypes ePlayer : playerList) {
        auto & kPlayerGovernors = GameCore::Player::Governors::Edit(ePlayer);
        kPlayerGovernors.RemoveGovernorFromCity(pkCity);
    }

    const auto & kCityDistricts = pkCity->GetDistricts();
    for (const auto & districtID : kCityDistricts) {
        const auto * district = kCityDistricts.GetDistrictByID(districtID);
        if (district) {
            GameCore::Rules::Placement::GetInstance().ExecuteForcedUnitRebase(
                district->GetComponentID(), district->GetLocation());
        }
    }

    auto & kMapCityPlots = GameCore::Context::Globals::EditMap()->GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(pkCity->GetComponentID(), kPlots);
    for (int kCityPlot : kPlots) {
        auto * pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(kCityPlot);
        if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1) &&
            pkPlot->GetImprovementOwner() == pkCity->GetOwner()) {
            GameCore::Rules::Placement::GetInstance().ExecuteForcedUnitRebase(
                pkPlot->GetImprovementID(), pkPlot->GetLocation());
        }
    }
    if (!toStayCity) GameCore::Game::NationalParks::Edit().RemoveParks(pkCity);
    GameCore::City::Placement::Remove(pkCity);
    m_kCities.Remove(id);

    if (!toStayCity) {
        const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
        uint uiLayerID = 0;
        const GameCore::Map::LayerUnitIDVector plotUnits =
            pkMap->GetUnits().GetUnits(cityPlot->GetLocation(), uiLayerID);
        for (const auto & unitId : plotUnits) {
            auto * pkUnit = GameCore::Unit::CManager::EditUnit(unitId);
            if (!pkUnit || pkUnit->IsDelayedDeath() || pkUnit->GetDomain() != GameCore::DomainTypes(0)) continue;
            GameCore::PlotCoord goodLocation;
            // Linux XP2 RVA 0x2a5b750
            auto validSpot = [pkMap, &goodLocation, &pkUnit, uiLayerID](
                                 const GameCore::Map::Plot::Instance * pkPlot) {
                const GameCore::Map::ComponentIDFixedVector kPlotUnits =
                    pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), uiLayerID);
                if (!goodLocation.IsValid() && pkPlot->IsWater()) {
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, kPlotUnits, false) <
                        GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                        goodLocation = pkPlot->GetLocation();
                    }
                }
            };
            pkMap->IterateRing(cityPlot, 1, validSpot);
            if (goodLocation.IsValid()) {
                GameCore::Unit::Placement::Set(pkUnit, goodLocation, 1, 0);
            } else {
                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, GameCore::PlayerTypes(-1));
            }
        }
    }
}

// Linux XP2 RVA 0x2a5b190
void Cities::DoEndTurn() {
    if (m_kCities.Size() == 0) return;
    auto itr = m_kCities.Begin();
    for (; itr != m_kCities.End(); ++itr) {
        auto * pCity = Find(itr->GetID());
        GameCore::City::Manager::Heal(pCity);
    }
}

// Linux XP2 RVA 0x2a5b290
void Cities::CheckUnhandledCityDecisions() {
    auto itr = m_kCities.Begin();
    ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 16, 51, 0> > aCities;
    for (; itr != m_kCities.End(); ++itr) {
        auto * pCity = Find(itr->GetID());
        if (pCity->GetJustConqueredFrom() != GameCore::PlayerTypes(-1) ||
            pCity->GetJustRebelledFrom() != GameCore::PlayerTypes(-1)) {
            aCities.push_back(itr->GetID());
        }
    }
    for (const uint cityID : aCities) {
        auto * pCity = Find(cityID);
        if (!pCity) continue;
        if (GetPlayer().IsHuman()) {
            GameCore::City::Commands::Request kCommand;
            GameCore::City::Commands::Destroy::MakeRequest(
                GameCore::City::Commands::Destroy::DirectiveTypes::KEEP, &kCommand);
            GameCore::City::Commands::Manager::Edit().Start(pCity, nullptr, kCommand);
        } else {
            pCity->SetJustConqueredFrom(GameCore::PlayerTypes(-1));
            pCity->SetJustRebelledFrom(GameCore::PlayerTypes(-1));
        }
    }
}

// Linux XP2 RVA 0x2a5b460
void Cities::SetCityUrbanDefenses(int iDefenseValue) {
    m_iCityUrbanDefenses = iDefenseValue;
    GameCore::Reporting::Event::Send(0x93556d2d,
                                     static_cast<int>(m_pPlayer->GetID()), iDefenseValue);
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Cities::~Cities() = default;
}

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "au/GameCore/Player/CityProduction.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5a650
bool Cities::IsCityProductionBanned(BuildingTypes eBuilding) const {
    const auto& entries = m_bannedBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eBuilding) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6a0
bool Cities::IsCityProductionBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistricts.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6f0
bool Cities::IsCityProductionBanned(ProjectTypes eProject) const {
    const auto& entries = m_bannedProjects.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eProject) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a7e0
bool Cities::IsDistrictBuildingBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistrictBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

} // namespace GameCore::Player

namespace Serialization {

template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::City::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::City::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::District::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::District::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Formation::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Formation::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Governor::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Governor::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Unit::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Unit::Instance, 8, 16>&);

} // namespace Serialization
