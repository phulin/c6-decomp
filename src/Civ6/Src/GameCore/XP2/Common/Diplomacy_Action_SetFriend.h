#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class SetFriend : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
    bool m_bStopAsking;
public:
    // XP2 declaration 0x290fa70
    virtual bool IsValid() const;
    // XP2 declaration 0x290f8d0
    virtual void Process();
    // XP2 declaration 0x290f820
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290f870
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290fb30
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290fba0
    static GameCore::Diplomacy::Action::SetFriend * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState, bool bStopAsking);
    static GameCore::Diplomacy::Action::SetFriend * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x290fc50
    static void Register();
protected:
    // XP2 declaration 0x290f800
    SetFriend(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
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
