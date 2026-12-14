#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy {

class Manager {
public:
    // XP2 declaration 0x2911220
    static const char * GetSafeKeyName(unsigned int uiKey);
    // XP2 declaration 0x2911240
    static const char * GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize);
    // XP2 declaration 0x2912270
    static void Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage);
    // XP2 declaration 0x2912990
    static void Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage);
    // XP2 declaration 0x2912fe0
    static void Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage);
    // XP2 declaration 0x2914040
    static bool FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x29143a0
    static bool FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2914760
    // DWARF: static Localization::String FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    static xp2::Type<"Localization::String"> FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
};

} // namespace xp2::GameCore::Diplomacy
