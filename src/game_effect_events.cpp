#include "c6/game_effect_events.hpp"

#include "c6/unit_lifetime.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x2335030
ObjectPool::ObjectPool() : live_{1}, temporary_{-1} {}

// Linux XP2 RVA 0x23350c0
Id ObjectPool::GetNextInstanceId() const { return live_.next; }

// Linux XP2 RVA 0x23350d0
void ObjectPool::SetNextInstanceId(Id id) { live_.next = id; }

// Linux XP2 RVA 0x23289f0
void ObjectPool::ClearObjects() {
    for (auto* index : {&live_, &temporary_}) {
        index->entries.clear();
        index->types.clear();
    }
}

// Linux XP2 RVA 0x23350e0
void ObjectPool::Trim() {
    for (auto* index : {&live_, &temporary_}) {
        for (auto& [_, objects] : index->types) {
            std::erase_if(objects,
                // Linux XP2 RVA 0x23f94b0
                [](const Weak& entry) { return entry.expired(); });
        }
    }
    for (auto* index : {&live_, &temporary_}) {
        std::erase_if(index->entries,
            // Linux XP2 RVA 0x23f94d0
            [](const auto& entry) { return entry.second.expired(); });
    }
}

// Linux XP2 RVA 0x23353a0
Object ObjectPool::Share(Object object) {
    auto& types = object->temporary ? temporary_.types : live_.types;
    if (const auto it = types.find(object->GetTypeId()); it != types.end()) {
        for (const auto& weak : it->second) {
            if (auto found = weak.lock(); found && found->Equal(*object)) return found;
        }
    }
    Append(object);
    return object;
}

// Linux XP2 RVA 0x2335530
void ObjectPool::Append(Object object) {
    auto& index = object->temporary ? temporary_ : live_;
    auto& entries = index.entries;
    auto& objects = index.types[object->GetTypeId()];
    if (entries.size() == entries.capacity() || objects.size() == objects.capacity()) Trim();
    const auto next = std::uint32_t(index.next);
    object->SetInstanceId(index.next);
    entries.emplace_back(Id(object->temporary ? 0u - next : next), object);
    objects.emplace_back(object);
    index.next = Id(object->temporary ? next - 1 : next + 1);
}

// Linux XP2 RVA 0x2335770
Object ObjectPool::FindObject(Id id) const {
    if (id == 0) return {};
    const auto& entries = (id < 0 ? temporary_ : live_).entries;
    const auto key = id < 0 ? Id(0u - std::uint32_t(id)) : id;
    const auto it = std::ranges::lower_bound(entries, key, {}, &Entries::value_type::first);
    return it == entries.end() || it->first != key ? Object{} : it->second.lock();
}

// Linux XP2 RVA 0x23357e0
const ObjectPool::Entries& ObjectPool::GetObjects() const { return live_.entries; }

// Linux XP2 RVA 0x23dfe20
void GameEventHandler::Listen(Unsubscribe handle) {
    handles_.push_back(std::move(handle));
}

GameEventHandler::~GameEventHandler() {
    for (auto it = handles_.rbegin(); it != handles_.rend(); ++it) (*it)();
}

// Linux XP2 RVA 0x238c0a0
Unsubscribe GameEventHandler::WhenUnitMoves(NotificationTarget key, Movement::Callback callback) {
    return unit_events_[key.GetBits()].Subscribe(std::move(callback));
}

// Linux XP2 RVA 0x23e7dd0
Unsubscribe GameEventHandler::WhenPlayerUnitMoves(Id player, Movement::Callback callback) {
    return player_events_[player].Subscribe(std::move(callback));
}

void GameEventHandler::BindMovement(Movement& moved) {
    Listen(moved.Subscribe(
        // Linux XP2 RVA 0x2419f20
        [this](const Unit& unit, PlotCoord from, PlotCoord to) {
            const auto key = unit_lifetime::GetComponentID(unit).GetBits();
            if (auto it = unit_events_.find(key); it != unit_events_.end()) it->second.Emit(unit, from, to);
        }));
    Listen(moved.Subscribe(
        // Linux XP2 RVA 0x241a060
        [this](const Unit& unit, PlotCoord from, PlotCoord to) {
            if (auto it = player_events_.find(unit.GetOwner()); it != player_events_.end())
                it->second.Emit(unit, from, to);
        }));
}

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::GameEventHandler
// XP2 pending 0x23de2b0
c6::modifiers::GameEventHandler::GameEventHandler(GameEffects::Instance & gameEffects) {
    throw "TODO: reconstruct 0x23de2b0";
}
// XP2 pending 0x23e7cf0
c6::modifiers::GameEventHandler::~GameEventHandler() {
    throw "TODO: reconstruct 0x23e7cf0";
}
// XP2 pending 0x23e6aa0
void c6::modifiers::GameEventHandler::OnAllianceLeveled_ReapplyGameEffects(GameCore::Player::Instance & playera, GameCore::Player::Instance & playerb, int newLevel) {
    throw "TODO: reconstruct 0x23e6aa0";
}
// XP2 pending 0x23e6580
void c6::modifiers::GameEventHandler::OnAllianceStarted_AttachGameEffects(const GameEffects::AllianceReference & alliance) {
    throw "TODO: reconstruct 0x23e6580";
}
// XP2 pending 0x23e68c0
void c6::modifiers::GameEventHandler::OnAllianceEnded_DetachGameEffects(const GameEffects::AllianceReference & alliance) {
    throw "TODO: reconstruct 0x23e68c0";
}
// XP2 pending 0x23e2a80
void c6::modifiers::GameEventHandler::OnPlayerInitialized_AttachGameEffects(const GameEffects::PlayerReference & player) {
    throw "TODO: reconstruct 0x23e2a80";
}
// XP2 pending 0x23e2db0
void c6::modifiers::GameEventHandler::OnPlayerAgendaAdded_AttachGameEffects(const GameEffects::PlayerReference & player, GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility) {
    throw "TODO: reconstruct 0x23e2db0";
}
// XP2 pending 0x23e3490
void c6::modifiers::GameEventHandler::OnGameStarted_AttachGameEffects() {
    throw "TODO: reconstruct 0x23e3490";
}
// XP2 pending 0x23e5370
void c6::modifiers::GameEventHandler::OnGreatPersonActivated_AttachGameEffects(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes greatPerson) {
    throw "TODO: reconstruct 0x23e5370";
}
// XP2 pending 0x23e6ff0
void c6::modifiers::GameEventHandler::OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient) {
    throw "TODO: reconstruct 0x23e6ff0";
}
// XP2 pending 0x23e72c0
void c6::modifiers::GameEventHandler::OnPlotAnnexed_ReapplyGameEffects(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, GameCore::Map::Plot::Instance * pkPlot, GameCore::Player::CityID oldCityId) {
    throw "TODO: reconstruct 0x23e72c0";
}
// XP2 pending 0x23e77a0
void c6::modifiers::GameEventHandler::OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork) {
    throw "TODO: reconstruct 0x23e77a0";
}
// XP2 pending 0x23e7a70
void c6::modifiers::GameEventHandler::OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork) {
    throw "TODO: reconstruct 0x23e7a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ObjectPool
// XP2 pending 0x2335090
c6::modifiers::ObjectPool::~ObjectPool() {
    throw "TODO: reconstruct 0x2335090";
}
#endif // XP2 scaffold
