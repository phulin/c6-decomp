#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/ProposeAction.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class MakeAlliance : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x291a780
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x291a910
    virtual ~MakeAlliance();
};

} // namespace xp2::GameCore::Diplomacy::Statement
