#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameEffects/Collections/PlayerImprovements.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {
namespace ev = Simulation::Modifiers::Events;

// Linux XP2 RVA 0x23418a0
const char* PlayerImprovements::GetTypeName() { return "COLLECTION_PLAYER_IMPROVEMENTS"; }

// Linux XP2 RVA 0x23418b0
void PlayerImprovements::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2463180
PlayerImprovements::PlayerImprovements(ev::SocietyBindings& data) : data_(data) {}

// Linux XP2 RVA 0x2341790
// Linux XP2 RVA 0x2341880
PlayerImprovements::~PlayerImprovements() { Disconnect(); }

void PlayerImprovements::Disconnect() {
    for (auto& handle : handles_)
        if (auto stop = std::exchange(handle, {})) stop();
}

// Linux XP2 RVA 0x23418c0
bool PlayerImprovements::GetItems(Simulation::Modifiers::Objects& items) {
    const auto* owner = dynamic_cast<const ev::PlayerInterface*>(GetOwner().get());
    if (!owner) return false;
    const auto* player = owner->GetPlayer();
    if (!player) return true;
    const auto it = data_.builder.players.find(player->GetID());
    if (it == data_.builder.players.end()) return true;
    const auto& plots = data_.objects.plots;
    for (const auto id : it->second.Plots()) {
        const auto* plot = plots.map.GetPlot(id);
        if (!plot) continue;
        const auto& tile = plots.plots.at(plot->index);
        if (tile.GetImprovementType() == -1 || tile.IsImprovementPillaged()) continue;
        items.push_back(ev::MakeObject(data_.objects,
            GameEffects::ImprovementReference(data_.objects.world, plot, tile.GetImprovementType())));
    }
    return true;
}

// Linux XP2 RVA 0x2341a30
bool PlayerImprovements::OnInitialize() {
    Disconnect();
    const auto* owner = dynamic_cast<const ev::PlayerInterface*>(GetOwner().get());
    if (!owner) return false;
    auto& signals = data_.Signals();
    const auto player = int(owner->GetPlayerId());
    handles_[0] = signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x23fb9b0
        [this, player](const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& params) {
            if (int(params.m_eBuilder) == player)
                AddItem(ev::MakeObject(data_.objects, GameEffects::ImprovementReference(data_.objects.world, plot, int(params.m_eType))));
        });
    handles_[1] = signals.improvement_pillaged.Subscribe(
        // Linux XP2 RVA 0x23fbaf0
        [this, player](const GameCore::Map::IInstance::Plot* plot, int type) {
            if (data_.objects.world.plots.at(plot->index).GetImprovementOwner() == player)
                RemoveItem(ev::MakeObject(data_.objects, GameEffects::ImprovementReference(data_.objects.world, plot, type)));
        });
    handles_[2] = signals.improvement_repaired.Subscribe(
        // Linux XP2 RVA 0x23fbc40
        [this, player](const GameCore::Map::IInstance::Plot* plot, int type) {
            if (data_.objects.world.plots.at(plot->index).GetImprovementOwner() == player)
                AddItem(ev::MakeObject(data_.objects, GameEffects::ImprovementReference(data_.objects.world, plot, type)));
        });
    handles_[3] = signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fbd90
        [this, player](const GameCore::Map::IInstance::Plot* plot, int previous, int type, bool pillaged) {
            if (player == previous && !pillaged)
                RemoveItem(ev::MakeObject(data_.objects, GameEffects::ImprovementReference(data_.objects.world, plot, type)));
        });
    handles_[4] = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x23fbef0
        [this, player](int, ev::City*, const GameCore::Map::IInstance::Plot* plot, Simulation::WorkerCityID) {
            if (data_.objects.world.plots.at(plot->index).GetImprovementOwner() != player) return;
            const auto& tile = data_.objects.plots.plots.at(plot->index);
            if (tile.GetImprovementType() != -1 && !tile.IsImprovementPillaged())
                AddItem(ev::MakeObject(data_.objects, GameEffects::ImprovementReference(data_.objects.world, plot, tile.GetImprovementType())));
        });
    return true;
}

} // namespace GameEffects::Collections
