#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace Simulation::Requirements {

using PlotUnit = GameCore::Unit::Instance;

class PlotPairRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit PlotPairRequirement(PlotConditions& data);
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

struct PlotAdjacentToOwner final : SimpleRequirement {
    PlotAdjacentToOwner();
    ~PlotAdjacentToOwner() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;

    explicit PlotAdjacentToOwner(Simulation::Requirements::PlotConditions&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

private:
    int m_MinDistance = 1, m_MaxDistance = 1;
    // Retain the simulator signal endpoints if the instance dies before its leaves.
    std::shared_ptr<GameCore::Message::ISignal> context_signal_, subject_signal_;
    GameCore::Message::Handle m_OnContextMovedEventHandle, m_OnSubjectMovedEventHandle;
    Simulation::Requirements::PlotConditions* data_ = nullptr;
    Simulation::Requirements::PlotSubscriptions events_;
};

// Linux XP2 RVA 0x23c52d0
// Linux XP2 RVA 0x23c5380
struct PlotAdjacentToOwnerAtWar final : Simulation::Requirements::PlotPairRequirement {
    explicit PlotAdjacentToOwnerAtWar(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotAdjacentFriendlyTerritory(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotUnitCityHasAnyDistrict(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotUnitCityHasDistrictSameOwner(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotUnitEmbarked(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotAdjacentFriendlyUnitTagMatches(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotAdjacentFriendlyUnitTypeMatches(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotAdjacentUnitTypeMatches(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotUnitTypeMatches(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotNearbyFriendlyUnitTagMatches(Simulation::Requirements::PlotConditions& data);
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
    explicit PlotUnitFlanked(Simulation::Requirements::PlotConditions& data);
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnUnitMoved();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
