#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class DeclareWar : public GameCore::Diplomacy::Statement::Instance {
protected:
    // XP2 declaration 0x2918e80
    DeclareWar(GameCore::Diplomacy::Statement::Types::Type eType);
public:
    // XP2 declaration 0x2919040
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x2919260
    virtual ~DeclareWar();
};

} // namespace xp2::GameCore::Diplomacy::Statement
