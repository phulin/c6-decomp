#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
namespace GameCore::Unit::Commands {
inline void HeroCreateRandomResource::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroCreateRandomResource* HeroCreateRandomResource::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_CreateRandomResource.cpp"),
        34, 51, 0) HeroCreateRandomResource();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroCreateRandomResource::ResourceIsValidAtTarget(const Definition::Resource* resource,
                                                      const Map::Plot::Instance* plot) {
    if (!resource) return false;
    if (resource->GetResourceClassTypeHash() != 0xa3fcd07bu &&
        resource->GetResourceClassTypeHash() != 0xa9f06a65u) return false;
    if (resource->GetFrequency() <= 0 && resource->GetSeaFrequency() <= 0) return false;
    const auto* map = Context::Globals::GetMap();
    return map && map->GetResourceBuilder().CanHaveResource(
        plot, static_cast<ResourceTypes>(resource->GetCollectionIndex()), false);
}
}
namespace GameCore::Unit::Commands {
inline HeroCreateRandomResource::HeroCreateRandomResource() {
    m_uiCommandTypeHash = Types::CREATE_RANDOM_RESOURCE;
    Initialize();
}
}
