#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2d999b0
GameCore::Unit::Operations::Types::TypeHash CauseDisaster::GetOperationHash() {
    return Types::TypeHash::CAUSE_DISASTER;
}

} // namespace GameCore::Unit::Operations::XP3
