#pragma once

#include "c6/requirements/unit.hpp"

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
    // Linux XP2 RVA 0x24fd020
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

};

struct AttackerPlotImprovementDefenseStrength final : AttackerPlotRequirement {
    // Linux XP2 RVA 0x24fcf80
    explicit AttackerPlotImprovementDefenseStrength(CombatConditions& data) : AttackerPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AttackerPlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnImprovementConstructedOrDestroyed(const Plot*, Int);
private:
    Int amount_ = 0;

};

struct AttackerPlotImprovementTypeMatches final : AttackerPlotRequirement {
    // Linux XP2 RVA 0x24fd840
    explicit AttackerPlotImprovementTypeMatches(CombatConditions& data) : AttackerPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AttackerPlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnImprovementConstructedOrDestroyed(const Plot*, Int);
private:
    Int improvement_ = -1;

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

};

struct DistrictTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentIsDistrict final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentIsFortified final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentIsOtherReligion final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    bool ArePlayersFollowingDifferentReligions(Int first, Int second) const;

};

struct OpponentIsStronger final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentUnitDomainMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentUnitPromotionClassMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentUnitTagMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentUnitTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct AllianceAtWarWithCombatTarget final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct CombatAttackerIsPlayer final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct CombatDefenderIsPlayer final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct AllianceNotCombatTargetReligion final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct CombatResultsUnitDied final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct CombatVersusTypeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentEraAgeMatches final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentEraAtLeast final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentIsBarbarian final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentIsFreeCity final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentIsMinorCiv final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct OpponentWasKilled final : CombatConstant {
    using CombatConstant::CombatConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

} // namespace c6::requirements
