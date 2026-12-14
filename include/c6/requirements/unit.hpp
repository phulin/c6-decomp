#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x23b57a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b58e0
    // XP2 declaration 0x23b5940
    void Destruct();
};

struct UnitAdjacentToOwnerTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x2555490
    explicit UnitAdjacentToOwnerTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

public:
    // XP2 declaration 0x2395ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395fd0
    // XP2 declaration 0x2396030
    void Destruct();
};

struct UnitDomainMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x23968d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435630
    void Destruct();
    // XP2 declaration 0x2558460
    static void Construct();
};

struct UnitEraTypeMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x2396a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435650
    void Destruct();
    // XP2 declaration 0x2558c40
    static void Construct();
};

struct UnitInEnemyTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x255ae10
    explicit UnitInEnemyTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

public:
    // XP2 declaration 0x23970b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397190
    // XP2 declaration 0x23971f0
    void Destruct();
};

struct UnitInFormation final : UnitRequirement {
    // Linux XP2 RVA 0x255b620
    explicit UnitInFormation(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitFormationChanged(const PlotUnit&);

public:
    // XP2 declaration 0x2397390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397460
    // XP2 declaration 0x23974c0
    void Destruct();
};

struct UnitInOwnerTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x255be40
    explicit UnitInOwnerTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
    void OnPlotAnnexed(const Map::Plot*);

public:
    // XP2 declaration 0x23975b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397720
    // XP2 declaration 0x23977a0
    void Destruct();
};

struct UnitIsBarbarian final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x2397910
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24356b0
    void Destruct();
    // XP2 declaration 0x255c670
    static void Construct();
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

public:
    // XP2 declaration 0x2397a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397c90
    // XP2 declaration 0x2397d40
    void Destruct();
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

public:
    // XP2 declaration 0x2397fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2398100
    // XP2 declaration 0x2398160
    void Destruct();
};

struct UnitOnHomeContinent final : UnitRequirement {
    // Linux XP2 RVA 0x255e6a0
    explicit UnitOnHomeContinent(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

public:
    // XP2 declaration 0x2398270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2398350
    // XP2 declaration 0x23983b0
    void Destruct();
};

struct UnitPromotionClassMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x23984e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24356f0
    void Destruct();
    // XP2 declaration 0x255eeb0
    static void Construct();
};

struct UnitTagMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x23986e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435710
    void Destruct();
    // XP2 declaration 0x255f690
    static void Construct();
};

struct UnitTypeMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x23988b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435730
    void Destruct();
    // XP2 declaration 0x255fe70
    static void Construct();
};

struct UnitEmbarked final : UnitRequirement {
    // Linux XP2 RVA 0x25de230
    explicit UnitEmbarked(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

public:
    // XP2 declaration 0x23c9c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c9d60
    // XP2 declaration 0x23c9dc0
    void Destruct();
};

struct UnitInEmergencyTargetTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x25dea40
    explicit UnitInEmergencyTargetTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

public:
    // XP2 declaration 0x23c9ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c9f80
    // XP2 declaration 0x23c9fe0
    void Destruct();
};

struct UnitIsLevied final : UnitRequirement {
    // Linux XP2 RVA 0x26346e0
    explicit UnitIsLevied(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitChanged(const PlotUnit&);

public:
    // XP2 declaration 0x23f4380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f4450
    // XP2 declaration 0x23f44b0
    void Destruct();
};

struct UnitIsCombat final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x23979c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24356d0
    void Destruct();
    // XP2 declaration 0x255ce50
    static void Construct();
};

} // namespace c6::requirements
