#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "au/GameCore/Messages/DiplomacyDeal.cpp.h"

// Linux XP2 RVA 0x2d22840
bool GameCore::Messages::DiplomacyDeal::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22560
DiplomacyDeal::DiplomacyDeal()
    : BaseMessage(HashValue, GetInstanceName()) {}

const char* DiplomacyDeal::ms_szIntanceName = "DiplomacyDeal";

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

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22730
void DiplomacyDeal::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "eActionType=%i, eFromPlayer=%i, eToPlayer=%i", m_eActionType, m_eFromPlayer, m_eToPlayer);
}

} // namespace GameCore::Messages
