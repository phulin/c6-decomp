#pragma once

#include "c6/requirements/plot_unit.hpp"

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
    // Linux XP2 RVA 0x25b4530
    explicit GreatPersonTypeMatches(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGreatPersonCreated(const PlotUnit*, std::int32_t person);
private:
    std::int32_t type_ = -1;

};

struct UnitAdjacentToOwnerTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x2555490
    explicit UnitAdjacentToOwnerTerritory(UnitConditions& data) : UnitRequirement(data) {}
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
    // Linux XP2 RVA 0x255ae10
    explicit UnitInEnemyTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

};

struct UnitInFormation final : UnitRequirement {
    // Linux XP2 RVA 0x255b620
    explicit UnitInFormation(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitFormationChanged(const PlotUnit&);

};

struct UnitInOwnerTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x255be40
    explicit UnitInOwnerTerritory(UnitConditions& data) : UnitRequirement(data) {}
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
    // Linux XP2 RVA 0x255d640
    explicit UnitNearReligiousCity(UnitConditions& data) : UnitRequirement(data) {}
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
    // Linux XP2 RVA 0x255de90
    explicit UnitOnCoast(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    bool water_ = false;

};

struct UnitOnHomeContinent final : UnitRequirement {
    // Linux XP2 RVA 0x255e6a0
    explicit UnitOnHomeContinent(UnitConditions& data) : UnitRequirement(data) {}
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
    // Linux XP2 RVA 0x25de230
    explicit UnitEmbarked(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

};

struct UnitInEmergencyTargetTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x25dea40
    explicit UnitInEmergencyTargetTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

};

struct UnitIsLevied final : UnitRequirement {
    // Linux XP2 RVA 0x26346e0
    explicit UnitIsLevied(UnitConditions& data) : UnitRequirement(data) {}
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
