#include "Platform/String.hpp"
#include "GameCore/Messages/PlayerSwap.hpp"
#include "Data/VariantKey.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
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
#include "GameCore/Messages/BaseMessage.inl"
#include "au/GameCore/Messages/PlayerSwap.cpp.h"

// Linux XP2 RVA 0x2d27a70
bool GameCore::Messages::PlayerSwap::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Configuration::Player {
extern Data::VariantKey Key_SlotStatus;
}

namespace GameCore::Messages {

const char* PlayerSwap::ms_szIntanceName = "PlayerSwap";

// Linux XP2 RVA 0x2d277b0
PlayerSwap::PlayerSwap(GameCore::PlayerTypes eFirstPlayer,
                       GameCore::PlayerTypes eSecondPlayer)
    : BaseMessage(HashValue, GetInstanceName()),
      m_firstPlayer(eFirstPlayer),
      m_secondPlayer(eSecondPlayer) {}

// Linux XP2 RVA 0x2d27770
PlayerSwap::PlayerSwap()
    : BaseMessage(HashValue, GetInstanceName()),
      m_firstPlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_secondPlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d277f0
void PlayerSwap::Execute() const {
    if (static_cast<unsigned int>(m_firstPlayer) > 63u ||
        static_cast<unsigned int>(m_secondPlayer) > 63u) {
        return;
    }

    GameCore::Context::Instance* context =
        GameCore::Context::Globals::GetContext();
    GameCore::Configuration::Game::Instance& configuration =
        context->EditConfiguration();
    GameCore::Configuration::Player::Instance& firstPlayer =
        configuration.EditPlayerConfiguration(
            static_cast<unsigned int>(m_firstPlayer));
    context = GameCore::Context::Globals::GetContext();
    GameCore::Configuration::Player::Instance& secondPlayer =
        context->EditConfiguration().EditPlayerConfiguration(
            static_cast<unsigned int>(m_secondPlayer));

    GameCore::SlotStatus firstStatus = firstPlayer.GetSlotStatus();
    GameCore::SlotStatus secondStatus = secondPlayer.GetSlotStatus();
    if (firstStatus == GameCore::SlotStatus::SS_OBSERVER &&
        firstStatus != secondStatus &&
        secondStatus != GameCore::SlotStatus::SS_TAKEN) {
        secondPlayer.SetSlotStatus(GameCore::SlotStatus::SS_TAKEN);
    } else if (secondStatus == GameCore::SlotStatus::SS_OBSERVER) {
        if (firstStatus != GameCore::SlotStatus::SS_TAKEN &&
            firstStatus != secondStatus) {
            firstPlayer.SetSlotStatus(GameCore::SlotStatus::SS_TAKEN);
        } else {
            secondPlayer.SetSlotStatus(firstStatus);
            firstPlayer.SetSlotStatus(secondStatus);
        }
    } else {
        secondPlayer.SetSlotStatus(firstStatus);
        firstPlayer.SetSlotStatus(secondStatus);
    }

    const uint slotStatusKey = GameCore::Configuration::Player::Key_SlotStatus;
    GameCore::Reporting::ConfigurationEvent::Send(
        GameCore::Reporting::ConfigurationEvent::Type(0x6d134254u,
                                                      slotStatusKey),
        m_firstPlayer,
        GameCore::Context::Globals::EditContext()
            ->EditConfiguration().EditRootValues());
    GameCore::Reporting::ConfigurationEvent::Send(
        GameCore::Reporting::ConfigurationEvent::Type(0x6d134254u,
                                                      slotStatusKey),
        m_secondPlayer,
        GameCore::Context::Globals::EditContext()
            ->EditConfiguration().EditRootValues());

    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected
        .Dispatch(m_firstPlayer);
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected
        .Dispatch(m_secondPlayer);
    GameCore::Game::GetInstance().Update();
}

// Linux XP2 RVA 0x2d27980
void PlayerSwap::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_firstPlayer);
    Serialization::EnumToStream(kStream, m_secondPlayer);
}

// Linux XP2 RVA 0x2d279b0
void PlayerSwap::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_firstPlayer);
    Serialization::EnumFromStream(kStream, m_secondPlayer);
}

// Linux XP2 RVA 0x2d27a00
const char * PlayerSwap::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d27a30
BaseMessage* PlayerSwap::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSwap.h",
                29, 51, 0) PlayerSwap();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d279e0
void PlayerSwap::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "m_firstPlayer=%i, m_secondPlayer=%i", m_firstPlayer, m_secondPlayer);
}

} // namespace GameCore::Messages
