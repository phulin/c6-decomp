#include "GameEffects/Objects/Player.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23edb30
GameCore::Game::Instance * Player::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23edb50
const GameCore::Game::Instance * Player::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eda10
bool GameEffects::Objects::Player::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eda20
GameEffects::PlayerSubType GameEffects::Objects::Player::GetPlayerSubType() const { return m_SubType; }
