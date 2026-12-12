#pragma once

#include "c6/production.hpp"

#include <functional>
#include <string_view>

namespace c6 {

struct CachedTurn {
    const Processor& turns;
    std::int32_t owner;
    bool active = false;
    [[nodiscard]] bool IsTurnActive() const;
    [[nodiscard]] bool CanUnreadyTurn() const;
};

namespace city_operations {
using Id = std::int32_t;
using Hash = std::uint32_t;

struct Cache;
struct Message {
    Hash type;
    std::string_view name;
    Id owner = -1;
    Hash city = UINT32_MAX;
    BuildRequest request{};

    Message();
    Message(Id, Hash, const BuildRequest&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<Message> CreateMessage();
    void Init(Id, Hash, const BuildRequest&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void Execute(const Cache&) const;
};

// The city manager is bound to one owner. Sending uses the shared definition
// tables even if the requested city is no longer present.
struct Cache {
    CityOperationManager& manager;
    const Map& map;
    const CityBuildQueue& definitions;
    CachedTurn player{manager.turns, manager.owner};
    std::function<CityBuildQueue*(Hash)> find{};
    std::function<void(const Message&)> broadcast{};
    std::function<void(Id)> update_blocking{};
    std::function<void(bool)> lock{};

    [[nodiscard]] bool CanStartOperation(Id, Hash city, Hash operation, const BuildFields&,
                                         bool preview, ProductionDiagnostics* = nullptr) const;
    void RequestOperation(Id, Hash city, Hash operation, const BuildFields&) const;
    [[nodiscard]] bool bound(Id id) const;
    void send(Hash city, Hash operation, const BuildFields&) const;
};

struct CityOperations {
    const Cache& cache;
    [[nodiscard]] bool CanStart(Id, Hash city, Hash operation, const BuildFields&,
                                bool preview, ProductionDiagnostics* = nullptr) const;
    void Request(Id, Hash city, Hash operation, const BuildFields&) const;
};

void RequestCityOperation(const Cache&, Id, Hash city, Hash operation, const BuildFields&);

} // namespace city_operations
} // namespace c6
