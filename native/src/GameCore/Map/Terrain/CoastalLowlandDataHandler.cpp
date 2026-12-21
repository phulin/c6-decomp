#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/CManager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2df22f0
Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) : CoastalLowlandDataModel(pkParent, kParentArchive) {}

// Linux XP2 RVA 0x2df2660
GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataHandler::EditList() {
    return m_aCoastalLowlands.edit();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2df1f50
const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::GetParent() const {
    return *static_cast<HandlerParentType*>(m_pkParent);
}

// Linux XP2 RVA 0x2df1f70
GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::EditParent() {
    return *static_cast<HandlerParentType*>(m_pkParent);
}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dee610
CoastalLowland * CoastalLowlandDataHandler::EditCoastalLowLand(int iPlotIndex) {
    for (auto& plot : m_aCoastalLowlands.edit())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}

// Linux XP2 RVA 0x2defd80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::City::Instance * pkCity) {
    if (!pkCity) return;

    auto cityID = pkCity->GetComponentID();
    auto& lowlands = Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2df1d10
    auto visit = [&lowlands, cityID](GameCore::PlotCoord location) {
        const auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(location);
        if (!plot || !(plot->GetCityAttributes().GetOwningCity() == cityID)) return;

        if (lowlands.IsFlooded(plot->GetIndex())) lowlands.SetFlooded(plot->GetIndex(), false);
    };
    lowlands.EnumerateCityCoastalLowlands(cityID, visit);
}

// Linux XP2 RVA 0x2defe80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    ClearCoastalFlooding(City::CManager::GetCity(kCityID));
}

} // namespace GameCore::Map::Terrain
