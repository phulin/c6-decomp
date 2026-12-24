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

namespace GameEffects::Objects {

// In XP2 these destructors share the ModifierObject body at 0x23358c0.
// Keep their definitions together so Clang can emit the same aliases.
// Linux XP2 RVA 0x23358c0
// Linux XP2 RVA 0x2335910
ModifierObject::~ModifierObject() = default;

// Linux XP2 RVA 0x23724a0
ArtifactExtraction::~ArtifactExtraction() = default;

// Linux XP2 RVA 0x2372c40
CombatResults::~CombatResults() = default;

// Linux XP2 RVA 0x2373470
UnitDeath::~UnitDeath() = default;

// Linux XP2 RVA 0x23e7f00
Alliance::~Alliance() = default;

// Linux XP2 RVA 0x23e86b0
Belief::~Belief() = default;

// Linux XP2 RVA 0x23e8ea0
City::~City() = default;

// Linux XP2 RVA 0x23e9a00
Congress::~Congress() = default;

// Linux XP2 RVA 0x23e9f80
District::~District() = default;

// Linux XP2 RVA 0x23eac60
Emergency::~Emergency() = default;

// Linux XP2 RVA 0x23eb660
Game::~Game() = default;

// Linux XP2 RVA 0x23ebc00
Governor::~Governor() = default;

// Linux XP2 RVA 0x23ec980
Improvement::~Improvement() = default;

// Linux XP2 RVA 0x23ed590
Player::~Player() = default;

// Linux XP2 RVA 0x23ee720
PotentialTradeRoute::~PotentialTradeRoute() = default;

// Linux XP2 RVA 0x23ef800
Team::~Team() = default;

// Linux XP2 RVA 0x23f0150
TradeRoute::~TradeRoute() = default;

// Linux XP2 RVA 0x23f0cc0
Unit::~Unit() = default;

} // namespace GameEffects::Objects
