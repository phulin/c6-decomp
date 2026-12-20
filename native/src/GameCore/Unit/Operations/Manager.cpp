#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da16b0
const char * Manager::GetHandlerName(UnitOperationTypes eOperation) const {
    return GameCore::Types::GetName(eOperation);
}

// Linux XP2 RVA 0x2da24d0
bool Manager::ShouldShowMoves(Unit::Instance * pkUnit) const {
    Context::Globals::GetConfiguration()->IsQuickMovement();
    return false;
}

// Linux XP2 RVA 0x2da2ae0
bool Manager::IsDoingPartialMove(Unit::Instance * pkUnit) const {
    return false;
}

} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2da14b0
void GameCore::Unit::Operations::Manager::Reset() {}
