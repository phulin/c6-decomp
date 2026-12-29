#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class RenewAlliance : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
public:
    // XP2 declaration 0x290e610
    virtual bool IsValid() const;
    // XP2 declaration 0x290e4e0
    virtual void Process();
    // XP2 declaration 0x290e470
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290e4a0
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290e770
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290e7e0
    static GameCore::Diplomacy::Action::RenewAlliance * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState);
    static GameCore::Diplomacy::Action::RenewAlliance * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x290e880
    static void Register();
protected:
    // XP2 declaration 0x290e450
    RenewAlliance(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
