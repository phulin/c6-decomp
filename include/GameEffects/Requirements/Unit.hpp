#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/PlotUnit.hpp"

namespace GameCore::Game { struct GreatPeople; }
namespace Simulation::Combat { struct ProposedCombat; }
namespace GameCore::City { struct Instance; }
namespace Simulation::Initialization { struct StartingGrants; }

namespace Simulation::Requirements {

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
    std::function<const Combat::ProposedCombat*(const Object&)> proposal{};
    std::function<bool(const Object&)> has_unit{};
    Signal<const PlotUnit&> formation_changed{}, levied{};
    Signal<const GameCore::City::Instance*, Int, Int> city_religion{};
    Signal<const GameCore::City::Instance*> conquered{};
    const GameCore::Game::GreatPeople* people = nullptr;

    Initialization::StartingGrants& Grants() const;
    const PlotUnit* Unit(const Object&) const;
    bool HasUnit(const Object&) const;
    const PlotUnit* Participant(const Object& context, const Object& subject) const;
    UnitArguments Arguments(const Parameters&) const;
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
};

struct UnitConstant : GameEffects::Requirements::ConstRequirement {
    explicit UnitConstant(UnitConditions& data) : data_(data) {}
protected:
    UnitConditions& data_;
};

struct UnitRequirement : PlotPairRequirement {
    explicit UnitRequirement(UnitConditions& data) : PlotPairRequirement(data.plots), units_(data) {}
protected:
    UnitConditions& units_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b58e0
// Linux XP2 RVA 0x23b5940
struct GreatPersonTypeMatches final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x25b4530
    explicit GreatPersonTypeMatches(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGreatPersonCreated(const Simulation::Requirements::PlotUnit*, std::int32_t person);
private:
    std::int32_t type_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2395fd0
// Linux XP2 RVA 0x2396030
struct UnitAdjacentToOwnerTerritory final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x2555490
    explicit UnitAdjacentToOwnerTerritory(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2435630
struct UnitDomainMatches final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2558460
    static void Construct();
};

// Linux XP2 RVA 0x2435650
struct UnitEraTypeMatches final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2558c40
    static void Construct();
};

// Linux XP2 RVA 0x2397190
// Linux XP2 RVA 0x23971f0
struct UnitInEnemyTerritory final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x255ae10
    explicit UnitInEnemyTerritory(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2397460
// Linux XP2 RVA 0x23974c0
struct UnitInFormation final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x255b620
    explicit UnitInFormation(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitFormationChanged(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2397720
// Linux XP2 RVA 0x23977a0
struct UnitInOwnerTerritory final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x255be40
    explicit UnitInOwnerTerritory(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
    void OnPlotAnnexed(const GameCore::Map::IInstance::Plot*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24356b0
struct UnitIsBarbarian final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x255c670
    static void Construct();
};

// Linux XP2 RVA 0x2397c90
// Linux XP2 RVA 0x2397d40
struct UnitNearReligiousCity final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x255d640
    explicit UnitNearReligiousCity(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
    void OnCityChangedReligion(Int previous, Int next);
    void OnCityChanged(const GameCore::City::Instance*);
private:
    bool friendly_city_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2398100
// Linux XP2 RVA 0x2398160
struct UnitOnCoast final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x255de90
    explicit UnitOnCoast(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
private:
    bool water_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2398350
// Linux XP2 RVA 0x23983b0
struct UnitOnHomeContinent final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x255e6a0
    explicit UnitOnHomeContinent(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24356f0
struct UnitPromotionClassMatches final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x255eeb0
    static void Construct();
};

// Linux XP2 RVA 0x2435710
struct UnitTagMatches final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x255f690
    static void Construct();
};

// Linux XP2 RVA 0x2435730
struct UnitTypeMatches final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x255fe70
    static void Construct();
};

// Linux XP2 RVA 0x23c9d60
// Linux XP2 RVA 0x23c9dc0
struct UnitEmbarked final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x25de230
    explicit UnitEmbarked(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c9f80
// Linux XP2 RVA 0x23c9fe0
struct UnitInEmergencyTargetTerritory final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x25dea40
    explicit UnitInEmergencyTargetTerritory(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f4450
// Linux XP2 RVA 0x23f44b0
struct UnitIsLevied final : Simulation::Requirements::UnitRequirement {
    // Linux XP2 RVA 0x26346e0
    explicit UnitIsLevied(Simulation::Requirements::UnitConditions& data) : Simulation::Requirements::UnitRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitChanged(const Simulation::Requirements::PlotUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24356d0
struct UnitIsCombat final : Simulation::Requirements::UnitConstant {
    using Simulation::Requirements::UnitConstant::UnitConstant;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x255ce50
    static void Construct();
};

} // namespace GameEffects::Requirements
