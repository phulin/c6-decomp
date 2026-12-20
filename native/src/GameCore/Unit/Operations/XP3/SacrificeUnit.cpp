#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2dac1d0
GameCore::Unit::Operations::Types::TypeHash SacrificeUnit::GetOperationHash() {
    return Types::TypeHash::SOOTHSAYER_SACRIFICE;
}

} // namespace GameCore::Unit::Operations::XP3
