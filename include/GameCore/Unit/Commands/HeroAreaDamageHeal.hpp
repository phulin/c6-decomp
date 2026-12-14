#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroAreaDamageHeal : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroAreaDamageHeal> Create(HeroCommands& state);
    explicit HeroAreaDamageHeal(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d840a0
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d840e0
    using HeroBaseHandler::MakeRequest;
    static GameCore::Unit::Commands::Request MakeRequest();
    ~HeroAreaDamageHeal() override;
private:
    int m_iStrength;  // 0x24
};

} // namespace GameCore::Unit::Commands
