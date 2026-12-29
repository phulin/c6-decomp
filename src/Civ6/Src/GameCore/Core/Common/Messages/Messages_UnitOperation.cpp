#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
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
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "au/GameCore/Messages/UnitOperation.cpp.h"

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

} // namespace GameCore::Messages

namespace GameCore::Messages {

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
