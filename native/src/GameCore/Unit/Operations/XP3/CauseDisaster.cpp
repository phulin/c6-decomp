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
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2d99400
void CauseDisaster::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99430
XP3::CauseDisaster * CauseDisaster::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.cpp",
        39, 51, 0) CauseDisaster();
}

// Linux XP2 RVA 0x2d994a0
CauseDisaster::CauseDisaster() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP3
