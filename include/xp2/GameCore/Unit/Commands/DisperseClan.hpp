#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class DisperseClan : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d80040
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual xp2::Type<"Localization::String"> GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d80110
    virtual ~DisperseClan();
private:
    unsigned int m_uiXPReward;  // 0x10
    GameCore::ImprovementTypes m_eBarbCampImprovement;  // 0x14
};

} // namespace xp2::GameCore::Unit::Commands
