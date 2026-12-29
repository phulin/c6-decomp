#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Reconstruction/inc/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

// Linux XP2 RVA 0x2d26fa0
bool GameCore::Messages::PlayerOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* PlayerOperation::ms_szIntanceName = "PlayerOperation";

// Linux XP2 RVA 0x2d26c90
PlayerOperation::PlayerOperation()
    : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d26ce0
PlayerOperation::PlayerOperation(
    GameCore::PlayerTypes ePlayer,
    const GameCore::Player::Operations::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(ePlayer, kRequest);
}

// Linux XP2 RVA 0x2d26d70
void PlayerOperation::Execute() const {
    GameCore::Player::Operations::Manager::Process(m_ePlayer, m_kRequest);
}

// Linux XP2 RVA 0x2d26d80
void PlayerOperation::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
    ::operator<<(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d26db0
void PlayerOperation::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
    ::operator>>(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d26de0
void PlayerOperation::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, %s", m_ePlayer,
                       Player::Operations::Manager::toString(m_kRequest).c_str());
}

} // namespace GameCore::Messages

#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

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

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d26d60
void PlayerOperation::Init(
    GameCore::PlayerTypes ePlayer,
    const GameCore::Player::Operations::Request& kRequest) {
    m_ePlayer = ePlayer;
    m_kRequest = kRequest;
}

} // namespace GameCore::Messages
