#include "Platform/String.hpp"
#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Functions.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Messages/UnitCommand.cpp.h"

// Linux XP2 RVA 0x2d28870
bool GameCore::Messages::UnitCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* UnitCommand::ms_szIntanceName = "UnitCommand";

// Linux XP2 RVA 0x2d28620
void UnitCommand::Init(
    const GameCore::Player::ComponentID& kUnit,
    const GameCore::Unit::Commands::Request& kCommandRequest) {
    m_kUnit = kUnit;
    m_kRequest = kCommandRequest;
}

// Linux XP2 RVA 0x2d28650
void UnitCommand::Execute() const {
    if (static_cast<unsigned int>(m_kUnit.GetOwner()) >= 64u) return;

    auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(m_kUnit.GetOwner());
    auto* unit = player.GetUnits().Find(m_kUnit.GetID());
    if (!unit) return;

    auto& commands = GameCore::Unit::Commands::Manager::Edit();
    if (!commands.CanStart(unit, m_kRequest, false, nullptr)) return;

    GameCore::Unit::Commands::Manager::Edit().Start(unit, m_kRequest);
    GameCore::Player::Processor::UpdateEndTurnBlockingState(player);
}

// Linux XP2 RVA 0x2d28710
void UnitCommand::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::operator<<(kStream, m_kUnit);
    ::operator<<(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d28740
void UnitCommand::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::operator>>(kStream, m_kUnit);
    ::operator>>(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d285c0
UnitCommand::UnitCommand() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d287d0
const char * UnitCommand::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d28800
BaseMessage* UnitCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitCommand.h",
                29, 51, 0) UnitCommand();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28770
void UnitCommand::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "eCommand=%i", m_kRequest.eCommand);
}

} // namespace GameCore::Messages
