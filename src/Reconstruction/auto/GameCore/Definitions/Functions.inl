#pragma once
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

namespace GameCore::Definitions {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline const GameCore::Definition::HeroClassCollection & GetHeroClassDefinitions() {
    return Context::Globals::GetDefinitions()->GetHeroClassDefinitions();
}
}
