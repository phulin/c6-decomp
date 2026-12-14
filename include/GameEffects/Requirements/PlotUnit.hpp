#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace Simulation::Requirements {

using PlotUnit = GameCore::Unit::Instance;

class PlotPairRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit PlotPairRequirement(PlotConditions& data) : data_(data) {}
protected:
    using Int = std::int32_t;
    PlotConditions& data_;
    PlotSubscriptions events_{};
    Int minimum_ = 1, maximum_ = 1;
    void Range(const Parameters&);
    bool InRange(PlotCoord, PlotCoord) const;
    bool BothFixed() const;
    const PlotUnit* CascadeUnit() const;
    Int CascadePlayer() const;
    const GameCore::Map::IInstance::Plot* ContextUnitPlot() const;
    void MovedInRange(PlotCoord from, PlotCoord to, bool include_center);
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238c130
// Linux XP2 RVA 0x238c1b0
struct PlotAdjacentToOwner final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x253f490
    explicit PlotAdjacentToOwner(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c52d0
// Linux XP2 RVA 0x23c5380
struct PlotAdjacentToOwnerAtWar final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x25d4310
    explicit PlotAdjacentToOwnerAtWar(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
    void OnWarDeclared(Int first, Int second);
    void OnPeaceDeclared(Int first, Int second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c4a60
// Linux XP2 RVA 0x23c4ac0
struct PlotAdjacentFriendlyTerritory final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x25d32c0
    explicit PlotAdjacentFriendlyTerritory(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot*) override;
    void OnPlotAnnexed(const Plot*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c84c0
// Linux XP2 RVA 0x23c85b0
struct PlotUnitCityHasAnyDistrict final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25da120
    explicit PlotUnitCityHasAnyDistrict(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
    void OnDistrictUpdated(const Simulation::DistrictWork*);
private:
    bool functioning_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c8b50
// Linux XP2 RVA 0x23c8c20
struct PlotUnitCityHasDistrictSameOwner final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25da9d0
    explicit PlotUnitCityHasDistrictSameOwner(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnDistrictUpdated(const Simulation::DistrictWork*);
private:
    Int district_ = -1;
    bool exact_ = false, functioning_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c8e70
// Linux XP2 RVA 0x23c8ed0
struct PlotUnitEmbarked final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25db230
    explicit PlotUnitEmbarked(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnUnitMoved();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238a860
// Linux XP2 RVA 0x238a8d0
struct PlotAdjacentFriendlyUnitTagMatches final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x253aba0
    explicit PlotAdjacentFriendlyUnitTagMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool IsFriendlyUnit(Int observer, Int owner) const;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&, Simulation::PlotCoord from, Simulation::PlotCoord to);
private:
    bool Tagged(const Simulation::Requirements::PlotUnit&) const;
    std::vector<bool> types_{};
    bool center_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238b030
// Linux XP2 RVA 0x238b090
struct PlotAdjacentFriendlyUnitTypeMatches final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x253b9f0
    explicit PlotAdjacentFriendlyUnitTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool TestUnit(Int observer, const Simulation::Requirements::PlotUnit&) const;
    bool IsFriendlyUnit(Int observer, Int owner) const;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&, Simulation::PlotCoord from, Simulation::PlotCoord to);
private:
    Int type_ = -1;
    bool center_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238c950
// Linux XP2 RVA 0x238c9b0
struct PlotAdjacentUnitTypeMatches final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x2540d00
    explicit PlotAdjacentUnitTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
private:
    Int type_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2390600
// Linux XP2 RVA 0x2390660
struct PlotUnitTypeMatches final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x254d5f0
    explicit PlotUnitTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
private:
    Int type_ = -1, layer_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c7e90
// Linux XP2 RVA 0x23c7f00
struct PlotNearbyFriendlyUnitTagMatches final : Simulation::Requirements::PlotPairRequirement {
    // Linux XP2 RVA 0x25d98c0
    explicit PlotNearbyFriendlyUnitTagMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::PlotUnit&);
private:
    std::string tag_{};
    bool matched_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2390140
// Linux XP2 RVA 0x23901a0
struct PlotUnitFlanked final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x254cde0
    explicit PlotUnitFlanked(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnUnitMoved();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
