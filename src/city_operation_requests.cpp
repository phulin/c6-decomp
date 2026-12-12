#include "c6/city_operation_requests.hpp"

#include "c6/turn.hpp"

namespace c6 {

// Linux XP2 RVA 0x271c960
bool CachedTurn::IsTurnActive() const {
    return active;
}

// Linux XP2 RVA 0x27e3260
bool CachedTurn::CanUnreadyTurn() const {
    if (static_cast<std::uint32_t>(owner) >= turns.players.size()) return false;
    const auto& player = turns.players[owner];
    return player.valid && player.CanUnreadyTurn(turns.GetPhaseTurnMode(), turns.IsTurnProcessing());
}

namespace city_operations {

// Linux XP2 RVA 0x2d21840
std::string_view Message::GetInstanceName() {
    return "CityOperation";
}

// Linux XP2 RVA 0x2d215b0
Message::Message() : type(0x7ce9adc2), name(GetInstanceName()) {}

// Linux XP2 RVA 0x2d21610
Message::Message(Id player, Hash id, const BuildRequest& order) : Message() {
    Init(player, id, order);
}

// Linux XP2 RVA 0x2d218a0
std::unique_ptr<Message> Message::CreateMessage() {
    return std::make_unique<Message>();
}

// Linux XP2 RVA 0x2d21680
void Message::Init(Id player, Hash id, const BuildRequest& order) {
    owner = player;
    city = id;
    request = order;
}

// Linux XP2 RVA 0x2d21910
bool Message::GetUnreadiesTurn() const {
    return true;
}

// Linux XP2 RVA 0x2d216b0
void Message::Execute(const Cache& cache) const {
    if (!cache.bound(owner)) return;
    auto* queue = cache.find(city);
    if (!queue) return;
    cache.manager.Add(*queue, request, static_cast<BuildInsertMode>(0));
    cache.update_blocking(owner);
}

bool Cache::bound(Id id) const {
    return Hash(id) < 64 && id == manager.owner;
}

// Linux XP2 RVA 0x271c4b0
bool Cache::CanStartOperation(Id owner, Hash city, Hash operation, const BuildFields& fields,
                              bool preview, ProductionDiagnostics* results) const {
    if (!bound(owner)) return false;
    auto* queue = find(city);
    if (!queue) return false;
    BuildRequest request;
    if (!manager.MakeRequest(operation, *queue, map, fields, request)) return false;
    if (lock) lock(true);
    struct Unlock {
        const std::function<void(bool)>& lock;
        ~Unlock() { if (lock) lock(false); }
    } guard{lock};
    return manager.CanStart(*queue, request, preview, results);
}

void Cache::send(Hash city, Hash operation, const BuildFields& fields) const {
    BuildRequest request;
    if (!manager.MakeRequest(operation, definitions, map, fields, request)) return;
    Message message;
    message.Init(manager.owner, city, request);
    broadcast(message);
}

// Linux XP2 RVA 0x271c5c0
void Cache::RequestOperation(Id owner, Hash city, Hash operation, const BuildFields& fields) const {
    if (!bound(owner) || (!player.IsTurnActive() && !player.CanUnreadyTurn())) return;
    send(city, operation, fields);
}

// Linux XP2 RVA 0x2c7bf20
bool CityOperations::CanStart(Id owner, Hash city, Hash operation, const BuildFields& fields,
                              bool preview, ProductionDiagnostics* results) const {
    if (!cache.bound(owner)) return false;
    auto* queue = cache.find(city);
    if (!queue) return false;
    BuildRequest request;
    return cache.manager.MakeRequest(operation, *queue, cache.map, fields, request) &&
           cache.manager.CanStart(*queue, request, preview, results);
}

// Linux XP2 RVA 0x2c7c010
void CityOperations::Request(Id owner, Hash city, Hash operation, const BuildFields& fields) const {
    if (cache.bound(owner) && cache.player.IsTurnActive()) cache.send(city, operation, fields);
}

// Linux XP2 RVA 0x2c7e2d0
void RequestCityOperation(const Cache& cache, Id owner, Hash city, Hash operation, const BuildFields& fields) {
    if (operation == CityBuildOperation::hash) cache.RequestOperation(owner, city, operation, fields);
}

} // namespace city_operations
} // namespace c6
