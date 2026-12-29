#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
namespace GameEffects {
inline ModifierLibrary::ModifierLibrary(GameEffects::Instance& gameEffects)
    : m_GameEffects(gameEffects) {}
}
namespace GameEffects {
}
namespace GameEffects {
inline ModifierFactoryReference ModifierLibrary::GetModifierFactoryByType(ModifierTypeId typeId) const {
    return m_ModifierFactories.Find(typeId);
}
}
