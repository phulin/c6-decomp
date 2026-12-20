#include "GameCore/Unit/Operations/XP2/RestRepair.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8520
GameCore::Unit::Operations::Types::TypeHash RestRepair::GetOperationHash() {
    return Types::TypeHash::REST_REPAIR;
}

} // namespace GameCore::Unit::Operations::XP2
