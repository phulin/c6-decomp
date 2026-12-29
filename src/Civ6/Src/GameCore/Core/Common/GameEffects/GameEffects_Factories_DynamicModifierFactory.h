#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class IModifierCollectionFactory; }
namespace GameEffects { class IModifierEffectFactory; }
namespace GameEffects { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

namespace GameEffects::Factories {

class DynamicModifierFactory final : public GameEffects::IModifierFactory {
    GameEffects::Instance & m_GameEffects;
    GameEffects::IModifierCollectionFactory * m_CollectionFactory;
    GameEffects::IModifierEffectFactory * m_EffectFactory;
public:
    // XP2 declaration 0x2327dc0
    DynamicModifierFactory(GameEffects::Instance & gameEffects, GameEffects::IModifierCollectionFactory * collectionFactory, GameEffects::IModifierEffectFactory * effectFactory);
    DynamicModifierFactory(const GameEffects::Factories::DynamicModifierFactory &);
    DynamicModifierFactory(GameEffects::Factories::DynamicModifierFactory &&);
    GameEffects::Factories::DynamicModifierFactory & operator=(const GameEffects::Factories::DynamicModifierFactory &);
    GameEffects::Factories::DynamicModifierFactory & operator=(GameEffects::Factories::DynamicModifierFactory &&);
    // XP2 declaration 0x2430a70
    virtual ~DynamicModifierFactory() = default;
    // XP2 declaration 0x2327e00
    virtual GameEffects::ModifierReference Create(const GameEffects::ModifierObjectReference & owner, const GameEffects::ModifierDefinitionReference & definition);
    // XP2 declaration 0x23280c0
    virtual bool ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const;
    // XP2 declaration 0x2328270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) const;
    // XP2 declaration 0x2328290
    virtual GameEffects::CollectionTypeId GetCollectionTypeId() const;
    // XP2 declaration 0x23282b0
    virtual GameEffects::EffectTypeId GetEffectTypeId() const;
};

} // namespace GameEffects::Factories

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
namespace GameEffects::Factories {
inline DynamicModifierFactory::DynamicModifierFactory(GameEffects::Instance& gameEffects,
        GameEffects::IModifierCollectionFactory* collectionFactory,
        GameEffects::IModifierEffectFactory* effectFactory)
    : m_GameEffects(gameEffects), m_CollectionFactory(collectionFactory), m_EffectFactory(effectFactory) {}
}
