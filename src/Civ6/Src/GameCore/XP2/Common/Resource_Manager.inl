#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/HarvestPrerequisite.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
inline bool GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::PlayerTypes ePlayer,
    GameCore::ResourceTypes eResource) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER) return eResource != GameCore::ResourceTypes::NO_RESOURCE;
    return IsResourceVisible(GameCore::Context::Globals::GetPlayer(ePlayer), eResource);
}
inline bool GameCore::Map::Resource::Manager::IsResourceVisible(const GameCore::Player::Instance& kPlayer,
    GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().IsResourceVisible(eResource);
}

inline GameCore::ResourceTypes GameCore::Map::Resource::Manager::GetVisibleResource(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().GetVisibleResource(eResource);
}
