#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace Simulation::PlotYield { struct YieldTypes; }
namespace GameCore::City {

struct Placement;

struct Instance;

} // namespace GameCore::City

namespace GameCore::Unit { struct Instance; }
namespace Simulation::Initialization { struct UnitType; struct UnitStream; }

namespace Simulation::ReligiousUnits {

using Simulation::Religion::Id;
using Simulation::Religion::Q8;
using Hash = std::uint32_t;
namespace ops = SkipTurn;

struct ReligionDefinitions {
    std::span<const Hash> hashes;
    [[nodiscard]] Id GetTypeIndex(Hash index_or_hash) const;
    [[nodiscard]] Id GetIndex(Hash index_or_hash) const;
};

struct InitiationYieldPopulation {
    Id yield;
    Id amount;
};

}

namespace GameCore::Unit {

// Strength and religion type live on the same movement unit used by placement.
// The remaining component state belongs to its corresponding roster entry.
struct Religion {
    struct Parent { Simulation::ReligiousUnits::Id owner; Simulation::Movement::Id unit; };
    [[nodiscard]] const std::optional<Parent>& ParentUnit() const { return parent; }

    void Initialize(const Instance&, Simulation::Movement::Unit&, const Simulation::Initialization::UnitType&);
    void Reset(Simulation::Movement::Unit&, const Simulation::Initialization::UnitType&);
    static void SetReligionType(Simulation::Movement::Unit&, Simulation::ReligiousUnits::Hash index_or_hash, std::span<const Simulation::ReligiousUnits::Hash> hashes);
    [[nodiscard]] static Simulation::ReligiousUnits::Id GetReligionType(const Simulation::Movement::Unit&);
    [[nodiscard]] static Simulation::ReligiousUnits::Id GetReligiousStrength(const Simulation::Movement::Unit&);
    static void ChangeReligiousStrength(Simulation::Movement::Unit&, Simulation::ReligiousUnits::Id delta);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetSpreadCharges() const;
    void ChangeSpreadCharges(Simulation::ReligiousUnits::Id delta, Simulation::SkipTurn::Effects&);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetReligiousHealCharges() const;
    void ChangeReligiousHealCharges(Simulation::ReligiousUnits::Id delta, Simulation::SkipTurn::Effects&);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetNWDeferredCharges() const;
    void ChangeNWDeferredCharges(Simulation::ReligiousUnits::Id delta);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetEvictPercent() const;
    void SetEvictPercent(Simulation::ReligiousUnits::Id value);
    void ChangeEvictPercent(Simulation::ReligiousUnits::Id delta);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetForeignSpreadModifier() const;
    void SetForeignSpreadModifier(Simulation::ReligiousUnits::Id value);
    void ChangeForeignSpreadModifier(Simulation::ReligiousUnits::Id delta);
    [[nodiscard]] bool IsNoForeignSpread() const;
    void SetNoForeignSpread(bool value);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetInitiationYield() const;
    void SetInitiationYield(Simulation::ReligiousUnits::Id yield);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetInitiationAmount() const;
    void SetInitiationAmount(Simulation::ReligiousUnits::Id amount);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetInitiationYieldPopulation(Simulation::ReligiousUnits::Id yield) const;
    void ChangeInitiationYieldPopulation(Simulation::ReligiousUnits::Id yield, Simulation::ReligiousUnits::Id delta);

    [[nodiscard]] bool IsConvertsBarbarians() const;
    void SetConvertsBarbarians(bool value);
    [[nodiscard]] bool IsLandVictorySpread() const;
    void AddLandVictorySpread();
    void RemoveLandVictorySpread();
    [[nodiscard]] Simulation::ReligiousUnits::Id GetDistrictFaithOnPlunder() const;
    void ChangeDistrictFaithOnPlunder(Simulation::ReligiousUnits::Id delta);
    [[nodiscard]] Simulation::ReligiousUnits::Id GetImprovementFaithOnPlunder() const;
    void ChangeImprovementFaithOnPlunder(Simulation::ReligiousUnits::Id delta);
    [[nodiscard]] Simulation::ReligiousUnits::Id IsRelicUponDeath() const;
    void SetRelicUponDeath(Simulation::ReligiousUnits::Id source);

private:
    friend struct Simulation::Initialization::UnitStream;
    // These historical flags still have their own slots in the current record.
    bool relic_flag = false, land_victory_flag = false;
    std::optional<Parent> parent{};
    Simulation::ReligiousUnits::Id spread = 0, heal = 0, deferred = 0, initiation_yield = -1, initiation_amount = 0;
    Simulation::ReligiousUnits::Id evict_percent = 0, foreign_modifier = 0;
    bool converts_barbarians = false, no_foreign = false;
    Simulation::ReligiousUnits::Id land_victory = 0, improvement_faith = 0, district_faith = 0, relic_source = -1;
    std::vector<Simulation::ReligiousUnits::InitiationYieldPopulation> population{};
    void ChangeCharges(Simulation::ReligiousUnits::Id& charges, Simulation::ReligiousUnits::Id delta, Simulation::SkipTurn::Effects&);

public:
    // XP2 declaration 0x2c43e30
    static void Construct();
    // XP2 declaration 0x2c43e60
    void Destruct();
    // XP2 declaration 0x2c43fb0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::ReligiousUnits {

// A city report uses the city component ID. Preserve the localization
// arguments without rendering text. A missing definition gets an empty
// name argument in XP2 and no name argument in the base operation.
enum class NameArgument { omitted, empty, religion };

struct SpreadRules {
    GameCore::City::Placement& world;
    // Definition indices in collection iteration order.
    std::span<const Id> yields;
    // CLASS_INQUISITOR on the unit's cached definition. Nullopt means no definition.
    std::function<std::optional<bool>(const GameCore::Unit::Instance&)> inquisitor;
    const PlotYield::YieldTypes& indices;
    Id strength_multiplier = 200;
    std::function<bool(Id)> observer_can_see{};
    std::function<bool(PlotCoord)> local_visibility{};
    std::function<void(const GameCore::City::Instance&, ops::Event, NameArgument)> city_report{};
};

struct Preview {
    Id majority = Simulation::Religion::none;
    Id followers = 0;
};

}

namespace GameCore::Unit::Operations {

struct SpreadReligion : BaseHandler {
    static Simulation::SkipTurn::Parameters* EditParameters(Simulation::SkipTurn::Parameters*);
    static const Simulation::SkipTurn::Parameters* GetParameters(const Simulation::SkipTurn::Parameters*);
    static std::unique_ptr<SpreadReligion> Create(Simulation::ReligiousUnits::SpreadRules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ReligiousUnits::SpreadRules& rules);
    explicit SpreadReligion(Simulation::ReligiousUnits::SpreadRules&, Simulation::ReligiousUnits::Preview* = nullptr);
    [[nodiscard]] static Simulation::ReligiousUnits::Hash GetOperationHash();
    [[nodiscard]] static Simulation::ReligiousUnits::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    [[nodiscard]] GameCore::City::Instance* GetEligibleTargetCity(
        const Manager&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] Simulation::ReligiousUnits::Q8 ComputePressure(const Manager&, bool foreign) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

protected:
    SpreadReligion(Simulation::ReligiousUnits::SpreadRules&, Simulation::ReligiousUnits::Preview*, Simulation::ReligiousUnits::Hash);
    Simulation::ReligiousUnits::SpreadRules& rules;
    Simulation::ReligiousUnits::Preview* preview;
    GameCore::Unit::Instance& Actor(const Manager&) const;
    bool CheckTarget(const Manager&, std::optional<Simulation::PlotCoord>, bool visible_only) const;
    void ApplySpread(Manager&, Simulation::SkipTurn::StartData&, bool per_population) const;

public:
    ~SpreadReligion() override;
};

struct RemoveHeresy : SpreadReligion {
    static std::unique_ptr<RemoveHeresy> Create(Simulation::ReligiousUnits::SpreadRules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ReligiousUnits::SpreadRules& rules);
    explicit RemoveHeresy(Simulation::ReligiousUnits::SpreadRules&, Simulation::ReligiousUnits::Preview* = nullptr);
    [[nodiscard]] static Simulation::ReligiousUnits::Hash GetOperationHash();
    [[nodiscard]] static Simulation::ReligiousUnits::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;

public:
    ~RemoveHeresy() override;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

struct SpreadReligion : GameCore::Unit::Operations::SpreadReligion {
    static std::unique_ptr<SpreadReligion> Create(Simulation::ReligiousUnits::SpreadRules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ReligiousUnits::SpreadRules& rules);
    explicit SpreadReligion(Simulation::ReligiousUnits::SpreadRules&, Simulation::ReligiousUnits::Preview* = nullptr);
    [[nodiscard]] static Simulation::ReligiousUnits::Hash GetOperationHash();
    [[nodiscard]] static Simulation::ReligiousUnits::Id GetOperationType(const Simulation::SkipTurn::Context&);
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~SpreadReligion() override;
};

} // namespace GameCore::Unit::Operations::XP2
