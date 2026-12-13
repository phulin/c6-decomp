#pragma once

#include <cstdint>
#include <functional>
#include <list>
#include <optional>
#include <vector>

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

#if 0 // XP2 scaffold
// GameCore::Game::Capabilities::PlayerAllowances
public:
    // XP2 declaration 0x290df70
    ~PlayerAllowances();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Game::Capabilities::Instance
public:
    // No separate body
    Instance();
    // No separate body
    Instance(uint, const GameCore::Game::Capabilities::PlayerAllowances *);
#endif // XP2 scaffold
};

struct InstanceComparator {
    [[nodiscard]] bool operator()(const Instance&, Hash) const noexcept;
    [[nodiscard]] bool operator()(const Instance&, const Instance&) const noexcept;
};

class Manager {
public:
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

#if 0 // XP2 scaffold
// GameCore::Game::Capabilities::Manager
public:
    // No separate body
    Manager(const GameCore::Game::Capabilities::Manager &);
    // No separate body
    GameCore::Game::Capabilities::Manager & operator=(const GameCore::Game::Capabilities::Manager &);
    // XP2 declaration 0x290deb0
    ~Manager();
    // XP2 declaration 0x29657c0  stock game-access
    static const GameCore::Game::Capabilities::Manager & Get();
    // XP2 declaration 0x29658e0
    static const GameCore::Game::Capabilities::Manager & GetInstance();
    // XP2 declaration 0x2965850  stock game-access
    static GameCore::Game::Capabilities::Manager & Edit();
    // XP2 declaration 0x29658f0
    static bool HasInstance();
#endif // XP2 scaffold
};

} // namespace c6::capabilities

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2965910
// DWARF Game_Capabilities.cpp:227; GameCore::Game::Capabilities::Get()
const GameCore::Game::Capabilities::Manager & GameCore::Game::Capabilities::Get();
#endif // XP2 scaffold: outside stock declarations
