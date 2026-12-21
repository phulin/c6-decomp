#include "GameCore/Unit/Operations/Manager.hpp"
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
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab220
GameCore::Unit::Operations::Retrain * Retrain::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Retrain.cpp",
        21, 51, 0) Retrain();
}

// Linux XP2 RVA 0x2dab1f0
void Retrain::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dab260
UnitOperationTypes Retrain::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab290
Retrain::Retrain() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dab2c0
bool Retrain::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

} // namespace GameCore::Unit::Operations
