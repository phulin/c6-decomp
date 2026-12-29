#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/String/Buffer.inl"
#include "au/GameCore/Diplomacy/Statement/InstanceNotification.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29187a0
bool Instance::GetDefaultNotificationText(const char* szKey, Localization::String& kMessage,
                                          Localization::String& kSummary) const {
    const char* szSuffix = nullptr;
    if (GetResponseType() == ResponseTypes::Type::INITIAL)
        szSuffix = "INITIAL";
    else if (GetResponseType() == ResponseTypes::Type::POSITIVE)
        szSuffix = "POSITIVE";
    else if (GetResponseType() == ResponseTypes::Type::NEGATIVE)
        szSuffix = "NEGATIVE";
    else
        return false;

    String::Buffer<256, String::ASCII> key;
    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_MESSAGE_%s", szKey, szSuffix);
    kMessage = Localization::Lookup(key.c_str());
    kMessage << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();

    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_SUMMARY_%s", szKey, szSuffix);
    kSummary = Localization::Lookup(key.c_str());
    kSummary << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();
    return true;
}

// Linux XP2 RVA 0x2918960
bool Instance::GetDefaultNotificationText(const char* szKey, const char* szSuffix,
                                          Localization::String& kMessage, Localization::String& kSummary) const {
    if (!szSuffix) return false;

    String::Buffer<256, String::ASCII> key;
    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_MESSAGE_%s", szKey, szSuffix);
    kMessage = Localization::Lookup(key.c_str());
    kMessage << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();

    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_SUMMARY_%s", szKey, szSuffix);
    kSummary = Localization::Lookup(key.c_str());
    kSummary << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();
    return true;
}

} // namespace GameCore::Diplomacy::Statement
