#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroForceLevyMilitary : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroForceLevyMilitary> Create(HeroCommands& state);
    explicit HeroForceLevyMilitary(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
protected:
    bool CanLevyPlayerMilitary(int owner, int minor, Values* results) const;
public:
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d864f0
    using HeroBaseHandler::MakeRequest;
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroForceLevyMilitary() override;
};

} // namespace GameCore::Unit::Commands
