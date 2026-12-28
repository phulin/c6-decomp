#include "Platform/String.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Messages/CityCommand.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "au/GameCore/Messages/CityCommand.cpp.h"

// Linux XP2 RVA 0x2d21440
bool GameCore::Messages::CityCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CityCommand::ms_szIntanceName = "CityCommand";

// Linux XP2 RVA 0x2d21010
CityCommand::CityCommand() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21070
CityCommand::CityCommand(
    const GameCore::Player::ComponentID& kCityOrDistrict,
    const GameCore::City::Commands::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kCityOrDistrict, kRequest);
}

// Linux XP2 RVA 0x2d210e0
void CityCommand::Init(
    const GameCore::Player::ComponentID& kCityOrDistrict,
    const GameCore::City::Commands::Request& kRequest) {
    m_kCityOrDistrict = kCityOrDistrict;
    m_kRequest = kRequest;
}

// Linux XP2 RVA 0x2d21110
void CityCommand::Execute() const {
    if (static_cast<unsigned int>(m_kCityOrDistrict.GetOwner()) >= 64u) return;

    auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(
        m_kCityOrDistrict.GetOwner());
    GameCore::District::Instance* district = nullptr;
    GameCore::City::Instance* city;
    if (m_kCityOrDistrict.GetType() ==
        GameCore::Player::ComponentID::DISTRICT) {
        district = player.GetDistricts().Find(m_kCityOrDistrict.GetID());
        if (!district) return;
        city = player.GetCities().Find(district->GetCityID());
    } else {
        city = player.GetCities().Find(m_kCityOrDistrict.GetID());
    }
    if (!city) return;

    auto& commands = GameCore::City::Commands::Manager::Edit();
    if (!commands.CanStart(city, district, m_kRequest, false, nullptr)) return;

    GameCore::City::Commands::Manager::Edit().Start(city, district, m_kRequest);
    GameCore::Player::Processor::UpdateEndTurnBlockingState(player);
}

// Linux XP2 RVA 0x2d21230
void CityCommand::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::operator<<(kStream, m_kCityOrDistrict);
    ::operator<<(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d21260
void CityCommand::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::operator>>(kStream, m_kCityOrDistrict);
    ::operator>>(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d21350
const char * CityCommand::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d213d0
BaseMessage* CityCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h",
                28, 51, 0) CityCommand();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21290
void CityCommand::DebugPrintBody(char* buffer, size_t size) const {
    if (m_kCityOrDistrict.GetType() == Player::ComponentID::DISTRICT)
        Platform::snprintf(buffer, size, "ePlayer=%i, eDistrict=%i, eCommand=%i", m_kCityOrDistrict.GetOwner(),
                           m_kCityOrDistrict.GetID(), m_kRequest.eCommand);
    else
        Platform::snprintf(buffer, size, "ePlayer=%i, eCity=%i, eCommand=%i", m_kCityOrDistrict.GetOwner(),
                           m_kCityOrDistrict.GetID(), m_kRequest.eCommand);
}

} // namespace GameCore::Messages
