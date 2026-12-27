#include "Platform/String.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/MemoryOStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
#include "au/GameCore/Messages/DiplomacyDeal.cpp.h"

// Linux XP2 RVA 0x2d22840
bool GameCore::Messages::DiplomacyDeal::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d225b0
DiplomacyDeal::DiplomacyDeal(
    GameCore::Diplomacy::Deal::ProposalAction eActionType,
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const GameCore::Diplomacy::Deal::Instance& kDeal)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eActionType, eFromPlayer, eToPlayer, kDeal);
}

// Linux XP2 RVA 0x2d22560
DiplomacyDeal::DiplomacyDeal()
    : BaseMessage(HashValue, GetInstanceName()) {}

const char* DiplomacyDeal::ms_szIntanceName = "DiplomacyDeal";

// Linux XP2 RVA 0x2d22760
const char * DiplomacyDeal::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d22640
void DiplomacyDeal::Init(
    GameCore::Diplomacy::Deal::ProposalAction eActionType,
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const GameCore::Diplomacy::Deal::Instance& kDeal) {
    m_eActionType = eActionType;
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
    m_kDeal = kDeal;
}

// Linux XP2 RVA 0x2d22660
void DiplomacyDeal::Execute() const {
    GameCore::Diplomacy::Deal::Manager::ProcessDeal(
        m_eActionType, m_eFromPlayer, m_eToPlayer, m_kDeal, false);
    GameCore::Game::GetInstance().Update();
}

// Linux XP2 RVA 0x2d22690
void DiplomacyDeal::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_eActionType);
    Serialization::EnumToStream(kStream, m_eFromPlayer);
    Serialization::EnumToStream(kStream, m_eToPlayer);
    Serialization::operator<<(kStream, m_kDeal);
}

// Linux XP2 RVA 0x2d226e0
void DiplomacyDeal::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_eActionType);
    Serialization::EnumFromStream(kStream, m_eFromPlayer);
    Serialization::EnumFromStream(kStream, m_eToPlayer);
    Serialization::operator>>(kStream, m_kDeal);
}

// Linux XP2 RVA 0x2d227d0
BaseMessage* DiplomacyDeal::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h",
                31, 51, 0) DiplomacyDeal;
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22730
void DiplomacyDeal::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "eActionType=%i, eFromPlayer=%i, eToPlayer=%i", m_eActionType, m_eFromPlayer, m_eToPlayer);
}

} // namespace GameCore::Messages
