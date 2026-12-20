#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/String.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db76a0
GameCore::Unit::Operations::Types::TypeHash SpyZombify::GetOperationHash() {
    return Types::TypeHash::SPY_ZOMBIFY;
}

} // namespace GameCore::Unit::Operations
