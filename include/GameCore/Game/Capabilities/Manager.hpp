#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>
#include <list>
#include <optional>
#include <vector>

namespace Simulation::Components { struct Context; }
namespace GameCore::Configuration::Game { struct Instance; }

namespace Simulation::Capabilities {

using Int = std::int32_t;
using Hash = std::uint32_t;

// Resolved results of the GameCapabilities count and Types join. The count
// only controls reservation. A missing result prevents loading either way.
struct Rules {
    std::vector<Hash> hashes{};
    std::optional<Int> count = static_cast<Int>(hashes.size());
    bool rows_available = true;
};

}

namespace GameCore::Game::Capabilities {

class PlayerAllowances {
public:
    PlayerAllowances();
    PlayerAllowances(const PlayerAllowances&);
    [[nodiscard]] Simulation::Capabilities::Int Get(Simulation::Capabilities::Int player) const noexcept;
    void Set(Simulation::Capabilities::Int player, Simulation::Capabilities::Int allowance) noexcept;
    void ClearTo(std::uint32_t count, Simulation::Capabilities::Int allowance);
    [[nodiscard]] bool operator==(const PlayerAllowances&) const noexcept;

private:
    std::vector<Simulation::Capabilities::Int> values_;

public:
    // XP2 declaration 0x290df70
    void Destruct();
};

} // namespace GameCore::Game::Capabilities

namespace Simulation::Capabilities {

class Instance {
public:
    Instance(Hash type) noexcept;
    [[nodiscard]] Hash GetType() const noexcept;
    void SetAllowances(const GameCore::Game::Capabilities::PlayerAllowances* allowances) noexcept;
    [[nodiscard]] Int GetAllowance(Int player) const noexcept;
    [[nodiscard]] bool operator<(const Instance&) const noexcept;

private:
    Hash type_;
    const GameCore::Game::Capabilities::PlayerAllowances* allowances_ = nullptr;

};

struct InstanceComparator {
    [[nodiscard]] bool operator()(const Instance&, Hash) const noexcept;
    [[nodiscard]] bool operator()(const Instance&, const Instance&) const noexcept;
};

}

namespace GameCore::Game::Capabilities {

class Manager {
public:
    static const Manager& Get(const Simulation::Components::Context*);
    static Manager& Edit(Simulation::Components::Context*);
    explicit Manager(const Simulation::Capabilities::Rules* rules = nullptr);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;

    // Bound engine utility. The callback must not mutate the manager or
    // configuration during a refresh. An empty callback means no utility.
    std::function<Simulation::Capabilities::Int(Simulation::Capabilities::Int player, Simulation::Capabilities::Hash type)> engine{};

    void Initialize(const Simulation::Capabilities::Rules* rules);
    // Local convenience for resolved rules supplied by value.
    void Initialize(const Simulation::Capabilities::Rules& rules) { Initialize(&rules); }
    void Initialize(const GameCore::Configuration::Game::Instance&);
    void IntializePlayerAllowances(const GameCore::Configuration::Game::Instance&);
    [[nodiscard]] const PlayerAllowances* GetSharedAllowance(const PlayerAllowances&);
    [[nodiscard]] bool HasCapability(const char* name) const;
    [[nodiscard]] bool HasCapability(Simulation::Capabilities::Hash type) const;
    [[nodiscard]] Simulation::Capabilities::Int GetAllowance(Simulation::Capabilities::Int player, const char* name) const;
    [[nodiscard]] Simulation::Capabilities::Int GetAllowance(Simulation::Capabilities::Int player, Simulation::Capabilities::Hash type) const;

private:
    std::vector<Simulation::Capabilities::Instance> instances_;
    std::list<PlayerAllowances> shared_;

public:
    // XP2 declaration 0x290deb0
    void Destruct();
    static const GameCore::Game::Capabilities::Manager & GetInstance();
    static bool HasInstance();
};

} // namespace GameCore::Game::Capabilities

namespace Simulation::Capabilities {

const GameCore::Game::Capabilities::Manager& Get(const Components::Context*);

} // namespace Simulation::Capabilities
