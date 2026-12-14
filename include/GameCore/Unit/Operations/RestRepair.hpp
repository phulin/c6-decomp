#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Yields.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Activation.hpp"

namespace Simulation::RestRepair {

namespace ops = SkipTurn;

struct District {
    const DistrictYields& yields;
    bool allows_holy_city;
    const CityYields* city = nullptr;

    [[nodiscard]] std::int32_t GetYieldIncludingBuildings(std::int32_t yield) const;
};

[[nodiscard]] std::int32_t GetReligionHealRate(const GameCore::Map::IInstance&, std::span<const District>,
                                                PlotCoord plot, std::int32_t multiplier = 3);

// One player's live activation records and operation inputs. Religious plot
// values default to TurnUnit::healing at the current location only.
struct Rules {
    UnitStart& start;
    std::function<bool(const TurnUnit&)> is_great_person;
    std::function<Combat::HealingContext(PlotCoord)> religious_plot{};
    std::int32_t fortify_max = 2;
    GameCore::Unit::HealthModifiers land{5, 10, 15}, naval{0, 0, 20};
};

}

namespace GameCore::Unit::Operations {

struct RestRepair : BaseHandler {
    static std::unique_ptr<RestRepair> Create(const Simulation::RestRepair::Rules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::RestRepair::Rules& rules);
    const Simulation::RestRepair::Rules& rules;
    // Linux XP2 RVA 0x2daab20
    explicit RestRepair(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~RestRepair() override;
};

struct Heal final : BaseHandler {
    static std::unique_ptr<Heal> Create(const Simulation::RestRepair::Rules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::RestRepair::Rules& rules);
    const Simulation::RestRepair::Rules& rules;
    // Linux XP2 RVA 0x2d9fc40
    explicit Heal(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~Heal() override;
};

struct Sleep final : BaseHandler {
    static std::unique_ptr<Sleep> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    // Linux XP2 RVA 0x2dacb20
    Sleep() : BaseHandler(GetOperationHash()) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~Sleep() override;
};

struct Alert final : BaseHandler {
    static std::unique_ptr<Alert> Create(const Simulation::RestRepair::Rules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::RestRepair::Rules& rules);
    const Simulation::RestRepair::Rules& rules;
    // Linux XP2 RVA 0x2d957a0
    explicit Alert(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool Deactivate(Manager&, const Node&) const override;

public:
    ~Alert() override;
};

// Adapt the existing standalone Fortify handler to queue dispatch.
struct Fortify final : BaseHandler {
    static std::unique_ptr<Fortify> Create(const Simulation::RestRepair::Rules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::RestRepair::Rules& rules);
    const Simulation::RestRepair::Rules& rules;
    // Linux XP2 RVA 0x2d9de90
    explicit Fortify(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~Fortify() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::RestRepair {

// Reuse the player's operation queues in combat and unit end-of-turn effects.
// The host provides the remaining effects, including synchronous reporting.
struct QueueHealth : UnitEndEffects {
    UnitStart& start;
    explicit QueueHealth(UnitStart& start) : start(start) {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override;
    void ClearOperations(Combat::MeleeUnit&) override;
};

}  // namespace Simulation::RestRepair
