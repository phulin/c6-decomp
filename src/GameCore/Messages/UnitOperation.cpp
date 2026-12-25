#include "AutoVariableString.hpp"
#include "Platform/String.hpp"
#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"

// Linux XP2 RVA 0x2d28e00
bool GameCore::Messages::UnitOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d28d10
inline AutoVariableString Request::toString() const {
    AutoVariableString result = Operation::toString();
    result.reserve(result.size() + 64);
    result.append_sprintf(", bAppend: %i, bFromUser: %i", bAppend, bFromUser);
    return result;
}

} // namespace GameCore::Unit::Operations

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

// Linux XP2 RVA 0x2d28cc0
const char * UnitOperation::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d28d90
BaseMessage* UnitOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h",
                29, 51, 0) UnitOperation();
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
