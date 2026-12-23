#include "GameCore/Messages/PlayerConnectionChange.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Data/VariantKey.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/SlotStatus.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"

namespace GameCore::Configuration::Player {
extern Data::VariantKey Key_SlotStatus;
}

namespace GameCore::Reporting::Notification {
GameCore::Player::ComponentID Send(
    GameCore::PlayerTypes player, Type type,
    const GameCore::Player::ComponentID& target, Localization::String& message,
    Localization::String& summary);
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

    GameCore::Context::Instance* context =
        GameCore::Context::Globals::GetContext();
    GameCore::Configuration::Player::Instance& playerConfiguration =
        context->EditConfiguration().EditPlayerConfiguration(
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
        {
            const Localization::String& localizedMessage =
                Localization::Lookup("LOC_NOTIFICATION_PLAYER_CONNECTING");
            message = localizedMessage;
        }
        message << playerConfiguration.GetPlayerName();
        Localization::String summary;
        {
            const Localization::String& localizedSummary =
                Localization::Lookup(
                    "LOC_NOTIFICATION_PLAYER_CONNECTING_TT");
            summary = localizedSummary;
        }
        summary << playerConfiguration.GetPlayerName();

        const GameCore::PlayerTypes localPlayer =
            GameCore::Context::Globals::GetLocalPlayer();
        GameCore::Reporting::Notification::Send(
            localPlayer,
            GameCore::Reporting::Notification::Type(0xab88859du),
            GameCore::Player::ComponentID(
                m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
            message, summary);

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x7ecbee7du),
            static_cast<int>(m_ePlayer));
        auto& playerConnected =
            GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected;
        playerConnected.Dispatch(m_ePlayer);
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
            {
                const Localization::String& localizedMessage =
                    Localization::Lookup("LOC_NOTIFICATION_PLAYER_KICKED");
                message = localizedMessage;
            }
            message << playerConfiguration.GetPlayerName();
            Localization::String summary;
            {
                const Localization::String& localizedSummary =
                    Localization::Lookup(
                        "LOC_NOTIFICATION_PLAYER_KICKED_TT");
                summary = localizedSummary;
            }
            summary << playerConfiguration.GetPlayerName();

            const GameCore::PlayerTypes localPlayer =
                GameCore::Context::Globals::GetLocalPlayer();
            GameCore::Reporting::Notification::Send(
                localPlayer,
                GameCore::Reporting::Notification::Type(0xabd3c7bau),
                GameCore::Player::ComponentID(
                    m_ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
                message, summary);
        } else {
            Localization::String message;
            {
                const Localization::String& localizedMessage =
                    Localization::Lookup(
                        "LOC_NOTIFICATION_PLAYER_DISCONNECT");
                message = localizedMessage;
            }
            message << playerConfiguration.GetPlayerName();
            Localization::String summary;
            {
                const Localization::String& localizedSummary =
                    Localization::Lookup(
                        "LOC_NOTIFICATION_PLAYER_DISCONNECT_TT");
                summary = localizedSummary;
            }
            summary << playerConfiguration.GetPlayerName();

            const GameCore::PlayerTypes localPlayer =
                GameCore::Context::Globals::GetLocalPlayer();
            GameCore::Reporting::Notification::Send(
                localPlayer,
                GameCore::Reporting::Notification::Type(0xe282348fu),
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
            GameCore::Reporting::Event::Type(0x77d72c0du),
            static_cast<int>(m_ePlayer));
        auto& playerDisconnected =
            GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected;
        playerDisconnected.Dispatch(m_ePlayer);
        TriggerAIUpdate();
    }
}

// Linux XP2 RVA 0x2d26ac0
void PlayerConnectionChange::TriggerAIUpdate() const {
    if (GameCore::Game::Processor::IsNewTurn()) {
        return;
    }
    GameCore::Game::GetInstance().Update();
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

// Linux XP2 RVA 0x2d26b90
const char * PlayerConnectionChange::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d26bc0
BaseMessage* PlayerConnectionChange::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h",
                33, 51, 0) PlayerConnectionChange();
}

} // namespace GameCore::Messages
