#pragma once

#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace Simulation::Harvest { struct World; }

namespace GameCore::Unit::Operations {

class RemoveFeature : public BaseHandler {
protected:
    using World = Simulation::Harvest::World;
    using StartingUnit = GameCore::Unit::Instance;
    World& world;
    std::int32_t ClearAndAward(GameCore::Unit::Operations::Manager&, StartingUnit&, std::int32_t feature) const;

public:
    explicit RemoveFeature(World&);
    ~RemoveFeature() override;
    static bool Register(Simulation::UnitOperations::Registry&, World&);
    static std::unique_ptr<RemoveFeature> Create(World&);
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    virtual std::int32_t ObtainYield(std::int32_t player, std::int32_t feature, const StartingUnit&) const;
    void Start(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
