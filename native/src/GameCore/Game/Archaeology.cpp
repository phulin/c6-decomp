#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/TempVectorRecord.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

// Linux XP2 RVA 0x295f010
void GameCore::Game::Archaeology::DoTurn() {
}

namespace GameCore::Game {

// Linux XP2 RVA 0x295f000
void Archaeology::Uninitialize() { Reset(); }

} // namespace GameCore::Game
