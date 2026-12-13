#pragma once

#include "c6/plot_unit_requirements.hpp"

namespace c6::great_people { struct GreatPeople; }
namespace c6::combat { struct ProposedCombat; }
namespace c6::found_city { struct Record; }
namespace c6::initialization { struct StartingGrants; }

namespace c6::requirements {

struct UnitArguments {
    std::int32_t type = -1, era = -1;
    std::string tag{}, domain{}, promotion_class{};
    bool invert = false, water = false, friendly_city = false;
};

struct UnitConditions {
    using Int = std::int32_t;
    PlotConditions& plots;
    std::span<const std::string> domain_names{};
    std::function<UnitArguments(const Parameters&)> arguments{};
    std::function<const combat::ProposedCombat*(const Object&)> proposal{};
    std::function<bool(const Object&)> has_unit{};
    Signal<const PlotUnit&> formation_changed{}, levied{};
    Signal<const found_city::Record*, Int, Int> city_religion{};
    Signal<const found_city::Record*> conquered{};
    const great_people::GreatPeople* people = nullptr;

    initialization::StartingGrants& Grants() const;
    const PlotUnit* Unit(const Object&) const;
    bool HasUnit(const Object&) const;
    const PlotUnit* Participant(const Object& context, const Object& subject) const;
    UnitArguments Arguments(const Parameters&) const;
    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
};

struct UnitConstant : ConstRequirement {
    explicit UnitConstant(UnitConditions& data) : data_(data) {}
protected:
    UnitConditions& data_;
};

struct UnitRequirement : PlotPairRequirement {
    explicit UnitRequirement(UnitConditions& data) : PlotPairRequirement(data.plots), units_(data) {}
protected:
    UnitConditions& units_;
};

struct GreatPersonTypeMatches final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGreatPersonCreated(const PlotUnit*, std::int32_t person);
private:
    std::int32_t type_ = -1;
};

struct UnitAdjacentToOwnerTerritory final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
};

struct UnitDomainMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

struct UnitEraTypeMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

struct UnitInEnemyTerritory final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
};

struct UnitInFormation final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitFormationChanged(const PlotUnit&);
};

struct UnitInOwnerTerritory final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
    void OnPlotAnnexed(const Map::Plot*);
};

struct UnitIsBarbarian final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

struct UnitNearReligiousCity final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
    void OnCityChangedReligion(Int previous, Int next);
    void OnCityChanged(const found_city::Record*);
private:
    bool friendly_city_ = false;
};

struct UnitOnCoast final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    bool water_ = false;
};

struct UnitOnHomeContinent final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
};

struct UnitPromotionClassMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

struct UnitTagMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

struct UnitTypeMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

struct UnitEmbarked final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
};

struct UnitInEmergencyTargetTerritory final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
};

struct UnitIsLevied final : UnitRequirement {
    using UnitRequirement::UnitRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitChanged(const PlotUnit&);
};

struct UnitIsCombat final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
};

} // namespace c6::requirements
