#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"

#include <string>
#include <vector>

namespace GameCore::Unit::Operations::XP2 {

class RestRepair : public GameCore::Unit::Operations::RestRepair {
public:
    explicit RestRepair(const Simulation::RestRepair::Rules& rules);
    // XP2 declaration 0x2dc7f00
    static void Register();
    // XP2 declaration 0x2dc7f30
    static GameCore::Unit::Operations::XP2::RestRepair * Create();
    static GameCore::UnitOperationTypes GetOperationType(const Simulation::SkipTurn::Context&);
    // XP2 declaration 0x2dc7fd0
    static void Construct();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only, std::vector<std::string>* failures) const;
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~RestRepair() override;
};

} // namespace GameCore::Unit::Operations::XP2
