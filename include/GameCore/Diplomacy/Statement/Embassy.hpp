#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "c6/diplomacy/war_declaration.hpp"

namespace GameCore::Diplomacy::Statement {

class Embassy : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x2919a70
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2919c00
    virtual ~Embassy();
};

} // namespace GameCore::Diplomacy::Statement
