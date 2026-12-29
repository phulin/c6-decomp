#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class SetOpenBorders : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
public:
    // XP2 declaration 0x290ff50
    virtual bool IsValid() const;
    // XP2 declaration 0x290fd40
    virtual void Process();
    // XP2 declaration 0x290fcd0
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290fd00
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x2910000
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x2910070
    static GameCore::Diplomacy::Action::SetOpenBorders * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState);
    static GameCore::Diplomacy::Action::SetOpenBorders * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x2910110
    static void Register();
protected:
    // XP2 declaration 0x290fcb0
    SetOpenBorders(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
