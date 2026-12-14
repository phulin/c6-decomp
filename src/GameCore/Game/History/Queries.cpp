#include "GameCore/Game/History/Manager.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::history {

// Linux XP2 RVA 0x29dfe50
void Moment::SetOtherCityName(const std::string& value) { other_city_name = value; }

// Linux XP2 RVA 0x29dfe60
void Moment::SetUnitCitizenName(const std::string& value) { unit_citizen_name = value; }

// Linux XP2 RVA 0x29d9f00
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.history_index));
}

// Linux XP2 RVA 0x29d9f20
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.history_index));
}

// Linux XP2 RVA 0x29d9f40
void Manager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.history_index = game.RegisterComponent(name, std::move(factory));
    game.history_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x29d9fc0
std::unique_ptr<Manager> Manager::CreateComponent(eras::GameEras& world,
        const teleport_operations::World& cities, const requirements::RelationQueries& diplomacy,
        VariantKeys& keys) {
    auto manager = std::make_unique<Manager>(world, cities, diplomacy);
    manager->keys = &keys;
    return manager;
}

// Local adapter for component initialization. A standalone manager can take
// the shared variant manager directly through Initialize(VariantKeys&).
void Manager::Initialize() {
    if (!keys) throw std::logic_error("missing history variant keys");
    Initialize(*keys);
}

// Linux XP2 RVA 0x29db0d0
const initialization::Initializer* Manager::GetParent() const { return &eras.game; }

// Linux XP2 RVA 0x29dafc0
initialization::Initializer* Manager::EditParent() { return &eras.game; }

// Linux XP2 RVA 0x29db1b0
bool PlayerMoments::operator()(const Moment& row) const {
    return era == row.GetGameEra() && player == row.GetActingPlayerID();
}

// Linux XP2 RVA 0x29db2c0
bool RivalMoments::operator()(const Moment& row) const {
    if (era != row.GetGameEra() || !player || player->GetID() == row.GetActingPlayerID()) return false;
    const auto& relations = diplomacy.relations;
    return relations.player(player->GetID()).HasMet(row.GetActingPlayerID(), relations);
}

// Linux XP2 RVA 0x29db3e0
bool GlobalMoments::operator()(const Moment& row) const {
    return era == row.GetGameEra();
}

// Linux XP2 RVA 0x29da6d0
void Manager::FindTopMoments(Id limit, std::vector<Moment>& out,
                             const std::function<bool(const Moment&)>& predicate) const {
    out.clear();
    struct Candidate { const Moment* moment; Id score; };
    std::vector<Candidate> candidates;
    for (const auto& moment : moments) {
        if (!predicate(moment) || !definitions.contains(moment.GetType())) continue;
        // XP2 weights the original records with today's definition and player bonus.
        const auto score = GetEraScore(moment.GetType(), moment.GetActingPlayerID());
        if (score > 0) candidates.push_back({&moment, score});
    }
    std::ranges::stable_sort(candidates, std::greater{}, &Candidate::score);
    for (Id i = 0; i < limit && Hash(i) < candidates.size(); ++i)
        out.push_back(*candidates[i].moment);
}

// Linux XP2 RVA 0x29da670
void Manager::FindPlayerTopMoments(Id era, Id player, Id limit, std::vector<Moment>& out) const {
    FindTopMoments(limit, out, PlayerMoments{era, player});
}

// Linux XP2 RVA 0x29da860
void Manager::FindRivalTopMoments(Id era, Id player, Id limit, std::vector<Moment>& out) const {
    const auto* game = GetParent();
    const auto* observer = Hash(player) < game->players.size() ? game->GetPlayer(player) : nullptr;
    FindTopMoments(limit, out, RivalMoments{era, observer, diplomacy});
}

// Linux XP2 RVA 0x29da8f0
void Manager::FindGlobalTopMoments(Id era, Id limit, std::vector<Moment>& out) const {
    FindTopMoments(limit, out, GlobalMoments{era});
}

} // namespace c6::history
