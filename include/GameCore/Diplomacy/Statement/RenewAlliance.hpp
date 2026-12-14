#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "c6/diplomacy/war_declaration.hpp"

namespace GameCore::Diplomacy::Statement {

class RenewAlliance : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x291be90
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291c020
    virtual ~RenewAlliance();
};

} // namespace GameCore::Diplomacy::Statement
