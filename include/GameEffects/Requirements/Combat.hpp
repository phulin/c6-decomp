#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Unit.hpp"

namespace GameEffects { struct ProposedCombat; }
namespace Simulation::Combat { struct MeleeUnit; }
namespace GameCore::Game { struct Eras; }
namespace GameCore::Combat { struct Results; }
namespace Simulation::Initialization { struct UnitType; }

namespace Simulation::Requirements {

struct EmergencyQueries;

struct CombatArguments {
    std::string combat_type{}, versus_type{}, age = "NONE";
    std::int32_t amount_q8 = 0, minimum_era_type = -1;
    bool only_barbs = false, exclude_barbs = false;
};

struct CombatConditions {
    using Int = std::int32_t;
    using Alliance = std::pair<Int, Int>;
    UnitConditions& units;
    std::function<const GameEffects::ProposedCombat*(const Object&)> proposal;
    std::function<const GameCore::Combat::Results*(const Object&)> results{};
    std::function<const DistrictWork*(const Object&)> district{}, attacking_district{};
    std::function<std::optional<Alliance>(const Object&)> alliance{};
    std::function<const GameCore::Game::Eras*(const Object&)> eras{};
    std::function<CombatArguments(const Parameters&)> arguments{};
    // An empty promotion class normally represents a null definition field.
    std::function<bool(const Initialization::UnitType&)> has_promotion_class{};
    EmergencyQueries* emergencies = nullptr;

    CombatArguments Arguments(const Parameters&) const;
    Int Player(const Object&) const;
    const PlotUnit* Unit(const Combat::MeleeUnit*) const;
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23744f0
// Linux XP2 RVA 0x2374920
class AttackerPlotRequirement : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x24fd020
    explicit AttackerPlotRequirement(Simulation::Requirements::CombatConditions& data) : data_(data) {}
    bool IsFixedPlot();
    const GameCore::Map::IInstance::Plot* GetPlot() const;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit*);
    virtual bool AttackerPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&);
    GameEffects::RequirementState Test() override;
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::IInstance::Plot*) = 0;
protected:
    using Int = std::int32_t;
    using Plot = GameCore::Map::IInstance::Plot;
    Simulation::Requirements::CombatConditions& data_;
    Simulation::Requirements::PlotSubscriptions movement_, improvements_;
    void Refresh(const Plot*);
};

// Linux XP2 RVA 0x2374420
// Linux XP2 RVA 0x2374550
struct AttackerPlotImprovementDefenseStrength final : AttackerPlotRequirement {
    // Linux XP2 RVA 0x24fcf80
    explicit AttackerPlotImprovementDefenseStrength(Simulation::Requirements::CombatConditions& data) : AttackerPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AttackerPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnImprovementConstructedOrDestroyed(const Plot*, Int);
private:
    Int amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23747f0
// Linux XP2 RVA 0x2374870
struct AttackerPlotImprovementTypeMatches final : AttackerPlotRequirement {
    // Linux XP2 RVA 0x24fd840
    explicit AttackerPlotImprovementTypeMatches(Simulation::Requirements::CombatConditions& data) : AttackerPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AttackerPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnImprovementConstructedOrDestroyed(const Plot*, Int);
private:
    Int improvement_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

struct CombatConstant : GameEffects::Requirements::ConstRequirement {
    explicit CombatConstant(CombatConditions& data) : data_(data) {}
protected:
    using Int = std::int32_t;
    CombatConditions& data_;
    const PlotUnit* OpponentUnit(const Parameters&) const;
    const Initialization::UnitType* OpponentDefinition(const Parameters&) const;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435080
struct CombatTypeMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25080c0
    static void Construct();
};

// Linux XP2 RVA 0x24350a0
struct DistrictTypeMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x250c3a0
    static void Construct();
};

// Linux XP2 RVA 0x2435100
struct OpponentIsDistrict final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2512e20
    static void Construct();
};

// Linux XP2 RVA 0x2435120
struct OpponentIsFortified final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2513600
    static void Construct();
};

// Linux XP2 RVA 0x2435140
struct OpponentIsOtherReligion final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    bool ArePlayersFollowingDifferentReligions(Int first, Int second) const;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2513de0
    static void Construct();
};

// Linux XP2 RVA 0x2435160
struct OpponentIsStronger final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25145c0
    static void Construct();
};

// Linux XP2 RVA 0x24351a0
struct OpponentUnitDomainMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2515580
    static void Construct();
};

// Linux XP2 RVA 0x24351c0
struct OpponentUnitPromotionClassMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2515d60
    static void Construct();
};

// Linux XP2 RVA 0x24351e0
struct OpponentUnitTagMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2516540
    static void Construct();
};

// Linux XP2 RVA 0x2435200
struct OpponentUnitTypeMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2516d20
    static void Construct();
};

// Linux XP2 RVA 0x2436f90
struct AllianceAtWarWithCombatTarget final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a47f0
    static void Construct();
};

// Linux XP2 RVA 0x2436fd0
struct CombatAttackerIsPlayer final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25af5f0
    static void Construct();
};

// Linux XP2 RVA 0x2437010
struct CombatDefenderIsPlayer final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b05b0
    static void Construct();
};

// Linux XP2 RVA 0x2437030
struct AllianceNotCombatTargetReligion final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b0d90
    static void Construct();
};

// Linux XP2 RVA 0x2437050
struct CombatResultsUnitDied final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b1570
    static void Construct();
};

// Linux XP2 RVA 0x2437070
struct CombatVersusTypeMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b1d50
    static void Construct();
};

// Linux XP2 RVA 0x2437090
struct OpponentEraAgeMatches final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b5760
    static void Construct();
};

// Linux XP2 RVA 0x24370b0
struct OpponentEraAtLeast final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b5f40
    static void Construct();
};

// Linux XP2 RVA 0x24370d0
struct OpponentIsBarbarian final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b6720
    static void Construct();
};

// Linux XP2 RVA 0x24370f0
struct OpponentIsFreeCity final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b6f00
    static void Construct();
};

// Linux XP2 RVA 0x2437110
struct OpponentIsMinorCiv final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b76e0
    static void Construct();
};

// Linux XP2 RVA 0x2437130
struct OpponentWasKilled final : Simulation::Requirements::CombatConstant {
    using Simulation::Requirements::CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25b7ed0
    static void Construct();
};

} // namespace GameEffects::Requirements
