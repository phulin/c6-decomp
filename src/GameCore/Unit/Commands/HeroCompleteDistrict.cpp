#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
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
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroCompleteDistrict.cpp.h"

namespace GameCore::Unit::Commands {











} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroCompleteDistrict::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;

    const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
    if (!district) return;

    if (district->GetType() == static_cast<GameCore::DistrictTypes>(-1)) return;

    city->EditBuildQueue().CreateDistrict(district->GetType(), location, 100);

    GameCore::Reporting::Event::Send(
        0x81748a58u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
