#pragma once
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "String/Buffer.inl"
#include "GameCore/Diplomacy/Action/Instance.inl"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Session/Functions.hpp"
#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "Platform/String.hpp"
#include "GameCore/Diplomacy/HashToStringMap.hpp"
#include "GameCore/Diplomacy/SessionPtr.hpp"
#include "GameCore/Diplomacy/SessionIDList.hpp"
#include "GameCore/Diplomacy/PendingAction.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Diplomacy/SessionList.hpp"
#include "GameCore/Diplomacy/PendingActionList.hpp"
#include "GameCore/Diplomacy/StatementCreatorMap.hpp"
#include "GameCore/Diplomacy/ActionCreatorMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Message/Signal.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/AI/AiStateInformation.hpp"
#include "GameCore/Diplomacy/Session/MemberTypes/Type.hpp"
#include "GameCore/Diplomacy/Statement/Groups/Group.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Message/Handle.hpp"
#include "Platform/Functions.hpp"
#include "String/Functions.hpp"
#include "String/BasicT.inl"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakeDeal.hpp"
#include "GameCore/Diplomacy/Statement/MakeDemand.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
namespace GameCore::Diplomacy {
inline const char* Manager::GetSafeKeyName(uint uiKey) {
    const auto* name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}
}
namespace GameCore::Diplomacy {
inline bool Manager::IsDiplomacyAllowed(DiplomacyAllowedTypes eType) {
    auto * context = Context::Globals::GetContext();
    const bool enabled = context->GetCapabilities()->HasCapability(0x6b488f66);
    if (!enabled) return false;
    auto * config = Context::Globals::GetConfiguration();
    if (eType == CURRENT_GAME) {
        if (config->IsHotseat()) eType = HOTSEAT;
        else if (config->IsNetworkMultiplayer()) eType = ASYNC_MP;
    }
    return (eType & SYNC_MP) == 0;
}
}
