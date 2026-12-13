#pragma once

#include "c6/city_yield.hpp"
#include "c6/fortify.hpp"
#include "c6/unit_activation.hpp"

namespace c6::rest_repair {

namespace ops = skip_turn;

struct District {
    const DistrictYields& yields;
    bool allows_holy_city;
    const CityYields* city = nullptr;

    [[nodiscard]] std::int32_t GetYieldIncludingBuildings(std::int32_t yield) const;
};

[[nodiscard]] std::int32_t GetReligionHealRate(const Map&, std::span<const District>,
                                                PlotCoord plot, std::int32_t multiplier = 3);

// One player's live activation records and operation inputs. Religious plot
// values default to TurnUnit::healing at the current location only.
struct Rules {
    UnitStart& start;
    std::function<bool(const TurnUnit&)> is_great_person;
    std::function<combat::HealingContext(PlotCoord)> religious_plot{};
    std::int32_t fortify_max = 2;
    combat::HealingModifiers land{5, 10, 15}, naval{0, 0, 20};
};

struct RestRepair final : ops::BaseHandler {
    static std::unique_ptr<RestRepair> Create(const Rules& rules);
    static bool Register(unit_operations::Registry&, const Rules& rules);
    const Rules& rules;
    // Linux XP2 RVA 0x2daab20
    explicit RestRepair(const Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const ops::Context&);
    static ops::Request MakeRequest(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::RestRepair
public:
    // XP2 declaration 0x2dab1d0
    virtual ~RestRepair();  // virtual slot 0
#endif // XP2 scaffold
};

struct Heal final : ops::BaseHandler {
    static std::unique_ptr<Heal> Create(const Rules& rules);
    static bool Register(unit_operations::Registry&, const Rules& rules);
    const Rules& rules;
    // Linux XP2 RVA 0x2d9fc40
    explicit Heal(const Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::Heal
public:
    // XP2 declaration 0x2d9ff80
    virtual ~Heal();  // virtual slot 0
#endif // XP2 scaffold
};

struct Sleep final : ops::BaseHandler {
    static std::unique_ptr<Sleep> Create();
    static bool Register(unit_operations::Registry&);
    // Linux XP2 RVA 0x2dacb20
    Sleep() : BaseHandler(GetOperationHash()) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::Sleep
public:
    // XP2 declaration 0x2daccd0
    virtual ~Sleep();  // virtual slot 0
#endif // XP2 scaffold
};

struct Alert final : ops::BaseHandler {
    static std::unique_ptr<Alert> Create(const Rules& rules);
    static bool Register(unit_operations::Registry&, const Rules& rules);
    const Rules& rules;
    // Linux XP2 RVA 0x2d957a0
    explicit Alert(const Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const ops::Context&);
    static ops::Request MakeRequest(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::Alert
public:
    // XP2 declaration 0x2d95cf0
    virtual ~Alert();  // virtual slot 0
#endif // XP2 scaffold
};

// Adapt the existing standalone Fortify handler to queue dispatch.
struct Fortify final : ops::BaseHandler {
    static std::unique_ptr<Fortify> Create(const Rules& rules);
    static bool Register(unit_operations::Registry&, const Rules& rules);
    const Rules& rules;
    // Linux XP2 RVA 0x2d9de90
    explicit Fortify(const Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const ops::Context&);
    static ops::Request MakeRequest(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::Fortify
public:
    // XP2 declaration 0x2d9e0b0
    virtual ~Fortify();  // virtual slot 0
#endif // XP2 scaffold
};

// Reuse the player's operation queues in combat and unit end-of-turn effects.
// The host provides the remaining effects, including synchronous reporting.
struct QueueHealth : UnitEndEffects {
    UnitStart& start;
    explicit QueueHealth(UnitStart& start) : start(start) {}
    bool HealOperationAtFront(const combat::MeleeUnit&) override;
    void ClearOperations(combat::MeleeUnit&) override;
};

}  // namespace c6::rest_repair
