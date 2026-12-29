#pragma once

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

namespace GameCore::Cache::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void HeroesManager::Update(const Values& kValues) { m_kValues = kValues; }
}
