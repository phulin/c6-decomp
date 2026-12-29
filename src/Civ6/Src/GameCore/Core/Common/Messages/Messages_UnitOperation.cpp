#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/inc/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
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
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

// Linux XP2 RVA 0x2d28e00
bool GameCore::Messages::UnitOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* UnitOperation::ms_szIntanceName = "UnitOperation";

// Linux XP2 RVA 0x2d28970
UnitOperation::UnitOperation() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d289d0
void UnitOperation::Init(
    const GameCore::Player::ComponentID& kUnit,
    const GameCore::Unit::Operations::Request& kOperationRequest,
    GameCore::Unit::Operations::InsertMode eMode) {
    m_kUnit = kUnit;
    m_kRequest = kOperationRequest;
    m_eInsertMode = eMode;
}

// Linux XP2 RVA 0x2d28a00
void UnitOperation::Execute() const {
    if (!GameCore::Player::Manager::GetInstance().IsValid(m_kUnit.GetOwner())) return;

    auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(m_kUnit.GetOwner());
    auto* unit = player.GetUnits().Find(m_kUnit.GetID());
    if (!unit) return;

    GameCore::Unit::Operations::Manager::Edit().Add(unit, m_kRequest, m_eInsertMode);
    GameCore::Diplomacy::Manager::ProcessPending();
    GameCore::Player::Processor::UpdateEndTurnBlockingState(player);
}

// Linux XP2 RVA 0x2d28ab0
void UnitOperation::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::operator<<(kStream, m_kUnit);
    ::operator<<(kStream, m_kRequest);
    Serialization::EnumToStream(kStream, m_eInsertMode);
}

// Linux XP2 RVA 0x2d28af0
void UnitOperation::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::operator>>(kStream, m_kUnit);
    ::operator>>(kStream, m_kRequest);
    Serialization::EnumFromStream(kStream, m_eInsertMode);
}

// Linux XP2 RVA 0x2d28b30
void UnitOperation::DebugPrintBody(char* buffer, size_t size) const {
    eastl::basic_string<char, eastl::allocator> text;
    text.reserve(128);
    text.sprintf("Unit=%u, Owner=%i, InsertMode=%i, Request={", m_kUnit.GetID(), m_kUnit.GetOwner(), m_eInsertMode);
    text.append(m_kRequest.toString().c_str());
    text.append("}");
    Platform::snprintf(buffer, size, "%s", text.c_str());
}

} // namespace GameCore::Messages

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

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
