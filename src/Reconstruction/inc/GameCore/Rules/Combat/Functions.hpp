#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Rules::Combat { class Instance; }
namespace GameCore::Rules { class IInstance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Combat {

// XP2 declaration 0x2bd8820
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd88a0
GameCore::Rules::Combat::Instance & Get();
// XP2 declaration 0x2be18e0
bool TestAdjacentEnemyUnits(const GameCore::District::Instance * pkDistrict, GameCore::PlayerTypes eEnemy, std::function<bool (const GameCore::Unit::Instance *)> kFunc);

} // namespace GameCore::Rules::Combat
