#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
namespace GameEffects {
inline TextProvider::TextProvider(Instance& gameEffects) : m_GameEffects(gameEffects) {}
}
