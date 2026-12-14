#pragma once

#include "xp2/types.hpp"

#include <cstdint>
#include <functional>
#include <list>
#include <optional>
#include <vector>

namespace c6::components { struct Context; }
namespace c6::initialization { struct Configuration; }

namespace c6::capabilities {

using Int = std::int32_t;
using Hash = std::uint32_t;

// Resolved results of the GameCapabilities count and Types join. The count
// only controls reservation. A missing result prevents loading either way.
struct Rules {
    std::vector<Hash> hashes{};
    std::optional<Int> count = static_cast<Int>(hashes.size());
    bool rows_available = true;
};

class PlayerAllowances {
public:
    PlayerAllowances();
    PlayerAllowances(const PlayerAllowances&);
    [[nodiscard]] Int Get(Int player) const noexcept;
    void Set(Int player, Int allowance) noexcept;
    void ClearTo(std::uint32_t count, Int allowance);
    [[nodiscard]] bool operator==(const PlayerAllowances&) const noexcept;

private:
    std::vector<Int> values_;

public:
    // XP2 declaration 0x290df70
    void Destruct();
};

class Instance {
public:
    Instance(Hash type) noexcept;
    [[nodiscard]] Hash GetType() const noexcept;
    void SetAllowances(const PlayerAllowances* allowances) noexcept;
    [[nodiscard]] Int GetAllowance(Int player) const noexcept;
    [[nodiscard]] bool operator<(const Instance&) const noexcept;

private:
    Hash type_;
    const PlayerAllowances* allowances_ = nullptr;

};

struct InstanceComparator {
    [[nodiscard]] bool operator()(const Instance&, Hash) const noexcept;
    [[nodiscard]] bool operator()(const Instance&, const Instance&) const noexcept;
};

class Manager {
public:
    static const Manager& Get(const components::Context*);
    static Manager& Edit(components::Context*);
    explicit Manager(const Rules* rules = nullptr);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;

    // Bound engine utility. The callback must not mutate the manager or
    // configuration during a refresh. An empty callback means no utility.
    std::function<Int(Int player, Hash type)> engine{};

    void Initialize(const Rules* rules);
    // Local convenience for resolved rules supplied by value.
    void Initialize(const Rules& rules) { Initialize(&rules); }
    void Initialize(const initialization::Configuration&);
    void IntializePlayerAllowances(const initialization::Configuration&);
    [[nodiscard]] const PlayerAllowances* GetSharedAllowance(const PlayerAllowances&);
    [[nodiscard]] bool HasCapability(const char* name) const;
    [[nodiscard]] bool HasCapability(Hash type) const;
    [[nodiscard]] Int GetAllowance(Int player, const char* name) const;
    [[nodiscard]] Int GetAllowance(Int player, Hash type) const;

private:
    std::vector<Instance> instances_;
    std::list<PlayerAllowances> shared_;

public:
    // XP2 declaration 0x290deb0
    void Destruct();
    // XP2 declaration 0x29658e0
    static const GameCore::Game::Capabilities::Manager & GetInstance();
    // XP2 declaration 0x29658f0
    static bool HasInstance();
};

const Manager& Get(const components::Context*);

} // namespace c6::capabilities
