#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <cstring>
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/City/Buildings.cpp.h"

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;
}

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270dcd0
Buildings::Buildings(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x270dce0
void Buildings::Initialize(const GameCore::City::Buildings * city, bool) {
    Update(city, false, false);
}

// Linux XP2 RVA 0x270dcf0
void Buildings::Update(const GameCore::City::Buildings * city, bool, bool syncCheck) {
    if (syncCheck) Check(city, m_kValues);
    Fill(city, m_kValues);
}

// Linux XP2 RVA 0x270dd20
void Buildings::Check(const GameCore::City::Buildings * city, const GameCore::Cache::City::Buildings::Values &) {
    Values scratch;
    Fill(city, scratch);
}

// Linux XP2 RVA 0x270de40
GameCore::Cache::City::Instance * Buildings::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x270df20
void Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const {
    int index = 0;
    for (short location : m_kValues.m_aiBuildingLoc) {
        if (location == iPlotIndex) kBuildings.push_back(static_cast<BuildingTypes>(index));
        ++index;
    }
}

// Linux XP2 RVA 0x270dd70
void Buildings::Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues) {
    const uint count = pkCityBuildings->m_aiBuildingLoc.size();
    kValues.m_aiBuildingLoc.resize(count);
    std::memcpy(kValues.m_aiBuildingLoc.data(), pkCityBuildings->m_aiBuildingLoc.data(), count * sizeof(short));
    kValues.m_abPillaged.resize(count);
    std::memcpy(kValues.m_abPillaged.data(), pkCityBuildings->m_abPillaged.data(), count);
}

// Linux XP2 RVA 0x270de50
bool Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_aiBuildingLoc[iIndex] >= 0 : false;
}

// Linux XP2 RVA 0x270de90
int Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_aiBuildingLoc[iIndex] : -1;
}

// Linux XP2 RVA 0x270dfa0
bool Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_abPillaged[iIndex] : false;
}

// Linux XP2 RVA 0x270dfe0
int Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetNumGreatWorkSlots(eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270e060
GameCore::GreatWorkListIndex Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetGreatWorkInSlot(eBuilding, iSlot);
    return static_cast<GameCore::GreatWorkListIndex>(-1);
}

// Linux XP2 RVA 0x270e0e0
GameCore::GreatWorkSlotTypes Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetGreatWorkSlotType(eBuilding, iSlot);
    return static_cast<GameCore::GreatWorkSlotTypes>(-1);
}

// Linux XP2 RVA 0x270e160
GameCore::GreatWorkTypes Buildings::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    if (iIndex != static_cast<GameCore::GreatWorkListIndex>(-1)) return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)].m_eType;
    return static_cast<GameCore::GreatWorkTypes>(-1);
}

// Linux XP2 RVA 0x270e190
GameCore::PlayerTypes Buildings::GetPlayerFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)].m_ePlayer;
}

// Linux XP2 RVA 0x270e1b0
int Buildings::GetTurnFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)].m_iTurnCreated;
}

// Linux XP2 RVA 0x270e1d0
const char * Buildings::GetCreatorNameFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    const auto& work = GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<int>(iIndex)];
    const auto* definition = GameCore::Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(work.m_eType));
    const auto type = static_cast<GameCore::GreatWorkObjectTypes>(definition->GetGreatWorkObjectReference()->GetCollectionIndex());
    if (type == GREATWORKOBJECT_ARTIFACT || type == GREATWORKOBJECT_HERO) {
        const auto& player = GameCore::Context::Globals::GetPlayer(work.m_ePlayer);
        const char* name = player.GetName();
        if (!name || !*name) {
            if (player.GetCivilizationType() == static_cast<GameCore::CivilizationTypes>(0x972b6a23))
                return "LOC_CIVILIZATION_BARBARIAN_NAME";
        }
        return name;
    }
    return work.m_szGreatPersonName.c_str();
}

// Linux XP2 RVA 0x270e280
bool Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().IsBuildingThemedCorrectly(eBuilding);
    return false;
}

// Linux XP2 RVA 0x270e300
int Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingYieldFromGreatWorks(eYield, eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270e380
int Buildings::GetBuildingTourismFromGreatWorks(bool bReligious, GameCore::BuildingTypes eBuilding) const {
    eBuilding = GameCore::Types::GetIndex(eBuilding);
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingTourismFromGreatWorks(bReligious, eBuilding);
    return 0;
}

// Linux XP2 RVA 0x270e400
int Buildings::GetBuildingMaintenance(GameCore::BuildingTypes eBuilding) const {
    GameCore::Types::GetIndex(eBuilding);
    return 0;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270de00
void Buildings::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    m_kValues.m_abPillaged = kEntry.m_kValues.m_abPillaged;
    m_kValues.m_aiBuildingLoc = kEntry.m_kValues.m_aiBuildingLoc;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

bool Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingNameOverride(eBuilding, OutNameLocString);
    return false;
}

} // namespace GameCore::Cache::City
