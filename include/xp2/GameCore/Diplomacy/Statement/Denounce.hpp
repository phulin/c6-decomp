#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class Denounce : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x2919820
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x29199c0
    virtual ~Denounce();
};

} // namespace xp2::GameCore::Diplomacy::Statement
