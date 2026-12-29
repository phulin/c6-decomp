#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetPromise.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

namespace Data {
Serialization::OStream& operator<<(Serialization::OStream&,
                                  const TypedVariantVectorMap&);
Serialization::IStream& operator>>(Serialization::IStream&,
                                  TypedVariantVectorMap&);
}

namespace GameCore::Messages {

const char* DiplomacySession::ms_szIntanceName = "DiplomacySession";

// Linux XP2 RVA 0x2d22850
DiplomacySession::DiplomacySession()
    : BaseMessage(HashValue, GetInstanceName())
    , m_eCommand(GameCore::Diplomacy::Session::CommandTypes::Type::NO_COMMAND)
    , m_eFromPlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d228d0
DiplomacySession::DiplomacySession(GameCore::Diplomacy::SessionID id)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(id, GameCore::Diplomacy::Session::CommandTypes::Type::NO_COMMAND,
         GameCore::PlayerTypes::NO_PLAYER);
}

// Linux XP2 RVA 0x2d22960
DiplomacySession::DiplomacySession(
    GameCore::Diplomacy::SessionID id,
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    GameCore::PlayerTypes eFromPlayer)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(id, eCommand, eFromPlayer);
}

// Linux XP2 RVA 0x2d229f0
DiplomacySession::DiplomacySession(
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    const GameCore::Diplomacy::Statement::Instance* pkStatement)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eCommand, pkStatement);
}

// Linux XP2 RVA 0x2d22ac0
void DiplomacySession::Execute() const {
    const auto members = GameCore::Diplomacy::Manager::GetSessionMemberType(m_id);
    if (m_eCommand == GameCore::Diplomacy::Session::CommandTypes::Type::RESTORE) {
        const auto* value = m_kStatement.FindVariant(0xbaef29beu);
        if (!value) return;

        const auto type = GameCore::Diplomacy::Statement::Types::Type(
            static_cast<uint>(*value));
        auto* statement = GameCore::Diplomacy::Manager::Create(type);
        if (!statement) return;

        statement->FromVariants(m_kStatement);
        GameCore::Reporting::Notification::DiplomacySession::DismissMatching(
            statement);
        if (statement->GetToPlayer() == GameCore::Context::Globals::GetLocalPlayer()) {
            GameCore::Diplomacy::Manager::RestoreSession(statement);
            GameCore::Diplomacy::Manager::Process();
        } else {
            delete statement;
        }
        return;
    }

    GameCore::Diplomacy::Manager::ProcessSession(
        m_id, m_eCommand, m_eFromPlayer, m_kValues);
    if (members != GameCore::Diplomacy::Session::MemberTypes::Type::HUMAN_VS_HUMAN &&
        m_eCommand == GameCore::Diplomacy::Session::CommandTypes::Type::CLOSE &&
        GameCore::Player::Processor::GetActiveHumanPlayerCount() == 0) {
        GameCore::Game::GetInstance().Update();
    }
}

// Linux XP2 RVA 0x2d22b90
void DiplomacySession::PutInBufferBody(Serialization::OStream& kStream) const {
    kStream << m_id;
    Serialization::EnumToStream(kStream, m_eCommand);
    Serialization::EnumToStream(kStream, m_eFromPlayer);
    Data::operator<<(kStream, m_kValues);
    Data::operator<<(kStream, m_kStatement);
}

// Linux XP2 RVA 0x2d22be0
void DiplomacySession::SetFromBufferBody(Serialization::IStream& kStream) {
    kStream >> m_id;
    Serialization::EnumFromStream(kStream, m_eCommand);
    Serialization::EnumFromStream(kStream, m_eFromPlayer);
    Data::operator>>(kStream, m_kValues);
    Data::operator>>(kStream, m_kStatement);
}

// Linux XP2 RVA 0x2d22c30
void DiplomacySession::DebugPrintBody(char* buffer, size_t size) const {
    const char* name = Diplomacy::Manager::GetKeyName(uint(m_eCommand));
    Platform::snprintf(buffer, size, "Type=%s (%d), FromPlayer=%d", name ? name : "Unknown", m_eCommand, m_eFromPlayer);
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

void DiplomacySession::Init(
    GameCore::Diplomacy::SessionID id,
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    GameCore::PlayerTypes eFromPlayer) {
    m_id = id;
    m_eCommand = eCommand;
    m_eFromPlayer = eFromPlayer;
}

void DiplomacySession::Init(
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    const GameCore::Diplomacy::Statement::Instance* pkStatement) {
    m_id = pkStatement->GetSessionID();
    m_eCommand = eCommand;
    m_eFromPlayer = pkStatement->GetFromPlayer();
    pkStatement->ToVariants(m_kStatement, nullptr);
}

} // namespace GameCore::Messages
