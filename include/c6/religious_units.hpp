#pragma once

#include "c6/religion.hpp"
#include "c6/skip_turn.hpp"

#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6::plot_yield { struct YieldTypes; }
namespace c6::found_city { struct World; struct Record; }
namespace c6::initialization { struct StartingUnit; struct UnitType; struct UnitStream; }

namespace c6::religious_units {

using religion::Id;
using religion::Q8;
using Hash = std::uint32_t;
namespace ops = skip_turn;

struct ReligionDefinitions {
    std::span<const Hash> hashes;
    [[nodiscard]] Id GetTypeIndex(Hash index_or_hash) const;
    [[nodiscard]] Id GetIndex(Hash index_or_hash) const;
};

struct InitiationYieldPopulation {
    Id yield;
    Id amount;
};

// Strength and religion type live on the same movement unit used by placement.
// The remaining component state belongs to its corresponding roster entry.
struct UnitReligion {
    void Initialize(const initialization::StartingUnit&, movement::Unit&, const initialization::UnitType&);
    void Reset(movement::Unit&, const initialization::UnitType&);
    static void SetReligionType(movement::Unit&, Hash index_or_hash, std::span<const Hash> hashes);
    [[nodiscard]] static Id GetReligionType(const movement::Unit&);
    [[nodiscard]] static Id GetReligiousStrength(const movement::Unit&);
    static void ChangeReligiousStrength(movement::Unit&, Id delta);
    [[nodiscard]] Id GetSpreadCharges() const;
    void ChangeSpreadCharges(Id delta, ops::Effects&);
    [[nodiscard]] Id GetReligiousHealCharges() const;
    void ChangeReligiousHealCharges(Id delta, ops::Effects&);
    [[nodiscard]] Id GetNWDeferredCharges() const;
    void ChangeNWDeferredCharges(Id delta);
    [[nodiscard]] Id GetEvictPercent() const;
    void SetEvictPercent(Id value);
    void ChangeEvictPercent(Id delta);
    [[nodiscard]] Id GetForeignSpreadModifier() const;
    void SetForeignSpreadModifier(Id value);
    void ChangeForeignSpreadModifier(Id delta);
    [[nodiscard]] bool IsNoForeignSpread() const;
    void SetNoForeignSpread(bool value);
    [[nodiscard]] Id GetInitiationYield() const;
    void SetInitiationYield(Id yield);
    [[nodiscard]] Id GetInitiationAmount() const;
    void SetInitiationAmount(Id amount);
    [[nodiscard]] Id GetInitiationYieldPopulation(Id yield) const;
    void ChangeInitiationYieldPopulation(Id yield, Id delta);

    [[nodiscard]] bool IsConvertsBarbarians() const;
    void SetConvertsBarbarians(bool value);
    [[nodiscard]] bool IsLandVictorySpread() const;
    void AddLandVictorySpread();
    void RemoveLandVictorySpread();
    [[nodiscard]] Id GetDistrictFaithOnPlunder() const;
    void ChangeDistrictFaithOnPlunder(Id delta);
    [[nodiscard]] Id GetImprovementFaithOnPlunder() const;
    void ChangeImprovementFaithOnPlunder(Id delta);
    [[nodiscard]] Id IsRelicUponDeath() const;
    void SetRelicUponDeath(Id source);

private:
    friend struct initialization::UnitStream;
    // These historical flags still have their own slots in the current record.
    bool relic_flag = false, land_victory_flag = false;
    struct Parent { Id owner; movement::Id unit; };
    std::optional<Parent> parent{};
    Id spread = 0, heal = 0, deferred = 0, initiation_yield = -1, initiation_amount = 0;
    Id evict_percent = 0, foreign_modifier = 0;
    bool converts_barbarians = false, no_foreign = false;
    Id land_victory = 0, improvement_faith = 0, district_faith = 0, relic_source = -1;
    std::vector<InitiationYieldPopulation> population{};
    void ChangeCharges(Id& charges, Id delta, ops::Effects&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Religion
public:
    // XP2 declaration 0x2c43e30
    UnitReligion();
    // XP2 declaration 0x2c43e60
    ~UnitReligion();
    // No separate body
    void SetDistrictFaithOnPlunder(int);
    // No separate body
    void SetImprovementFaithOnPlunder(int);
    // XP2 declaration 0x2c43fb0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

// A city report uses the city component ID. Preserve the localization
// arguments without rendering text. A missing definition gets an empty
// name argument in XP2 and no name argument in the base operation.
enum class NameArgument { omitted, empty, religion };

struct SpreadRules {
    found_city::World& world;
    // Definition indices in collection iteration order.
    std::span<const Id> yields;
    // CLASS_INQUISITOR on the unit's cached definition. Nullopt means no definition.
    std::function<std::optional<bool>(const initialization::StartingUnit&)> inquisitor;
    const plot_yield::YieldTypes& indices;
    Id strength_multiplier = 200;
    std::function<bool(Id)> observer_can_see{};
    std::function<bool(PlotCoord)> local_visibility{};
    std::function<void(const found_city::Record&, ops::Event, NameArgument)> city_report{};
};

struct Preview {
    Id majority = religion::none;
    Id followers = 0;
};

struct SpreadReligion : ops::BaseHandler {
    static std::unique_ptr<SpreadReligion> Create(SpreadRules& rules);
    static bool Register(unit_operations::Registry&, SpreadRules& rules);
    explicit SpreadReligion(SpreadRules&, Preview* = nullptr);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    [[nodiscard]] static ops::Request MakeRequest(const ops::Context&);
    [[nodiscard]] found_city::Record* GetEligibleTargetCity(
        const ops::Manager&, const Map::Plot*) const;
    [[nodiscard]] Q8 ComputePressure(const ops::Manager&, bool foreign) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

protected:
    SpreadReligion(SpreadRules&, Preview*, Hash);
    SpreadRules& rules;
    Preview* preview;
    initialization::StartingUnit& Actor(const ops::Manager&) const;
    bool CheckTarget(const ops::Manager&, std::optional<PlotCoord>, bool visible_only) const;
    void ApplySpread(ops::Manager&, ops::StartData&, bool per_population) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::SpreadReligion
public:
    // XP2 declaration 0x2dadae0
    virtual ~SpreadReligion();  // virtual slot 0
    // XP2 declaration 0x2da9d00
    virtual c6::religious_units::SpreadReligion::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2da9d10
    virtual const c6::religious_units::SpreadReligion::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

struct RemoveHeresy : SpreadReligion {
    static std::unique_ptr<RemoveHeresy> Create(SpreadRules& rules);
    static bool Register(unit_operations::Registry&, SpreadRules& rules);
    explicit RemoveHeresy(SpreadRules&, Preview* = nullptr);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    [[nodiscard]] static ops::Request MakeRequest(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::RemoveHeresy
public:
    // XP2 declaration 0x2da9ce0
    virtual ~RemoveHeresy();  // virtual slot 0
#endif // XP2 scaffold
};

namespace xp2 {
struct SpreadReligion : religious_units::SpreadReligion {
    static std::unique_ptr<SpreadReligion> Create(SpreadRules& rules);
    static bool Register(unit_operations::Registry&, SpreadRules& rules);
    explicit SpreadReligion(SpreadRules&, Preview* = nullptr);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::XP2::SpreadReligion
public:
    // XP2 declaration 0x2dc8cd0
    virtual ~SpreadReligion();  // virtual slot 0
#endif // XP2 scaffold
};
} // namespace xp2
} // namespace c6::religious_units
