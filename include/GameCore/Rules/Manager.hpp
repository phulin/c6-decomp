#pragma once

#include "Simulation/Rule.hpp"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace Simulation::Builder { struct Planting; }
namespace Simulation::DistrictConstruction { struct World; }
namespace Simulation::SkipTurn { struct Effects; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::Components {

// Supply the live worlds before registering built-in rules. They outlive the manager.
struct RuleWorld {
    const Builder::Planting* planting = nullptr;
    const DistrictConstruction::World* sites = nullptr;
    GameCore::Unit::Manager* units = nullptr;
    SkipTurn::Effects* reports = nullptr;
    const GameCore::Map::Improvement::Yields* plots = nullptr;
};

} // namespace Simulation::Components

namespace GameCore::Rules {

struct Manager {
    using Creator = std::function<Simulation::Components::Component*(
        const std::shared_ptr<Simulation::Components::RuleSlot>&)>;

    struct Entry {
        std::shared_ptr<Simulation::Components::RuleSlot> slot;
        Simulation::Components::Hash hash = 0;
        std::string name;
        Creator create;

        // Linux XP2 RVA 0x2bec7e0
        Entry() = default;
        // Linux XP2 RVA 0x2bec810
        ~Entry() = default;
        // Linux XP2 RVA 0x2becd80
        Entry(const Entry&) = default;
        // Linux XP2 RVA 0x2becb40
        Entry(Entry&&) noexcept = default;

        [[nodiscard]] Simulation::Components::Component* GetInstance() const;
    };

    // Linux XP2 RVA 0x2bec830
    Manager() = default;
    virtual ~Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    static void Create(Simulation::Components::Game&);
    static Manager& Get(Simulation::Components::Game&);
    static void Set(Simulation::Components::Game&, Manager* owned);
    Simulation::Components::RuleWorld world;
    std::vector<Entry> entries;
    void Register(const char*, Simulation::Components::Factory);
    [[nodiscard]] Simulation::Components::Component* GetRules(Simulation::Components::Hash) const;
    void CreateRules();
    void InitializeRules();
    void InitializePostLoad();
    void UninitializeRules();
    void Initialize();
    void Uninitialize();
};

} // namespace GameCore::Rules
