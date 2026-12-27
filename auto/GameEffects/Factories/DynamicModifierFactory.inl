#pragma once
#include "GameEffects/Factories/DynamicModifierFactory.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/Instance.hpp"
namespace GameEffects::Factories {
inline DynamicModifierFactory::DynamicModifierFactory(GameEffects::Instance& gameEffects,
        GameEffects::IModifierCollectionFactory* collectionFactory,
        GameEffects::IModifierEffectFactory* effectFactory)
    : m_GameEffects(gameEffects), m_CollectionFactory(collectionFactory), m_EffectFactory(effectFactory) {}
}
