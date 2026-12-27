#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Action/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Action {

class SetDelegation : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
public:
    // XP2 declaration 0x290edf0
    virtual bool IsValid() const;
    // XP2 declaration 0x290eb90
    virtual void Process();
    // XP2 declaration 0x290eb20
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290eb50
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290eea0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290ef10
    static GameCore::Diplomacy::Action::SetDelegation * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState);
    static GameCore::Diplomacy::Action::SetDelegation * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x290efb0
    static void Register();
protected:
    // XP2 declaration 0x290eb00
    SetDelegation(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
