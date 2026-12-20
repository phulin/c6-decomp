#include "GameCore/Unit/Operations/Manager.hpp"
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

// Linux XP2 RVA 0x2d99400
void CauseDisaster::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99430
XP3::CauseDisaster * CauseDisaster::Create() {
    return new CauseDisaster();
}

// Linux XP2 RVA 0x2d994a0
CauseDisaster::CauseDisaster() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP3
