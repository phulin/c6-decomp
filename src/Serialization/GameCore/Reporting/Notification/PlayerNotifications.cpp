#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Functions.hpp"
#include "au/Serialization/GameCore/Reporting/Notification/PlayerNotifications.cpp.h"

namespace Serialization {

static const int CurrentVersion_Reporting_Notification_PlayerNotifications = 1;

// Linux XP2 RVA 0x2d305c0
OStream& operator<<(OStream& saveTo,
                    const GameCore::Reporting::Notification::PlayerNotifications& readFrom) {
    saveTo << CurrentVersion_Reporting_Notification_PlayerNotifications;
    saveTo << readFrom.m_ePlayer;
    saveTo << readFrom.m_uiNextID;
    saveTo << static_cast<int>(readFrom.m_lstNotifications.size());
    for (auto itr = readFrom.m_lstNotifications.begin(); itr != readFrom.m_lstNotifications.end(); ++itr) {
        saveTo << static_cast<uint>((*itr)->GetType());
        (*itr)->Write(saveTo);
    }
    return saveTo;
}

// Linux XP2 RVA 0x2d306c0
IStream& operator>>(IStream& loadFrom,
                    GameCore::Reporting::Notification::PlayerNotifications& writeTo) {
    writeTo.Uninitialize();
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> writeTo.m_ePlayer;
    loadFrom >> writeTo.m_uiNextID;
    uint32 uiCount;
    loadFrom >> uiCount;
    while (uiCount--) {
        uint32 uiType;
        loadFrom >> uiType;
        GameCore::Reporting::Notification::Instance* pkInstance =
            GameCore::Reporting::Notification::Manager::Edit().Create(
                static_cast<GameCore::Notifications::Types>(uiType), GameCore::PlayerTypes::NO_PLAYER,
                false, nullptr);
        pkInstance->Read(loadFrom);
        writeTo.m_lstNotifications.push_back(pkInstance);
    }
    return loadFrom;
}

} // namespace Serialization
