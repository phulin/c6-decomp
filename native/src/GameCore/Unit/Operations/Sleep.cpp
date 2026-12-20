#include "GameCore/Unit/Operations/Sleep.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dacb20
Sleep::Sleep()
    : BaseHandler(GetOperationHash()) {}

} // namespace GameCore::Unit::Operations
