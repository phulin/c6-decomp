#pragma once
#include "GameEffects/ModifierLibrary.hpp"
#include "GameEffects/Instance.hpp"
namespace GameEffects {
inline ModifierLibrary::ModifierLibrary(GameEffects::Instance& gameEffects)
    : m_GameEffects(gameEffects) {}
}
namespace GameEffects {
inline ModifierLibrary::~ModifierLibrary() = default;
}
namespace GameEffects {
inline ModifierFactoryReference ModifierLibrary::GetModifierFactoryByType(ModifierTypeId typeId) const {
    return m_ModifierFactories.Find(typeId);
}
}
