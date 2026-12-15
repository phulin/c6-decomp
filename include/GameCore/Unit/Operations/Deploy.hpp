#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Movement/Plot.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace Simulation { struct ImprovementCapture; }
namespace Simulation::DeployOperations {

namespace ops = SkipTurn;
using UnitOperations::Hash;
using UnitOperations::Id;
using UnitOperations::Registry;

using Movement = Simulation::Movement::PathFeature::Movement;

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
[[nodiscard]] const char* GetPromotionClass(const Initialization::UnitType&);
[[nodiscard]] const CaptureDistrict* FindSlot(std::span<const CaptureDistrict>, Hash);
[[nodiscard]] const CaptureDistrict* FindDistrict(const ImprovementCapture&, Hash);

// Share the live map, rosters, and parent links with ReBase.
struct World {
    const TeleportOperations::World& transport;
    const GameCore::Game::DiplomaticRelations& relations;
    std::map<Id, Feature> features{};

    [[nodiscard]] const GameCore::Unit::Instance* GetUnit(GameCore::Player::ComponentID) const;
};

}

namespace GameCore::Unit::Operations {

struct Deploy final : Simulation::UnitOperations::PreviewHandler {
    const Simulation::DeployOperations::World& world;
    explicit Deploy(const Simulation::DeployOperations::World&);
    static Simulation::DeployOperations::Hash GetOperationHash();
    static Simulation::DeployOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<Deploy> Create(const Simulation::DeployOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::DeployOperations::World&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*) const;
    [[nodiscard]] const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    [[nodiscard]] bool CanDeployInPlot(const Manager&, const GameCore::Map::IInstance::Plot*) const;
    void Inspect(const Manager&, Simulation::PlotCoord origin, Simulation::DeployOperations::Id range, const GameCore::Map::IInstance::Plot&, Simulation::Rebase::Locations&) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results* = nullptr) const override;
    void Start(Manager*, const Node&, Simulation::SkipTurn::StartData&) const;
    // Adapter for the queue's non-null interface.
    void Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const override;

public:
    ~Deploy() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::DeployOperations {

struct Patrol {
    using Unit = Simulation::Movement::Unit;
    const GameCore::Rules::Players::Shared::Instance& placement;
    // Air defense against the supplied attacker. The unit holds resolved GetCombat(false).
    std::function<Id(const Unit& defender, const Unit& attacker)> defense_modifier_q8;

    [[nodiscard]] bool IsBetterInterceptorThan(const Unit* candidate, const Unit* best,
                                               const Unit* attacker) const;
    [[nodiscard]] const Unit* GetBestInterceptor(PlotCoord, const Unit* excluded, Id defender_owner,
                                                Id attacker_owner, const Unit* attacker, Hash flags) const;
};

} // namespace Simulation::DeployOperations
