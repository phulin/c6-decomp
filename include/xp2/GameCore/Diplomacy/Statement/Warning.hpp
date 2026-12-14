#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class Warning : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291c7d0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x291cb10
    virtual ~Warning();
};

} // namespace xp2::GameCore::Diplomacy::Statement
