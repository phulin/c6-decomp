#include "GameCore/Unit/Operations/Retrain.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab220
GameCore::Unit::Operations::Retrain * Retrain::Create() { return new Retrain(); }

} // namespace GameCore::Unit::Operations
