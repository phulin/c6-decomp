#pragma once

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroGrantRandomTechBoost : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(c6::unit_commands::Manager&, HeroCommands&);
    static std::unique_ptr<HeroGrantRandomTechBoost> Create(HeroCommands&);
    explicit HeroGrantRandomTechBoost(HeroCommands&);
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    std::uint32_t AnalyzePlotTarget(const Actor&, const HeroPlot&) const;
    void Start(Actor&, const Command&) override;
    using HeroBaseHandler::MakeRequest;
    static Request MakeRequest(const c6::unit_commands::Manager&);
    ~HeroGrantRandomTechBoost() override;
private:
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH = 1976160056;
};

} // namespace GameCore::Unit::Commands
