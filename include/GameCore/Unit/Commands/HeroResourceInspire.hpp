#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroResourceInspire : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroResourceInspire> Create(HeroCommands& state);
    explicit HeroResourceInspire(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool PlotHasValidTarget(const Actor& actor, const HeroPlot& plot, Values* results) const;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d892e0
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d89370
    using HeroBaseHandler::MakeRequest;
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroResourceInspire() override;
private:
    int m_iRewardScience;  // 0x24
    int m_iRewardCulture;  // 0x28
};

} // namespace GameCore::Unit::Commands
