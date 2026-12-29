#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class SetAllied : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
public:
    // XP2 declaration 0x290e9a0
    virtual bool IsValid() const;
    // XP2 declaration 0x290e990
    virtual void Process();
    // XP2 declaration 0x290e920
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290e950
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290e9b0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290ea20
    static GameCore::Diplomacy::Action::SetAllied * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState);
    static GameCore::Diplomacy::Action::SetAllied * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x290eac0
    static void Register();
protected:
    // XP2 declaration 0x290e900
    SetAllied(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
