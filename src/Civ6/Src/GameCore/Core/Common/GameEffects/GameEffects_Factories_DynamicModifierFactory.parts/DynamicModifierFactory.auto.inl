#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_DynamicModifierFactory.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
namespace GameEffects::Factories {
inline DynamicModifierFactory::DynamicModifierFactory(GameEffects::Instance& gameEffects,
        GameEffects::IModifierCollectionFactory* collectionFactory,
        GameEffects::IModifierEffectFactory* effectFactory)
    : m_GameEffects(gameEffects), m_CollectionFactory(collectionFactory), m_EffectFactory(effectFactory) {}
}
