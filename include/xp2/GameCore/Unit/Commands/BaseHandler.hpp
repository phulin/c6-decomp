#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Commands {

class BaseHandler {
public:
    // XP2 declaration 0x2d7d0c0
    BaseHandler();
    // XP2 declaration 0x2d7d1c0
    // XP2 declaration 0x2d7e940
    virtual ~BaseHandler();
    // XP2 declaration 0x2d7e880
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual xp2::Type<"Localization::String"> GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
private:
    GameCore::UnitCommandTypes m_eCommandType;  // 0x8
    unsigned int m_uiCommandTypeHash;  // 0xc
};

} // namespace xp2::GameCore::Unit::Commands
