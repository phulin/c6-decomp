#include "GameCore/Context/Configuration.inl"
#include "GameCore/Rules/Cities/Functions.hpp"

#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Rules/Cities/Functions.cpp.h"

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(
    const GameCore::Player::Instance& kToPlayer,
    const GameCore::Player::Instance& kWonderPlayer,
    const GameCore::Definition::Building& kWonderDefinition,
    const GameCore::PlotCoord& kWonderLocation) {
    Localization::String szMessage;
    Localization::String szSummary;
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE");
        szMessage = szLookup;
    }
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_SUMMARY");
        szSummary = szLookup;
    }

    const auto& kConfiguration = GameCore::Context::Globals::GetConfiguration();
    const auto& kPlayerConfiguration =
        kConfiguration->GetPlayerConfiguration(
            static_cast<uint>(kWonderPlayer.GetID()));
    szSummary << kPlayerConfiguration.GetPlayerName();
    szSummary << kWonderDefinition.GetName();

    if (kToPlayer.GetVisibility().IsVisible(kWonderLocation)) {
        GameCore::Reporting::Notification::Send(
            kToPlayer.GetID(),
            GameCore::Reporting::Notification::Type(0x7cacc6ff),
            kWonderLocation, szMessage, szSummary);
        return;
    }

    Data::TypedVariantVectorMap kDummyValues;
    GameCore::Reporting::Notification::Send(
        kToPlayer.GetID(),
        GameCore::Reporting::Notification::Type(0x7cacc6ff),
        szMessage, szSummary, kDummyValues);
}

// Linux XP2 RVA 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(
    const GameCore::Player::Instance& kToPlayer,
    const GameCore::Definition::Building& kWonderDefinition) {
    Data::TypedVariantVectorMap kDummyValues;
    Localization::String szMessage;
    Localization::String szSummary;
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE");
        szMessage = szLookup;
    }
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_UNMET_PLAYER_SUMMARY");
        szSummary = szLookup;
    }
    szSummary << kWonderDefinition.GetName();

    GameCore::Reporting::Notification::Send(
        kToPlayer.GetID(),
        GameCore::Reporting::Notification::Type(0x7cacc6ff),
        szMessage, szSummary, kDummyValues);
}

} // namespace GameCore::Rules::Cities
