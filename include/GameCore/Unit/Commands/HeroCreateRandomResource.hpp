#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroCreateRandomResource : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroCreateRandomResource> Create(HeroCommands& state);
    explicit HeroCreateRandomResource(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool ResourceIsValidAtTarget(int index, const HeroPlot& plot) const;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d85240
    using HeroBaseHandler::MakeRequest;
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroCreateRandomResource() override;
};

} // namespace GameCore::Unit::Commands
