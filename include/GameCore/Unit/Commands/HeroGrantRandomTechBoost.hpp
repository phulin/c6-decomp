#pragma once

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroGrantRandomTechBoost : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d86ce0
    static void Register();
    static std::unique_ptr<HeroGrantRandomTechBoost> Create(HeroCommands&);
    explicit HeroGrantRandomTechBoost(HeroCommands&);
    // XP2 declaration 0x2d86e20
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    // XP2 declaration 0x2d870e0
    // DWARF: static GameCore::Unit::Commands::HeroBaseHandler::TargetResult AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    static xp2::Type<"GameCore::Unit::Commands::HeroBaseHandler::TargetResult"> AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d871e0
    void Start(Actor&, const Command&) override;
    // XP2 declaration 0x2d873b0
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroGrantRandomTechBoost() override;
private:
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH = 1976160056;
};

} // namespace GameCore::Unit::Commands
