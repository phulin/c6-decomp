#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/Belief.hpp"
#include "GameEffects/Objects/City.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/District.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/Improvement.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"
#include "GameEffects/Objects/Player.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/Team.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Unit.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "au/GameEffects/Objects/Destructors.cpp.h"

namespace GameEffects::Objects {

// In XP2 these destructors share the ModifierObject body at 0x23358c0.
// Keep their definitions together so Clang can emit the same aliases.
// Linux XP2 RVA 0x23358c0
// Linux XP2 RVA 0x2335910
ModifierObject::~ModifierObject() = default;



































} // namespace GameEffects::Objects
