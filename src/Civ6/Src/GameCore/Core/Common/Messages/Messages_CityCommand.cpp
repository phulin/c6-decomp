#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "au/GameCore/Messages/CityCommand.cpp.h"

// Linux XP2 RVA 0x2d21440
bool GameCore::Messages::CityCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CityCommand::ms_szIntanceName = "CityCommand";

// Linux XP2 RVA 0x2d21010
CityCommand::CityCommand() : BaseMessage(HashValue, GetInstanceName()) {}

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
