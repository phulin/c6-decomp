#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "au/GameCore/Messages/PlayerConnectionChange.cpp.h"

namespace GameCore::Configuration::Player {
extern Data::VariantKey Key_SlotStatus;
}

// Linux XP2 RVA 0x2d26c00
bool GameCore::Messages::PlayerConnectionChange::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerConnectionChange::ms_szIntanceName = "PlayerConnectionChange";

// Linux XP2 RVA 0x2d264f0
PlayerConnectionChange::PlayerConnectionChange()
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_bConnecting(false),
      m_bkicked(false) {}

// Linux XP2 RVA 0x2d26530
PlayerConnectionChange::PlayerConnectionChange(GameCore::PlayerTypes ePlayer,
                                               bool connecting, bool kicked)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_bConnecting(connecting),
      m_bkicked(kicked) {}

// Linux XP2 RVA 0x2d26580
void PlayerConnectionChange::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) > 63u) {
        return;
    }

    GameCore::Configuration::Player::Instance& playerConfiguration =
        GameCore::Context::Globals::GetContext()
            ->EditConfiguration().EditPlayerConfiguration(
            static_cast<unsigned int>(m_ePlayer));

    if (m_bConnecting) {
        if (playerConfiguration.GetSlotStatus() !=
            GameCore::SlotStatus::SS_OBSERVER) {
            playerConfiguration.SetSlotStatus(GameCore::SlotStatus::SS_TAKEN);
            const uint slotStatusKey =
                GameCore::Configuration::Player::Key_SlotStatus;
            GameCore::Reporting::ConfigurationEvent::Send(
                GameCore::Reporting::ConfigurationEvent::Type(
                    0x6d134254u, slotStatusKey),
                m_ePlayer,
                GameCore::Context::Globals::EditContext()
                    ->EditConfiguration().EditRootValues());
        }

        Localization::String message;
        message = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_PLAYER_CONNECTING"));
        message << playerConfiguration.GetPlayerName();
        Localization::String summary;
        summary = static_cast<const Localization::String&>(
            Localization::Lookup("LOC_NOTIFICATION_PLAYER_CONNECTING_TT"));
        summary << playerConfiguration.GetPlayerName();

        GameCore::Reporting::Notification::Send(
            GameCore::Context::Globals::GetLocalPlayer(),
            0xab88859du,
            GameCore::Player::ComponentID(
                m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
            message, summary);

        GameCore::Reporting::Event::Send(
            0x7ecbee7du,
            static_cast<int>(m_ePlayer));
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Dispatch(m_ePlayer);
        TriggerAIUpdate();
    } else {
        if (playerConfiguration.GetSlotStatus() ==
            GameCore::SlotStatus::SS_OBSERVER) {
            return;
        }
        if (playerConfiguration.GetSlotStatus() ==
            GameCore::SlotStatus::SS_COMPUTER) {
            return;
        }

        if (m_bkicked) {
            Localization::String message;
            message = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_KICKED"));
            message << playerConfiguration.GetPlayerName();
            Localization::String summary;
            summary = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_KICKED_TT"));
            summary << playerConfiguration.GetPlayerName();

            GameCore::Reporting::Notification::Send(
                GameCore::Context::Globals::GetLocalPlayer(),
                0xabd3c7bau,
                GameCore::Player::ComponentID(
                    m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
                message, summary);
        } else {
            Localization::String message;
            message = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_DISCONNECT"));
            message << playerConfiguration.GetPlayerName();
            Localization::String summary;
            summary = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_DISCONNECT_TT"));
            summary << playerConfiguration.GetPlayerName();

            GameCore::Reporting::Notification::Send(
                GameCore::Context::Globals::GetLocalPlayer(),
                0xe282348fu,
                GameCore::Player::ComponentID(
                    m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
                message, summary);
        }

        playerConfiguration.SetSlotStatus(GameCore::SlotStatus::SS_COMPUTER);
        const uint slotStatusKey =
            GameCore::Configuration::Player::Key_SlotStatus;
        GameCore::Reporting::ConfigurationEvent::Send(
            GameCore::Reporting::ConfigurationEvent::Type(0x6d134254u,
                                                          slotStatusKey),
            m_ePlayer,
            GameCore::Context::Globals::EditContext()
                ->EditConfiguration().EditRootValues());
        GameCore::Reporting::Event::Send(
            0x77d72c0du,
            static_cast<int>(m_ePlayer));
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Dispatch(m_ePlayer);
        TriggerAIUpdate();
    }
}

// Linux XP2 RVA 0x2d26ae0
void PlayerConnectionChange::PutInBufferBody(
    Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
    kStream << m_bConnecting;
    kStream << m_bkicked;
}

// Linux XP2 RVA 0x2d26b20
void PlayerConnectionChange::SetFromBufferBody(
    Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
    kStream >> m_bConnecting;
    kStream >> m_bkicked;
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d26b60
void PlayerConnectionChange::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, m_bConnecting=%i, m_bkicked=%i", m_ePlayer, m_bConnecting, m_bkicked);
}

} // namespace GameCore::Messages
