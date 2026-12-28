#pragma once
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "Types/SparseVector.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/CityAttributeCache.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/PlotYields.hpp"
namespace GameCore::Map {
inline bool CityPlots::IsValidForDomain(const Plot::Instance* plot, DomainTypes domain) const {
    switch (domain) {
    case DomainTypes::DOMAIN_SEA:
        if (!plot->IsWater() && (!plot->IsCity() || !plot->IsCoastalLand(1)))
            return false;
        return true;
    case DomainTypes::DOMAIN_LAND:
        return !plot->IsWater();
    case DomainTypes::DOMAIN_AIR:
    case DomainTypes::DOMAIN_HOVER:
        return true;
    default:
        return false;
    }
}
}
namespace GameCore::Map {
inline bool CityPlots::RemovePlotYields(Plot::Instance* plot) {
    auto& attributes = plot->EditCityAttributes();
    const auto effect = attributes.GetPlotYieldEffect();
    if (!effect) return false;
    auto* game = Context::Globals::GetGame();
    auto* effects = game->GetGameEffects();
    if (!effects) return false;
    effects->GetPlotYields().RemovePlotYields(effect);
    attributes.SetPlotYieldEffect(0);
    return true;
}
}
namespace GameCore::Map {
inline City::Instance* CityPlots::EditWorkingCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetWorkingCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}
}
namespace GameCore::Map {
inline City::Instance* CityPlots::EditPurchasedByCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetOwningCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}
}
namespace GameCore::Map {
inline void CityPlots::SetWorkingCity(PlotCoord location, const GameCore::Player::CityID& id) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(id);
}
}
namespace GameCore::Map {
inline void CityPlots::SetPurchasedByCity(PlotCoord location, const GameCore::Player::CityID& id) {
    SetPurchasedByCity(location, id.GetOwner(), static_cast<int>(id.GetID()));
}
}
namespace GameCore::Map {
inline void CityPlots::Clear(int x, int) {
    if (auto* plot = m_pkParent->EditPlot(x, x))
        plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}
}
