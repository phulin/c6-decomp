#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
namespace GameCore::Diplomacy::Statement {
inline void Response::Process(Session::Instance* pkSession) {}
}
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type Response::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline Response::Response(Types::Type eType)
    : Instance(eType) {}
}
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Diplomacy::Statement {
inline Response* Response::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    Response* pResponse = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_Response.cpp"),
        66, 51, 0) Response(Types::Type::RESPONSE);
    pResponse->SetFromPlayer(eFromPlayer);
    pResponse->SetToPlayer(eToPlayer);
    return pResponse;
}
}
