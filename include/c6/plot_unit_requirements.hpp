#pragma once

#include "c6/plot_requirements.hpp"

namespace c6::requirements {

using PlotUnit = initialization::StartingUnit;

class PlotPairRequirement : public SimpleRequirement {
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
    const Map::Plot* ContextUnitPlot() const;
    void MovedInRange(PlotCoord from, PlotCoord to, bool include_center);
};

struct PlotAdjacentToOwner final : PlotPairRequirement {
    // Linux XP2 RVA 0x253f490
    explicit PlotAdjacentToOwner(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwner
public:
    // XP2 declaration 0x238c130
    // XP2 declaration 0x238c1b0
    virtual ~PlotAdjacentToOwner();  // virtual slot 0
    // XP2 declaration 0x238bde0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToOwnerAtWar final : PlotPairRequirement {
    // Linux XP2 RVA 0x25d4310
    explicit PlotAdjacentToOwnerAtWar(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
    void OnWarDeclared(Int first, Int second);
    void OnPeaceDeclared(Int first, Int second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwnerAtWar
public:
    // XP2 declaration 0x23c52d0
    // XP2 declaration 0x23c5380
    virtual ~PlotAdjacentToOwnerAtWar();  // virtual slot 0
    // XP2 declaration 0x23c4f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentFriendlyTerritory final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x25d32c0
    explicit PlotAdjacentFriendlyTerritory(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters&) override;
    State TestAdjacentPlot(const Plot*, const Plot*) override;
    void OnPlotAnnexed(const Plot*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyTerritory
public:
    // XP2 declaration 0x23c4a60
    // XP2 declaration 0x23c4ac0
    virtual ~PlotAdjacentFriendlyTerritory();  // virtual slot 0
    // XP2 declaration 0x23c4af0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotUnitCityHasAnyDistrict final : PlotLeaf {
    // Linux XP2 RVA 0x25da120
    explicit PlotUnitCityHasAnyDistrict(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    State TestPlot(const Plot*) override;
    void OnUnitMoved(const PlotUnit&);
    void OnDistrictUpdated(const DistrictWork*);
private:
    bool functioning_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasAnyDistrict
public:
    // XP2 declaration 0x23c84c0
    // XP2 declaration 0x23c85b0
    virtual ~PlotUnitCityHasAnyDistrict();  // virtual slot 0
    // XP2 declaration 0x23c8160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotUnitCityHasDistrictSameOwner final : PlotLeaf {
    // Linux XP2 RVA 0x25da9d0
    explicit PlotUnitCityHasDistrictSameOwner(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnDistrictUpdated(const DistrictWork*);
private:
    Int district_ = -1;
    bool exact_ = false, functioning_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner
public:
    // XP2 declaration 0x23c8b50
    // XP2 declaration 0x23c8c20
    virtual ~PlotUnitCityHasDistrictSameOwner();  // virtual slot 0
    // XP2 declaration 0x23c8760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotUnitEmbarked final : PlotLeaf {
    // Linux XP2 RVA 0x25db230
    explicit PlotUnitEmbarked(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnUnitMoved();

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitEmbarked
public:
    // XP2 declaration 0x23c8e70
    // XP2 declaration 0x23c8ed0
    virtual ~PlotUnitEmbarked();  // virtual slot 0
    // XP2 declaration 0x23c8db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentFriendlyUnitTagMatches final : PlotPairRequirement {
    // Linux XP2 RVA 0x253aba0
    explicit PlotAdjacentFriendlyUnitTagMatches(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool IsFriendlyUnit(Int observer, Int owner) const;
    void OnUnitMoved(const PlotUnit&, PlotCoord from, PlotCoord to);
private:
    bool Tagged(const PlotUnit&) const;
    std::vector<bool> types_{};
    bool center_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches
public:
    // XP2 declaration 0x238a860
    // XP2 declaration 0x238a8d0
    virtual ~PlotAdjacentFriendlyUnitTagMatches();  // virtual slot 0
    // XP2 declaration 0x238a540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // No separate body
    bool CheckForUnit(GameCore::PlayerTypes, GameCore::PlotCoord, uint, GameEffects::RequirementState &);
#endif // XP2 scaffold
};

struct PlotAdjacentFriendlyUnitTypeMatches final : PlotPairRequirement {
    // Linux XP2 RVA 0x253b9f0
    explicit PlotAdjacentFriendlyUnitTypeMatches(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool TestUnit(Int observer, const PlotUnit&) const;
    bool IsFriendlyUnit(Int observer, Int owner) const;
    void OnUnitMoved(const PlotUnit&, PlotCoord from, PlotCoord to);
private:
    Int type_ = -1;
    bool center_ = false;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches
public:
    // XP2 declaration 0x238b030
    // XP2 declaration 0x238b090
    virtual ~PlotAdjacentFriendlyUnitTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238ae20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentUnitTypeMatches final : PlotPairRequirement {
    // Linux XP2 RVA 0x2540d00
    explicit PlotAdjacentUnitTypeMatches(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    Int type_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentUnitTypeMatches
public:
    // XP2 declaration 0x238c950
    // XP2 declaration 0x238c9b0
    virtual ~PlotAdjacentUnitTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238c810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotUnitTypeMatches final : PlotPairRequirement {
    // Linux XP2 RVA 0x254d5f0
    explicit PlotUnitTypeMatches(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    Int type_ = -1, layer_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitTypeMatches
public:
    // XP2 declaration 0x2390600
    // XP2 declaration 0x2390660
    virtual ~PlotUnitTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2390460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotNearbyFriendlyUnitTagMatches final : PlotPairRequirement {
    // Linux XP2 RVA 0x25d98c0
    explicit PlotNearbyFriendlyUnitTagMatches(PlotConditions& data) : PlotPairRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const PlotUnit&);
private:
    std::string tag_{};
    bool matched_ = false;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches
public:
    // XP2 declaration 0x23c7e90
    // XP2 declaration 0x23c7f00
    virtual ~PlotNearbyFriendlyUnitTagMatches();  // virtual slot 0
    // XP2 declaration 0x23c7c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotUnitFlanked final : PlotLeaf {
    // Linux XP2 RVA 0x254cde0
    explicit PlotUnitFlanked(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnUnitMoved();

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitFlanked
public:
    // XP2 declaration 0x2390140
    // XP2 declaration 0x23901a0
    virtual ~PlotUnitFlanked();  // virtual slot 0
    // XP2 declaration 0x2390080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
