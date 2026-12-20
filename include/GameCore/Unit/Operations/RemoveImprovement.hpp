#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace GameCore::Map::Improvement { struct Builder; }

namespace GameCore::Unit::Operations {

class RemoveImprovement : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da9d20
    static bool Register(Simulation::UnitOperations::Registry&, Map::Improvement::Builder&);
    // XP2 declaration 0x2da9d50
    static std::unique_ptr<RemoveImprovement> Create(Map::Improvement::Builder&);
    // XP2 declaration 0x2da9dc0
    explicit RemoveImprovement(Map::Improvement::Builder&);
    // XP2 declaration 0x2da9df0
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
protected:
    Map::Improvement::Builder& world;
public:
    ~RemoveImprovement() override;
};

} // namespace GameCore::Unit::Operations
