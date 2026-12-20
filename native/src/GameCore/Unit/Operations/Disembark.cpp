#include "GameCore/Unit/Operations/Disembark.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ca40
GameCore::Unit::Operations::Disembark * Disembark::Create() { return new Disembark(); }

} // namespace GameCore::Unit::Operations
