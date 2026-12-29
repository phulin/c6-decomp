#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/InstanceValues.hpp"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Messages/CityOperation.cpp.h"

// Linux XP2 RVA 0x2d21910
bool GameCore::Messages::CityOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CityOperation::ms_szIntanceName = "CityOperation";

// Linux XP2 RVA 0x2d215b0
CityOperation::CityOperation() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21680
void CityOperation::Init(
    const GameCore::Player::ComponentID& kCity,
    const GameCore::City::Operations::Request& kRequest) {
    m_kCity = kCity;
    m_kRequest = kRequest;
}

// Linux XP2 RVA 0x2d216b0
void CityOperation::Execute() const {
    if (static_cast<unsigned int>(m_kCity.GetOwner()) >= 64u) return;

    auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(
        m_kCity.GetOwner());
    auto* city = player.GetCities().Find(m_kCity.GetID());
    if (!city) return;

    GameCore::City::Operations::Manager::Edit().Add(
        city, m_kRequest,
        GameCore::City::Operations::Request::USE_REQUEST);
    GameCore::Player::Processor::UpdateEndTurnBlockingState(player);
}

// Linux XP2 RVA 0x2d21750
void CityOperation::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::operator<<(kStream, m_kCity);
    ::operator<<(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d21780
void CityOperation::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::operator>>(kStream, m_kCity);
    ::operator>>(kStream, m_kRequest);
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d217b0
void CityOperation::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, eCity=%i, eOperation=0x%X", m_kCity.GetOwner(), m_kCity.GetID(), m_kRequest.eOperation);
}

} // namespace GameCore::Messages
