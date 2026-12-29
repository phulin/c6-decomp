#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSwap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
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

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d279e0
void PlayerSwap::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "m_firstPlayer=%i, m_secondPlayer=%i", m_firstPlayer, m_secondPlayer);
}

} // namespace GameCore::Messages
