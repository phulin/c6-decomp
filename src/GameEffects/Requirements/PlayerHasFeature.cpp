#include "GameCore/City/Instance.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Requirements/PlayerHasFeature.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/Player.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameEffects::Requirements {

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

void PlayerHasFeature::Bind(const Simulation::Requirements::PlayerQueries& players, const Simulation::Requirements::CityQueries& cities) {
    Disconnect();
    players_ = &players;
    cities_ = &cities;
}

const GameCore::Player::Instance* PlayerHasFeature::Subject() const {
    if (!players_) return nullptr;
    const auto id = players_->interface_id(GetSubject());
    const auto* view = id ? players_->player(*id) : nullptr;
    return view ? &view->player : nullptr;
}

// Linux XP2 RVA 0x2381a50
bool PlayerHasFeature::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Disconnect();
    const auto* player = Subject();
    if (!player || !cities_->plots) return false;
    GameEffects::ArgumentProcessor args(parameters.definition->GetArguments(), {});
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
        [this](const GameCore::Map::IInstance::Plot* plot, std::int32_t feature) { OnFeatureChanged(plot, feature); });
    m_OnFeatureRemovedHandle = signals.feature_removed.Subscribe(
        // Linux XP2 RVA 0x2402200
        [this](const GameCore::Map::IInstance::Plot* plot, std::int32_t feature) { OnFeatureChanged(plot, feature); });
    m_OnPlotAnnexedHandle = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x2402300
        [this](std::int32_t, const Simulation::Requirements::CityView*, const GameCore::Map::IInstance::Plot* plot, Simulation::WorkerCityID) {
            if (plot) OnFeatureChanged(plot, Simulation::TeleportOperations::GetFeatureType(cities_->plots->plots.at(plot->index)));
        });
    return true;
}

// Linux XP2 RVA 0x2381da0
GameEffects::RequirementState PlayerHasFeature::Test() {
    const auto* player = Subject();
    if (!player || !cities_->world || !cities_->plots) return GameEffects::RequirementState::NotMet;
    const auto& owners = cities_->world->cities.players;
    const auto owner = owners.find(player->GetID());
    if (owner == owners.end()) return GameEffects::RequirementState::NotMet;
    const auto& rules = *cities_->plots;
    for (const auto& [id, city] : owner->second.cities) {
        std::vector<std::int32_t> purchased;
        const auto key = city.GetComponentID();
        cities_->world->GetPurchasedPlots({int(key.GetOwner()), key.GetID()}, purchased);
        for (const auto index : purchased) {
            if (rules.map.GetPlot(index) && Simulation::TeleportOperations::GetFeatureType(rules.plots.at(index)) == m_Feature)
                return GameEffects::RequirementState::Met;
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2381f40
void PlayerHasFeature::OnFeatureChanged(const GameCore::Map::IInstance::Plot* plot, std::int32_t feature) {
    if (m_Feature == feature && plot && cities_->plots->plots.at(plot->index).GetOwner() == m_PlayerId)
        Invalidate();
}

} // namespace GameEffects::Requirements
