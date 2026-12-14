#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroDestroyDevelopment : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroDestroyDevelopment> Create(HeroCommands& state);
    explicit HeroDestroyDevelopment(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d85e20
    using HeroBaseHandler::MakeRequest;
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroDestroyDevelopment() override;
};

} // namespace GameCore::Unit::Commands
