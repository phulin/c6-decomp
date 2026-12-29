#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Action {
inline SetFriend::SetFriend(Types::Type eType)
    : Instance(eType), m_bState(false), m_bStopAsking(false) {}
}
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Diplomacy::Action {
inline SetFriend* SetFriend::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                             bool bState, bool bStopAsking) {
    SetFriend* action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetFriend.cpp"),
        126, 51, 0) SetFriend(Types::Type::DECLARE_FRIEND);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    action->m_bStopAsking = bStopAsking;
    return action;
}
}
