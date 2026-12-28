#pragma once
#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "fastdelegate/MakeDelegate.inl"
namespace GameCore::Unit::Commands {
inline void HeroCreateRandomResource::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroCreateRandomResource* HeroCreateRandomResource::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.cpp",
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
