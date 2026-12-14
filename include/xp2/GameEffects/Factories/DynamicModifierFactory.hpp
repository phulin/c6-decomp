#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierFactory.hpp"

namespace xp2::GameEffects::Factories {

class DynamicModifierFactory : public GameEffects::IModifierFactory {
public:
    // XP2 declaration 0x23280c0
    virtual bool ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const;
    // XP2 declaration 0x2430a70
    virtual ~DynamicModifierFactory();
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x8
    GameEffects::IModifierCollectionFactory * m_CollectionFactory;  // 0x10
    GameEffects::IModifierEffectFactory * m_EffectFactory;  // 0x18
};

} // namespace xp2::GameEffects::Factories
