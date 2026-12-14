#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class FirstMeeting : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291a180
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x291a3a0
    virtual ~FirstMeeting();
private:
    GameCore::PlotCoord m_HospitalityCityCoord;  // 0x38
};

} // namespace xp2::GameCore::Diplomacy::Statement
