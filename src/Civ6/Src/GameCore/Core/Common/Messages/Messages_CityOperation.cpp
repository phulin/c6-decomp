#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/RequestStreams.cpp.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/InstanceValues.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/Functions.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "au/GameCore/Messages/CityOperation.cpp.h"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::CityOperationTypes&);
IStream& operator>>(IStream&, GameCore::CityOperationTypes&);
}

// Linux XP2 RVA 0x2d20f80
Serialization::OStream& operator<<(
    Serialization::OStream& saveTo,
    const GameCore::City::Commands::Request& readFrom) {
    Serialization::EnumToStream(saveTo, readFrom.eCommand);
    saveTo << readFrom.iFlags;
    if (readFrom.pkParameters) readFrom.pkParameters->Write(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d20fc0
Serialization::IStream& operator>>(
    Serialization::IStream& loadFrom,
    GameCore::City::Commands::Request& writeTo) {
    Serialization::EnumFromStream(loadFrom, writeTo.eCommand);
    loadFrom >> writeTo.iFlags;
    GameCore::City::Commands::Manager::Get().MakeParameters(writeTo.eCommand, &writeTo);
    if (writeTo.pkParameters) writeTo.pkParameters->Read(loadFrom);
    return loadFrom;
}

// Linux XP2 RVA 0x2d214d0
Serialization::OStream& operator<<(
    Serialization::OStream& saveTo,
    const GameCore::City::Operations::Request& readFrom) {
    Serialization::operator<<(saveTo, readFrom.eOperation);
    saveTo << readFrom.eDirective;
    if (readFrom.pkParameters) readFrom.pkParameters->Write(saveTo);
    Serialization::EnumToStream(saveTo, readFrom.eInsertMode);
    saveTo << readFrom.iQueueDestinationLocation;
    saveTo << readFrom.iQueueSourceLocation;
    return saveTo;
}

// Linux XP2 RVA 0x2d21530
Serialization::IStream& operator>>(
    Serialization::IStream& loadFrom,
    GameCore::City::Operations::Request& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.eOperation);
    loadFrom >> writeTo.eDirective;
    GameCore::City::Operations::Manager::Get().MakeParameters(&writeTo);
    if (writeTo.pkParameters) writeTo.pkParameters->Read(loadFrom);
    Serialization::EnumFromStream(loadFrom, writeTo.eInsertMode);
    loadFrom >> writeTo.iQueueDestinationLocation;
    loadFrom >> writeTo.iQueueSourceLocation;
    return loadFrom;
}

// Linux XP2 RVA 0x2d26c10
Serialization::OStream& operator<<(
    Serialization::OStream& saveTo,
    const GameCore::Player::Operations::Request& readFrom) {
    Serialization::EnumToStream(saveTo, readFrom.m_eType);
    Serialization::EnumToStream(saveTo, readFrom.m_eInsertMode);
    readFrom.m_kParameters.Serialize(
        saveTo, Data::VariantSerializationOptions::SaveKeyNamesIndividually);
    return saveTo;
}

// Linux XP2 RVA 0x2d26c50
Serialization::IStream& operator>>(
    Serialization::IStream& loadFrom,
    GameCore::Player::Operations::Request& writeTo) {
    Serialization::EnumFromStream(loadFrom, writeTo.m_eType);
    Serialization::EnumFromStream(loadFrom, writeTo.m_eInsertMode);
    writeTo.m_kParameters.Unserialize(loadFrom, nullptr);
    return loadFrom;
}

// Linux XP2 RVA 0x2d28530
Serialization::OStream& operator<<(
    Serialization::OStream& saveTo,
    const GameCore::Unit::Commands::Request& readFrom) {
    Serialization::EnumToStream(saveTo, readFrom.eCommand);
    saveTo << readFrom.iFlags;
    if (readFrom.pkParameters) readFrom.pkParameters->Write(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d28570
Serialization::IStream& operator>>(
    Serialization::IStream& loadFrom,
    GameCore::Unit::Commands::Request& writeTo) {
    Serialization::EnumFromStream(loadFrom, writeTo.eCommand);
    loadFrom >> writeTo.iFlags;
    GameCore::Unit::Commands::Manager::Get().MakeParameters(&writeTo);
    if (writeTo.pkParameters) writeTo.pkParameters->Read(loadFrom);
    return loadFrom;
}

// Linux XP2 RVA 0x2d28880
Serialization::OStream& operator<<(
    Serialization::OStream& saveTo,
    const GameCore::Unit::Operations::Request& readFrom) {
    Serialization::EnumToStream(saveTo, readFrom.eOperation);
    Serialization::EnumToStream(saveTo, readFrom.eDirective);
    saveTo << readFrom.iFlags;
    if (readFrom.pkParameters) readFrom.pkParameters->Write(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d288d0
Serialization::IStream& operator>>(
    Serialization::IStream& loadFrom,
    GameCore::Unit::Operations::Request& writeTo) {
    Serialization::EnumFromStream(loadFrom, writeTo.eOperation);
    Serialization::EnumFromStream(loadFrom, writeTo.eDirective);
    loadFrom >> writeTo.iFlags;
    writeTo.pkParameters = GameCore::Unit::Operations::Manager::Get().MakeParameters(
        writeTo.eOperation);
    if (writeTo.pkParameters) writeTo.pkParameters->Read(loadFrom);
    return loadFrom;
}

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

// Linux XP2 RVA 0x2d217b0
void CityOperation::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, eCity=%i, eOperation=0x%X", m_kCity.GetOwner(), m_kCity.GetID(), m_kRequest.eOperation);
}

} // namespace GameCore::Messages
