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
