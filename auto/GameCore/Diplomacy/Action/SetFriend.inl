#pragma once
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetFriend::SetFriend(Types::Type eType)
    : Instance(eType), m_bState(false), m_bStopAsking(false) {}
}
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Diplomacy::Action {
inline SetFriend* SetFriend::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                             bool bState, bool bStopAsking) {
    SetFriend* action = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.cpp",
        126, 51, 0) SetFriend(Types::Type::DECLARE_FRIEND);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    action->m_bStopAsking = bStopAsking;
    return action;
}
}
