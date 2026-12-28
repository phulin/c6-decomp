#pragma once
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkCollection.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/City/Buildings.hpp"
#include "Localization/String.hpp"
namespace GameCore::Cache::City {
inline bool Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    if (const GameCore::City::Instance * pkCity = GameCore::Context::Globals::GetPlayer(m_pkParent->GetOwner()).GetCities().Find(m_pkParent->GetComponentID().GetID()))
        return pkCity->GetBuildings().GetBuildingNameOverride(eBuilding, OutNameLocString);
    return false;
}
}
namespace GameCore::Cache::City {
inline int Buildings::GetNumBuildingsAtLocation(int plot) const {
    auto it = m_kValues.m_aiBuildingLoc.begin();
    auto end = m_kValues.m_aiBuildingLoc.end();
    int count = 0;
    while (it != end) {
        if (*it == plot) ++count;
        ++it;
    }
    return count;
}
}
