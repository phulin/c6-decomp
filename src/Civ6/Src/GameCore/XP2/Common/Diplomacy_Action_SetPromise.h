#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class SetPromise : public GameCore::Diplomacy::Action::Instance {
protected:
    GameCore::PromiseTypes m_ePromiseType;
    int m_iTurnPromiseMade;
    bool m_bPromiseTurnedDown;
public:
    // XP2 declaration 0x29103a0
    virtual bool IsValid() const;
    // XP2 declaration 0x2910260
    virtual void Process();
    // XP2 declaration 0x29103b0
    virtual bool TestProcess(::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2910180
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x29101e0
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x29103c0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x2910430
    static GameCore::Diplomacy::Action::SetPromise * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::PromiseTypes ePromiseType, int iTurnMade, bool bTurnedDown);
    static GameCore::Diplomacy::Action::SetPromise * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x29104f0
    static void Register();
protected:
    // XP2 declaration 0x2910150
    SetPromise(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
