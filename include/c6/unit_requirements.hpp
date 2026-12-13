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
    // Linux XP2 RVA 0x25b4530
    explicit GreatPersonTypeMatches(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGreatPersonCreated(const PlotUnit*, std::int32_t person);
private:
    std::int32_t type_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::GreatPersonTypeMatches
public:
    // XP2 declaration 0x23b58e0
    // XP2 declaration 0x23b5940
    virtual ~GreatPersonTypeMatches();  // virtual slot 0
    // XP2 declaration 0x23b57a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitAdjacentToOwnerTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x2555490
    explicit UnitAdjacentToOwnerTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitAdjacentToOwnerTerritory
public:
    // XP2 declaration 0x2395fd0
    // XP2 declaration 0x2396030
    virtual ~UnitAdjacentToOwnerTerritory();  // virtual slot 0
    // XP2 declaration 0x2395ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitDomainMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDomainMatches
public:
    // XP2 declaration 0x2435630
    virtual ~UnitDomainMatches();  // virtual slot 0
    // XP2 declaration 0x2558460
    UnitDomainMatches();
    // XP2 declaration 0x23968d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitEraTypeMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitEraTypeMatches
public:
    // XP2 declaration 0x2435650
    virtual ~UnitEraTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2558c40
    UnitEraTypeMatches();
    // XP2 declaration 0x2396a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitInEnemyTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x255ae10
    explicit UnitInEnemyTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInEnemyTerritory
public:
    // XP2 declaration 0x2397190
    // XP2 declaration 0x23971f0
    virtual ~UnitInEnemyTerritory();  // virtual slot 0
    // XP2 declaration 0x23970b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitInFormation final : UnitRequirement {
    // Linux XP2 RVA 0x255b620
    explicit UnitInFormation(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitFormationChanged(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInFormation
public:
    // XP2 declaration 0x2397460
    // XP2 declaration 0x23974c0
    virtual ~UnitInFormation();  // virtual slot 0
    // XP2 declaration 0x2397390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitInOwnerTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x255be40
    explicit UnitInOwnerTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
    void OnPlotAnnexed(const Map::Plot*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInOwnerTerritory
public:
    // XP2 declaration 0x2397720
    // XP2 declaration 0x23977a0
    virtual ~UnitInOwnerTerritory();  // virtual slot 0
    // XP2 declaration 0x23975b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitIsBarbarian final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitIsBarbarian
public:
    // XP2 declaration 0x24356b0
    virtual ~UnitIsBarbarian();  // virtual slot 0
    // XP2 declaration 0x255c670
    UnitIsBarbarian();
    // XP2 declaration 0x2397910
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitNearReligiousCity
public:
    // XP2 declaration 0x2397c90
    // XP2 declaration 0x2397d40
    virtual ~UnitNearReligiousCity();  // virtual slot 0
    // XP2 declaration 0x2397a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitOnCoast
public:
    // XP2 declaration 0x2398100
    // XP2 declaration 0x2398160
    virtual ~UnitOnCoast();  // virtual slot 0
    // XP2 declaration 0x2397fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitOnHomeContinent final : UnitRequirement {
    // Linux XP2 RVA 0x255e6a0
    explicit UnitOnHomeContinent(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitOnHomeContinent
public:
    // XP2 declaration 0x2398350
    // XP2 declaration 0x23983b0
    virtual ~UnitOnHomeContinent();  // virtual slot 0
    // XP2 declaration 0x2398270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitPromotionClassMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitPromotionClassMatches
public:
    // XP2 declaration 0x24356f0
    virtual ~UnitPromotionClassMatches();  // virtual slot 0
    // XP2 declaration 0x255eeb0
    UnitPromotionClassMatches();
    // XP2 declaration 0x23984e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitTagMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitTagMatches
public:
    // XP2 declaration 0x2435710
    virtual ~UnitTagMatches();  // virtual slot 0
    // XP2 declaration 0x255f690
    UnitTagMatches();
    // XP2 declaration 0x23986e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitTypeMatches final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitTypeMatches
public:
    // XP2 declaration 0x2435730
    virtual ~UnitTypeMatches();  // virtual slot 0
    // XP2 declaration 0x255fe70
    UnitTypeMatches();
    // XP2 declaration 0x23988b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitEmbarked final : UnitRequirement {
    // Linux XP2 RVA 0x25de230
    explicit UnitEmbarked(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitEmbarked
public:
    // XP2 declaration 0x23c9d60
    // XP2 declaration 0x23c9dc0
    virtual ~UnitEmbarked();  // virtual slot 0
    // XP2 declaration 0x23c9c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitInEmergencyTargetTerritory final : UnitRequirement {
    // Linux XP2 RVA 0x25dea40
    explicit UnitInEmergencyTargetTerritory(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInEmergencyTargetTerritory
public:
    // XP2 declaration 0x23c9f80
    // XP2 declaration 0x23c9fe0
    virtual ~UnitInEmergencyTargetTerritory();  // virtual slot 0
    // XP2 declaration 0x23c9ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitIsLevied final : UnitRequirement {
    // Linux XP2 RVA 0x26346e0
    explicit UnitIsLevied(UnitConditions& data) : UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitChanged(const PlotUnit&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitIsLevied
public:
    // XP2 declaration 0x23f4450
    // XP2 declaration 0x23f44b0
    virtual ~UnitIsLevied();  // virtual slot 0
    // XP2 declaration 0x23f4380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitIsCombat final : UnitConstant {
    using UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitIsCombat
public:
    // XP2 declaration 0x24356d0
    virtual ~UnitIsCombat();  // virtual slot 0
    // XP2 declaration 0x255ce50
    UnitIsCombat();
    // XP2 declaration 0x23979c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
