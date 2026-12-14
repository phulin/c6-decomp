#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "c6/diplomacy/war_declaration.hpp"

namespace GameCore::Diplomacy::Statement {

class DeclareFriend : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x2918ca0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2918e60
    virtual ~DeclareFriend();
};

} // namespace GameCore::Diplomacy::Statement
