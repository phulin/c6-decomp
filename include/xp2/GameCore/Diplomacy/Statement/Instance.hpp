#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class Instance {
public:
    // XP2 declaration 0x2918110
    // XP2 declaration 0x2918120
    virtual ~Instance();
protected:
    // XP2 declaration 0x29187a0
    // DWARF: virtual bool GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetDefaultNotificationText(const char * szKey, xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x2918960
    // DWARF: virtual bool GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetDefaultNotificationText(const char * szKey, const char * szSuffix, xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
private:
    GameCore::Diplomacy::Statement::Types::Type m_eType;  // 0x8
    GameCore::Diplomacy::Statement::SubTypes::Type m_eSubType;  // 0xc
    GameCore::PlayerTypes m_eInitiator;  // 0x10
    GameCore::PlayerTypes m_eFromPlayer;  // 0x14
    GameCore::PlayerTypes m_eToPlayer;  // 0x18
    GameCore::Diplomacy::SessionID m_idSession;  // 0x1c
    GameCore::Diplomacy::MoodTypes::Type m_eFromPlayerMood;  // 0x20
    GameCore::Diplomacy::MoodTypes::Type m_eToPlayerMood;  // 0x24
    GameCore::Diplomacy::AI::AiStateInformation m_xAiStateInformation;  // 0x28
    GameCore::Diplomacy::Statement::ResponseTypes::Type m_eResponseType;  // 0x34
};

} // namespace xp2::GameCore::Diplomacy::Statement
