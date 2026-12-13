#pragma once

#include "c6/unit_requirements.hpp"

namespace c6::combat { struct StrengthProposal; struct MeleeUnit; }
namespace c6::eras { struct GameEras; }
namespace c6::ranged_operations { struct Results; }
namespace c6::initialization { struct UnitType; }

namespace c6::requirements {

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
    std::function<const combat::StrengthProposal*(const Object&)> proposal;
    std::function<const ranged_operations::Results*(const Object&)> results{};
    std::function<const DistrictWork*(const Object&)> district{}, attacking_district{};
    std::function<std::optional<Alliance>(const Object&)> alliance{};
    std::function<const eras::GameEras*(const Object&)> eras{};
    std::function<CombatArguments(const Parameters&)> arguments{};
    // An empty promotion class normally represents a null definition field.
    std::function<bool(const initialization::UnitType&)> has_promotion_class{};
    EmergencyQueries* emergencies = nullptr;

    CombatArguments Arguments(const Parameters&) const;
    Int Player(const Object&) const;
    const PlotUnit* Unit(const combat::MeleeUnit*) const;
    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
};

class AttackerPlotRequirement : public SimpleRequirement {
public:
    explicit AttackerPlotRequirement(CombatConditions& data) : data_(data) {}
    bool IsFixedPlot();
    const Map::Plot* GetPlot() const;
    bool OnInitialize(const Parameters&) override;
    void OnUnitMoved(const PlotUnit*);
    virtual bool AttackerPlotRequirement_OnInitialize(const Parameters&);
    State Test() override;
    virtual State TestPlot(const Map::Plot*) = 0;
protected:
    using Int = std::int32_t;
    using Plot = Map::Plot;
    CombatConditions& data_;
    PlotSubscriptions movement_, improvements_;
    void Refresh(const Plot*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotRequirement
public:
    // XP2 declaration 0x24fd020
    AttackerPlotRequirement();
protected:
    // XP2 declaration 0x23744f0
    // XP2 declaration 0x2374920
    virtual ~AttackerPlotRequirement();  // virtual slot 0
    // No separate body
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance *) = 0;  // virtual slot 24
#endif // XP2 scaffold
};

struct AttackerPlotImprovementDefenseStrength final : AttackerPlotRequirement {
    using AttackerPlotRequirement::AttackerPlotRequirement;
    static std::string_view GetTypeName();
    bool AttackerPlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnImprovementConstructedOrDestroyed(const Plot*, Int);
private:
    Int amount_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotImprovementDefenseStrength
public:
    // XP2 declaration 0x24fcf80
    AttackerPlotImprovementDefenseStrength();
    // XP2 declaration 0x2374420
    // XP2 declaration 0x2374550
    virtual ~AttackerPlotImprovementDefenseStrength();  // virtual slot 0
    // XP2 declaration 0x2374150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AttackerPlotImprovementTypeMatches final : AttackerPlotRequirement {
    using AttackerPlotRequirement::AttackerPlotRequirement;
    static std::string_view GetTypeName();
    bool AttackerPlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnImprovementConstructedOrDestroyed(const Plot*, Int);
private:
    Int improvement_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotImprovementTypeMatches
public:
    // XP2 declaration 0x24fd840
    AttackerPlotImprovementTypeMatches();
    // XP2 declaration 0x23747f0
    // XP2 declaration 0x2374870
    virtual ~AttackerPlotImprovementTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2374650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatConstant : ConstRequirement {
    explicit CombatConstant(CombatConditions& data) : data_(data) {}
protected:
    using Int = std::int32_t;
    CombatConditions& data_;
    const PlotUnit* OpponentUnit(const Parameters&) const;
    const initialization::UnitType* OpponentDefinition(const Parameters&) const;
};

struct CombatTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatTypeMatches
public:
    // XP2 declaration 0x2435080
    virtual ~CombatTypeMatches();  // virtual slot 0
    // XP2 declaration 0x25080c0
    CombatTypeMatches();
    // XP2 declaration 0x2378080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DistrictTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::DistrictTypeMatches
public:
    // XP2 declaration 0x24350a0
    virtual ~DistrictTypeMatches();  // virtual slot 0
    // XP2 declaration 0x250c3a0
    DistrictTypeMatches();
    // XP2 declaration 0x2379600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsDistrict final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsDistrict
public:
    // XP2 declaration 0x2435100
    virtual ~OpponentIsDistrict();  // virtual slot 0
    // XP2 declaration 0x2512e20
    OpponentIsDistrict();
    // XP2 declaration 0x237b380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsFortified final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsFortified
public:
    // XP2 declaration 0x2435120
    virtual ~OpponentIsFortified();  // virtual slot 0
    // XP2 declaration 0x2513600
    OpponentIsFortified();
    // XP2 declaration 0x237b430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsOtherReligion final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    bool ArePlayersFollowingDifferentReligions(Int first, Int second) const;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsOtherReligion
public:
    // XP2 declaration 0x2435140
    virtual ~OpponentIsOtherReligion();  // virtual slot 0
    // XP2 declaration 0x2513de0
    OpponentIsOtherReligion();
    // XP2 declaration 0x237b530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsStronger final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsStronger
public:
    // XP2 declaration 0x2435160
    virtual ~OpponentIsStronger();  // virtual slot 0
    // XP2 declaration 0x25145c0
    OpponentIsStronger();
    // XP2 declaration 0x237b740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentUnitDomainMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitDomainMatches
public:
    // XP2 declaration 0x24351a0
    virtual ~OpponentUnitDomainMatches();  // virtual slot 0
    // XP2 declaration 0x2515580
    OpponentUnitDomainMatches();
    // XP2 declaration 0x237b9c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentUnitPromotionClassMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitPromotionClassMatches
public:
    // XP2 declaration 0x24351c0
    virtual ~OpponentUnitPromotionClassMatches();  // virtual slot 0
    // XP2 declaration 0x2515d60
    OpponentUnitPromotionClassMatches();
    // XP2 declaration 0x237bb90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentUnitTagMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitTagMatches
public:
    // XP2 declaration 0x24351e0
    virtual ~OpponentUnitTagMatches();  // virtual slot 0
    // XP2 declaration 0x2516540
    OpponentUnitTagMatches();
    // XP2 declaration 0x237bd60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentUnitTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitTypeMatches
public:
    // XP2 declaration 0x2435200
    virtual ~OpponentUnitTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2516d20
    OpponentUnitTypeMatches();
    // XP2 declaration 0x237bef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllianceAtWarWithCombatTarget final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceAtWarWithCombatTarget
public:
    // XP2 declaration 0x2436f90
    virtual ~AllianceAtWarWithCombatTarget();  // virtual slot 0
    // XP2 declaration 0x25a47f0
    AllianceAtWarWithCombatTarget();
    // XP2 declaration 0x23af840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatAttackerIsPlayer final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsPlayer
public:
    // XP2 declaration 0x2436fd0
    virtual ~CombatAttackerIsPlayer();  // virtual slot 0
    // XP2 declaration 0x25af5f0
    CombatAttackerIsPlayer();
    // XP2 declaration 0x23b4670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatDefenderIsPlayer final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsPlayer
public:
    // XP2 declaration 0x2437010
    virtual ~CombatDefenderIsPlayer();  // virtual slot 0
    // XP2 declaration 0x25b05b0
    CombatDefenderIsPlayer();
    // XP2 declaration 0x23b4830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllianceNotCombatTargetReligion final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceNotCombatTargetReligion
public:
    // XP2 declaration 0x2437030
    virtual ~AllianceNotCombatTargetReligion();  // virtual slot 0
    // XP2 declaration 0x25b0d90
    AllianceNotCombatTargetReligion();
    // XP2 declaration 0x23b4900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatResultsUnitDied final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsUnitDied
public:
    // XP2 declaration 0x2437050
    virtual ~CombatResultsUnitDied();  // virtual slot 0
    // XP2 declaration 0x25b1570
    CombatResultsUnitDied();
    // XP2 declaration 0x23b4a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatVersusTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatVersusTypeMatches
public:
    // XP2 declaration 0x2437070
    virtual ~CombatVersusTypeMatches();  // virtual slot 0
    // XP2 declaration 0x25b1d50
    CombatVersusTypeMatches();
    // XP2 declaration 0x23b4c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentEraAgeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentEraAgeMatches
public:
    // XP2 declaration 0x2437090
    virtual ~OpponentEraAgeMatches();  // virtual slot 0
    // XP2 declaration 0x25b5760
    OpponentEraAgeMatches();
    // XP2 declaration 0x23b6230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentEraAtLeast final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentEraAtLeast
public:
    // XP2 declaration 0x24370b0
    virtual ~OpponentEraAtLeast();  // virtual slot 0
    // XP2 declaration 0x25b5f40
    OpponentEraAtLeast();
    // XP2 declaration 0x23b65d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsBarbarian final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsBarbarian
public:
    // XP2 declaration 0x24370d0
    virtual ~OpponentIsBarbarian();  // virtual slot 0
    // XP2 declaration 0x25b6720
    OpponentIsBarbarian();
    // XP2 declaration 0x23b67a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsFreeCity final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsFreeCity
public:
    // XP2 declaration 0x24370f0
    virtual ~OpponentIsFreeCity();  // virtual slot 0
    // XP2 declaration 0x25b6f00
    OpponentIsFreeCity();
    // XP2 declaration 0x23b6a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsMinorCiv final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsMinorCiv
public:
    // XP2 declaration 0x2437110
    virtual ~OpponentIsMinorCiv();  // virtual slot 0
    // XP2 declaration 0x25b76e0
    OpponentIsMinorCiv();
    // XP2 declaration 0x23b6bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentWasKilled final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentWasKilled
public:
    // XP2 declaration 0x2437130
    virtual ~OpponentWasKilled();  // virtual slot 0
    // XP2 declaration 0x25b7ed0
    OpponentWasKilled();
    // XP2 declaration 0x23b6cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
