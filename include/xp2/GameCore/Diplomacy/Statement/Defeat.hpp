#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class Defeat : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x2919330
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x29194c0
    virtual ~Defeat();
};

} // namespace xp2::GameCore::Diplomacy::Statement
