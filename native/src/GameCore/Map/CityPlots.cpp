#include "Types/SparseVector.inl"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/CityAttributeCache.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYields.hpp"

namespace GameCore::Map {

static CityAttributeCache ms_kCityAttributeCache;

// Linux XP2 RVA 0x2a41830
CityPlots::CityPlots(IInstance* parent)
    : m_Initialized(false), m_pkParent(parent) {
    ms_kCityAttributeCache.Reserve(256);
}

// Linux XP2 RVA 0x2a41870
CityPlots::~CityPlots() {
    ms_kCityAttributeCache.destroy();
}

// Linux XP2 RVA 0x2a41890
const GameEffects::PlotYieldData* CityPlots::GetPlotYieldData(int index) const {
    const auto* plot = m_pkParent->GetPlot(index);
    if (!plot) return nullptr;
    auto* game = Context::Globals::GetGame();
    if (!game->GetGameEffects()) return nullptr;
    const auto& yields = game->GetGameEffects()->GetPlotYields();
    const auto handle = plot->GetCityAttributes().GetPlotYieldEffect();
    return handle ? yields.GetPlotYields(handle) : nullptr;
}

// Linux XP2 RVA 0x2a41900
void CityPlots::RestorePlotYieldData() {
    auto& yields = Context::Globals::GetGame()->GetGameEffects()->GetPlotYields();
    const int count = m_pkParent->GetPlotCount();
    for (int i = 0; i < count; ++i) {
        const auto* plot = m_pkParent->GetPlot(i);
        if (!plot) continue;
        const auto id = plot->GetCityAttributes().GetWorkingCity();
        if (!id.IsValid()) continue;
        const auto* city = Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
        if (!city) continue;
        const auto handle = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
        m_pkParent->EditPlot(i)->EditCityAttributes().SetPlotYieldEffect(handle);
    }
}

// Linux XP2 RVA 0x2a41a10
void CityPlots::RestoreValidDomainData() {
    Context::Globals::GetGame();
    const int count = m_pkParent->GetPlotCount();
    for (int i = 0; i < count; ++i) {
        auto* plot = m_pkParent->EditPlot(i);
        if (plot && plot->HasCityAttributes()) SetValidDomains(plot);
    }
}

// Linux XP2 RVA 0x2a41a80
void CityPlots::SetValidDomains(Plot::Instance* plot) {
    auto& attributes = plot->EditCityAttributes();
    attributes.m_kValues.m_validDomains = 0;
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_SEA))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_SEA, true);
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_LAND))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_LAND, true);
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_HOVER))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_HOVER, true);
    if (IsValidForDomain(plot, DomainTypes::DOMAIN_AIR))
        attributes.SetDomainValid(DomainMask::DOMAIN_MASK_AIR, true);
}

// Linux XP2 RVA 0x2a41b40
bool CityPlots::IsValidForDomain(const Plot::Instance* plot, DomainTypes domain) const {
    bool valid = true;
    switch (domain) {
    case DomainTypes::DOMAIN_SEA:
        if (!plot->IsWater() &&
            (!plot->IsCity() || !plot->IsCoastalLand(1))) valid = false;
        break;
    case DomainTypes::DOMAIN_IMMOBILE:
    case DomainTypes::DOMAIN_HOVER:
        valid = false;
        break;
    case DomainTypes::DOMAIN_LAND:
        valid = !plot->IsWater();
        break;
    case DomainTypes::DOMAIN_AIR:
        break;
    default:
        valid = false;
        break;
    }
    return valid;
}

// Linux XP2 RVA 0x2a41ca0
void CityPlots::SetWorkingCity(PlotCoord location, PlayerTypes player, int cityID) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(player, cityID);
}

// Linux XP2 RVA 0x2a41ce0
void CityPlots::SetWorkingCity(PlotCoord location, const GameCore::Player::CityID& id) {
    if (auto* plot = m_pkParent->EditPlot(location.x, location.y))
        plot->EditCityAttributes().SetWorkingCity(id);
}

// Linux XP2 RVA 0x2a41d20
const City::Instance* CityPlots::GetWorkingCity(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetWorkingCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a41e20
GameCore::Player::CityID CityPlots::GetWorkingCityID(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return m_kEmpty;
    return plot->GetCityAttributes().GetWorkingCity();
}

// Linux XP2 RVA 0x2a41e70
void CityPlots::SetPurchasedByCity(PlotCoord location, PlayerTypes player, int cityID) {
    auto* plot = m_pkParent->EditPlot(location.x, location.y);
    if (!plot) return;
    plot->SetOwner(player, static_cast<unsigned int>(cityID));
    auto* game = Context::Globals::GetGame();
    auto& players = GameCore::Player::Manager::GetInstance();
    if (!players.IsValid(player)) return;
    auto* city = game->GetPlayer(player).GetCities().Find(static_cast<unsigned int>(cityID));
    if (!city) return;
    auto& yields = game->GetGameEffects()->GetPlotYields();
    const auto effect = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
    auto& attributes = plot->EditCityAttributes();
    if (attributes.GetPlotYieldEffect())
        yields.RemovePlotYields(attributes.GetPlotYieldEffect());
    attributes.SetPlotYieldEffect(effect);
    SetValidDomains(plot);
}

// Linux XP2 RVA 0x2a41f70
void CityPlots::SetPurchasedByCity(PlotCoord location, const GameCore::Player::CityID& id) {
    SetPurchasedByCity(location, id.GetOwner(), static_cast<int>(id.GetID()));
}

// Linux XP2 RVA 0x2a41fc0
const City::Instance* CityPlots::GetPurchasedByCity(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetOwningCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a420c0
GameCore::Player::CityID CityPlots::GetPurchasedByCityID(PlotCoord location) const {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return m_kEmpty;
    return plot->GetCityAttributes().GetOwningCity();
}

// Linux XP2 RVA 0x2a42110
uint CityPlots::GetPurchasedPlots(const GameCore::Player::CityID& id, CityPlotArray& output) const {
    for (int i = m_pkParent->GetPlotCount(); i--;) {
        const auto* plot = m_pkParent->GetPlotUnchecked(i);
        if (plot->GetCityAttributes().GetOwningCity() == id) output.push_back(i);
    }
    return output.size();
}

// Linux XP2 RVA 0x2a421b0
void CityPlots::SetPurchasedPlots(const GameCore::Player::CityID& id, const CityPlotArray& plots) {
    auto* game = Context::Globals::GetGame();
    auto* city = game->GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
    if (!city) return;
    auto& yields = game->GetGameEffects()->GetPlotYields();
    for (auto it = plots.begin(); it != plots.end(); ++it) {
        auto* plot = m_pkParent->EditPlot(*it);
        if (!plot) continue;
        if (plot->GetCityAttributes().GetOwningCity() != id) {
            plot->SetOwner(id.GetOwner(), id.GetID());
            plot->EditCityAttributes().SetWorkingCity(id.GetOwner(), id.GetID());
            const auto effect = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
            auto& attributes = plot->EditCityAttributes();
            if (attributes.GetPlotYieldEffect())
                yields.RemovePlotYields(attributes.GetPlotYieldEffect());
            attributes.SetPlotYieldEffect(effect);
            SetValidDomains(plot);
        }
    }
}

// Linux XP2 RVA 0x2a42400
void CityPlots::Clear(const GameCore::Player::CityID& id) {
    const int count = m_pkParent->GetPlotCount();
    int i = count - 1;
    if (count) do {
        auto* plot = m_pkParent->EditPlotUnchecked(i);
        if (plot->GetCityAttributes().GetOwningCity() == id) {
            RemovePlotYields(plot);
            plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
        }
    } while (i--);
}

// Linux XP2 RVA 0x2a424a0
bool CityPlots::RemovePlotYields(Plot::Instance* plot) {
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

// Linux XP2 RVA 0x2a42500
const Plot::CityAttributes& CityPlots::GetAttributes(uint index) {
    if (!ms_kCityAttributeCache.is_element_valid(index)) index = 0;
    return ms_kCityAttributeCache[index].data;
}

// Linux XP2 RVA 0x2a42540
Plot::CityAttributes& CityPlots::EditAttributes(uint index) {
    if (!ms_kCityAttributeCache.is_element_valid(index))
        index = ms_kCityAttributeCache.Alloc();
    return ms_kCityAttributeCache[index].data;
}

// Linux XP2 RVA 0x2a42580
uint CityPlots::AllocateAttributes() {
    return ms_kCityAttributeCache.Alloc();
}

// Linux XP2 RVA 0x2a42590
void CityPlots::DeallocateAttributes(uint index) {
    if (!index || !ms_kCityAttributeCache.is_element_valid(index)) return;
    const auto effect = ms_kCityAttributeCache[index].data.GetPlotYieldEffect();
    if (effect) {
        auto* game = Context::Globals::GetGame();
        auto* effects = game->GetGameEffects();
        if (effects) effects->GetPlotYields().RemovePlotYields(effect);
    }
    ms_kCityAttributeCache.Free(index);
}

// Linux XP2 RVA 0x2a41bb0
bool CityPlots::Initialize() {
    if (!m_Initialized) {
        ms_kCityAttributeCache.clear();
        ms_kCityAttributeCache.Alloc();
        for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
            m_pkParent->EditPlotUnchecked(i)->InitializeCityAttributes();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2a41c30
void CityPlots::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
        m_pkParent->EditPlotUnchecked(i)->ClearCityAttributes();
    ms_kCityAttributeCache.clear();
}

// Linux XP2 RVA 0x2a41da0
City::Instance* CityPlots::EditWorkingCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetWorkingCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a42040
City::Instance* CityPlots::EditPurchasedByCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetOwningCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a42370
void CityPlots::Clear(int x, int) {
    if (auto* plot = m_pkParent->EditPlot(x, x))
        plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}

// Linux XP2 RVA 0x2a423a0
void CityPlots::Clear(const CityPlotArray& plots) {
    for (auto it = plots.begin(); it != plots.end(); ++it)
        if (auto* plot = m_pkParent->EditPlot(*it))
            plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}

} // namespace GameCore::Map
