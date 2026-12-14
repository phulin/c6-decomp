#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Unit::Operations::XP2 {

class Repair : public GameCore::Unit::Operations::Repair {
    using World = Simulation::UnitPillage::World;
    using Manager = GameCore::Unit::Operations::Manager;
    using Preview = Simulation::UnitPillage::Preview;

public:
    explicit Repair(World&);
    static std::unique_ptr<Repair> Create(World&);
    static bool Register(Simulation::UnitOperations::Registry&, World&);
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static std::uint32_t GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    bool CanStart(const Manager&, std::optional<Simulation::PlotCoord>, bool visible_only, Preview*) const;
    ~Repair() override;
};

} // namespace GameCore::Unit::Operations::XP2
