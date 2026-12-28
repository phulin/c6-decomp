#pragma once
#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/IInstanceCoordinates.inl"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroDestroyDevelopment::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroDestroyDevelopment* HeroDestroyDevelopment::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.cpp",
        36, 51, 0) HeroDestroyDevelopment();
}
}
namespace GameCore::Unit::Commands {
inline HeroDestroyDevelopment::HeroDestroyDevelopment() {
    m_uiCommandTypeHash = Types::DESTROY_DEVELOPMENT;
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline void HeroDestroyDevelopment::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;

    auto* district = GameCore::City::CManager::EditDistrictAt(plot->GetLocation());
    if (!district) return;

    GameCore::City::BuildingTypeArray buildings;
    city->EditBuildings().GetBuildingsAtLocation(plot->GetIndex(), buildings);
    for (auto building : buildings) city->EditBuildings().RemoveBuilding(building);

    city->EditDistricts().SetPillaged(district->GetType(), district->GetLocation(), true,
                                      pkUnit->GetOwner(), static_cast<GameCore::CityTransferTypes>(-1));
    GameCore::Reporting::Event::Send(
        0x4d091d3d, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}
}
