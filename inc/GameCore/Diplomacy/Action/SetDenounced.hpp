#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::AI { struct AiStateInformation; }

#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Action/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Action {

class SetDenounced : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
public:
    // XP2 declaration 0x290f160
    virtual bool IsValid() const;
    // XP2 declaration 0x290f080
    virtual void Process();
    // XP2 declaration 0x290f010
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290f040
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290f220
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290f290
    static GameCore::Diplomacy::Action::SetDenounced * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState, const GameCore::Diplomacy::AI::AiStateInformation * info);
    static GameCore::Diplomacy::Action::SetDenounced * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x290f350
    static void Register();
protected:
    // XP2 declaration 0x290eff0
    SetDenounced(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
