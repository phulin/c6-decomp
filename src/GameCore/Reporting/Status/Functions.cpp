#include "GameCore/Reporting/Status/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Reporting/Status/Functions.cpp.h"

namespace GameCore::Reporting::Status {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d4c300
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d4c310
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d4c320
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

// Linux XP2 RVA 0x2d4c330
void Send(uint parentEventId, PlayerTypes player, Localization::String& message) {
    if (!IsEnabled() || IsSuspended()) return;

    Data::TypedVariantMap status;
    status.SetVariant(0xf06a2af2u, static_cast<unsigned int>(player));
    status.SetVariant(0xc4d568d1u, message.toUTF8());
    status.SetVariant(0x0b7da8dau, static_cast<unsigned int>(StatusTypes::DEFAULT));
    Context::Globals::GetEngineUtility()->SendStatus(parentEventId, player, status);
}

// Linux XP2 RVA 0x2d4c590
void Send(StatusTypes type, uint parentEventId, PlayerTypes player, GossipTypes subtype, Localization::String& message) {
    if (!IsEnabled() || IsSuspended()) return;

    Data::TypedVariantMap status;
    status.SetVariant(0xf06a2af2u, static_cast<unsigned int>(player));
    status.SetVariant(0xc4d568d1u, message.toUTF8());
    status.SetVariant(0x0b7da8dau, static_cast<unsigned int>(type));
    status.SetVariant(0xa1e5a149u, static_cast<int>(subtype));
    Context::Globals::GetEngineUtility()->SendStatus(parentEventId, player, status);
}

} // namespace GameCore::Reporting::Status
