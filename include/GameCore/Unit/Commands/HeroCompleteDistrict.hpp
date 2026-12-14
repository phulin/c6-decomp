#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroCompleteDistrict : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroCompleteDistrict> Create(HeroCommands& state);
    explicit HeroCompleteDistrict(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d84af0
    using HeroBaseHandler::MakeRequest;
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroCompleteDistrict() override;
};

} // namespace GameCore::Unit::Commands
