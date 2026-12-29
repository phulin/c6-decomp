#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class SetWarState : public GameCore::Diplomacy::Action::Instance {
protected:
    GameCore::WarTypes m_eWarType;
    bool m_bIsJointWar;
public:
    // XP2 declaration 0x29109f0
    virtual bool IsValid() const;
    // XP2 declaration 0x2910680
    virtual void Process();
    // XP2 declaration 0x2910a00
    virtual bool TestProcess(::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x29105d0
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x2910620
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x2910aa0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x2910b10
    static GameCore::Diplomacy::Action::SetWarState * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::WarTypes eType, bool bJointWar);
    static GameCore::Diplomacy::Action::SetWarState * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x2910bc0
    static void Register();
protected:
    // XP2 declaration 0x29105a0
    SetWarState(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
