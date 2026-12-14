#include "c6/requirements/requirements_player_has_feature.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/requirements/player.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2381a40
void PlayerHasFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

void PlayerHasFeature::Disconnect() {
    for (auto* handle : {&m_OnFeaturePlacedHandle, &m_OnFeatureRemovedHandle, &m_OnPlotAnnexedHandle}) {
        if (auto stop = std::exchange(*handle, {})) stop();
    }
}

// Linux XP2 RVA 0x2381cd0
// Linux XP2 RVA 0x2381d80
PlayerHasFeature::~PlayerHasFeature() { Disconnect(); }

void PlayerHasFeature::Bind(const PlayerQueries& players, const CityQueries& cities) {
    Disconnect();
    players_ = &players;
    cities_ = &cities;
}

const initialization::Player* PlayerHasFeature::Subject() const {
    if (!players_) return nullptr;
    const auto id = players_->interface_id(GetSubject());
    const auto* view = id ? players_->player(*id) : nullptr;
    return view ? &view->player : nullptr;
}

// Linux XP2 RVA 0x2381a50
bool PlayerHasFeature::OnInitialize(const Parameters& parameters) {
    Disconnect();
    const auto* player = Subject();
    if (!player || !cities_->plots) return false;
    modifiers::ArgumentProcessor args(parameters.definition->GetArguments(), {});
    m_PlayerId = player->GetID();
    m_Feature = -1;
    std::string type;
    if (args.TryGetValue("FeatureType", type)) {
        const auto& rows = cities_->plots->defs.features;
        for (std::int32_t i = 0; i < std::ssize(rows); ++i) {
            if (rows[i].name == type) {
                m_Feature = i;
                break;
            }
        }
    }
    if (m_Feature == -1 || m_PlayerId == -1) return true;
    auto& signals = cities_->signals;
    m_OnFeaturePlacedHandle = signals.feature_placed.Subscribe(
        // Linux XP2 RVA 0x2402120
        [this](const Map::Plot* plot, std::int32_t feature) { OnFeatureChanged(plot, feature); });
    m_OnFeatureRemovedHandle = signals.feature_removed.Subscribe(
        // Linux XP2 RVA 0x2402200
        [this](const Map::Plot* plot, std::int32_t feature) { OnFeatureChanged(plot, feature); });
    m_OnPlotAnnexedHandle = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x2402300
        [this](std::int32_t, const CityView*, const Map::Plot* plot, WorkerCityID) {
            if (plot) OnFeatureChanged(plot, teleport_operations::GetFeatureType(cities_->plots->plots.at(plot->index)));
        });
    return true;
}

// Linux XP2 RVA 0x2381da0
State PlayerHasFeature::Test() {
    const auto* player = Subject();
    if (!player || !cities_->world || !cities_->plots) return NotMet;
    const auto& owners = cities_->world->cities.players;
    const auto owner = owners.find(player->GetID());
    if (owner == owners.end()) return NotMet;
    const auto& rules = *cities_->plots;
    for (const auto& [id, city] : owner->second.cities) {
        std::vector<std::int32_t> purchased;
        const auto key = city.GetComponentID();
        cities_->world->GetPurchasedPlots({key.GetOwner(), key.GetID()}, purchased);
        for (const auto index : purchased) {
            if (rules.map.GetPlot(index) && teleport_operations::GetFeatureType(rules.plots.at(index)) == m_Feature)
                return Met;
        }
    }
    return NotMet;
}

// Linux XP2 RVA 0x2381f40
void PlayerHasFeature::OnFeatureChanged(const Map::Plot* plot, std::int32_t feature) {
    if (m_Feature == feature && plot && cities_->plots->plots.at(plot->index).GetOwner() == m_PlayerId)
        Invalidate();
}

} // namespace c6::requirements
