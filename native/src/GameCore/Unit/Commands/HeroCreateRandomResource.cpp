#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84b60
void HeroCreateRandomResource::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d84be0
HeroCreateRandomResource* HeroCreateRandomResource::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.cpp",
        34, 51, 0) HeroCreateRandomResource();
}

// Linux XP2 RVA 0x2d84c50
HeroCreateRandomResource::HeroCreateRandomResource() {
    m_uiCommandTypeHash = Types::CREATE_RANDOM_RESOURCE;
    Initialize();
}

// Linux XP2 RVA 0x2d84f00
bool HeroCreateRandomResource::ResourceIsValidAtTarget(const Definition::Resource* resource,
                                                      const Map::Plot::Instance* plot) {
    if (!resource) return false;
    if (resource->GetResourceClassTypeHash() != 0xa3fcd07bu &&
        resource->GetResourceClassTypeHash() != 0xa9f06a65u) return false;
    if (resource->GetFrequency() <= 0 && resource->GetSeaFrequency() <= 0) return false;
    const auto* map = Context::Globals::GetMap();
    return map && map->GetResourceBuilder().CanHaveResource(
        plot, static_cast<ResourceTypes>(resource->GetCollectionIndex()), false);
}

} // namespace GameCore::Unit::Commands
