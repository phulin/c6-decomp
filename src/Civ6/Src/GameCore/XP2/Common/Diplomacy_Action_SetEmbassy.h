#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Action {

class SetEmbassy : public GameCore::Diplomacy::Action::Instance {
protected:
    bool m_bState;
public:
    // XP2 declaration 0x290f6a0
    virtual bool IsValid() const;
    // XP2 declaration 0x290f440
    virtual void Process();
    // XP2 declaration 0x290f3d0
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290f400
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290f6b0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290f720
    static GameCore::Diplomacy::Action::SetEmbassy * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, bool bState);
    static GameCore::Diplomacy::Action::SetEmbassy * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x290f7c0
    static void Register();
protected:
    // XP2 declaration 0x290f3b0
    SetEmbassy(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
