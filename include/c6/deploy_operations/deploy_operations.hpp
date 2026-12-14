#pragma once

#include "xp2/types.hpp"

#include "c6/diplomacy/relations.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"

namespace c6::deploy_operations {

namespace ops = skip_turn;
using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;
using unit_operations::SingleLocation;
using Movement = movement::PathFeature::Movement;

struct UnitMovements {
    std::vector<Movement> rows{};
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] const Movement* At(Hash) const;

};

struct Feature {
    UnitMovements movements{};
    [[nodiscard]] const UnitMovements& GetUnitMovements() const;
};

[[nodiscard]] bool IsAllowPassthrough(const Movement&);
[[nodiscard]] bool IsAllowDestination(const Movement&);
[[nodiscard]] const char* GetPromotionClass(const initialization::UnitType&);
[[nodiscard]] const CaptureDistrict* FindSlot(std::span<const CaptureDistrict>, Hash);
[[nodiscard]] const CaptureDistrict* FindDistrict(const ImprovementCapture&, Hash);

// Share the live map, rosters, and parent links with ReBase.
struct World {
    const teleport_operations::World& transport;
    const diplomacy::DiplomaticRelations& relations;
    std::map<Id, Feature> features{};

    [[nodiscard]] const initialization::StartingUnit* GetUnit(initialization::Occupant) const;
};

struct Deploy final : unit_operations::PreviewHandler {
    const World& world;
    explicit Deploy(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<Deploy> Create(const World&);
    static bool Register(Registry&, const World&);
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    [[nodiscard]] SingleLocation* EditParameters(ops::Parameters*) const;
    [[nodiscard]] const SingleLocation* GetParameters(const ops::Parameters*) const;
    [[nodiscard]] bool CanDeployInPlot(const ops::Manager&, const Map::Plot*) const;
    void Inspect(const ops::Manager&, PlotCoord origin, Id range, const Map::Plot&, Rebase::Locations&) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;
    void Start(ops::Manager*, const ops::Node&, ops::StartData&) const;
    // Adapter for the queue's non-null interface.
    void Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const override {
        Start(&actor, node, data);
    }

public:
    // XP2 declaration 0x2d9c440
    void Destruct();
};

struct Patrol {
    using Unit = movement::Unit;
    const movement::Placement& placement;
    // Air defense against the supplied attacker. The unit holds resolved GetCombat(false).
    std::function<Id(const Unit& defender, const Unit& attacker)> defense_modifier_q8;

    [[nodiscard]] bool IsBetterInterceptorThan(const Unit* candidate, const Unit* best,
                                               const Unit* attacker) const;
    [[nodiscard]] const Unit* GetBestInterceptor(PlotCoord, const Unit* excluded, Id defender_owner,
                                                Id attacker_owner, const Unit* attacker, Hash flags) const;
};

} // namespace c6::deploy_operations
