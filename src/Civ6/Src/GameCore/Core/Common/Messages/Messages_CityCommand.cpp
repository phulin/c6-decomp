#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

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

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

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
