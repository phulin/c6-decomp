#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace GameCore::Diplomacy::Statement {

class Delegation : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x2919570
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2919700
    virtual ~Delegation();
};

} // namespace GameCore::Diplomacy::Statement
