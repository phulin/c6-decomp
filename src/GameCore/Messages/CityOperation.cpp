#include "Platform/String.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Messages/CityOperation.cpp.h"

// Linux XP2 RVA 0x2d21910
bool GameCore::Messages::CityOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CityOperation::ms_szIntanceName = "CityOperation";

// Linux XP2 RVA 0x2d215b0
CityOperation::CityOperation() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21610
CityOperation::CityOperation(
    const GameCore::Player::ComponentID& kCity,
    const GameCore::City::Operations::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kCity, kRequest);
}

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

// Linux XP2 RVA 0x2d21840
const char * CityOperation::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d218a0
BaseMessage* CityOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h",
                28, 51, 0) CityOperation();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d217b0
void CityOperation::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, eCity=%i, eOperation=0x%X", m_kCity.GetOwner(), m_kCity.GetID(), m_kRequest.eOperation);
}

} // namespace GameCore::Messages
