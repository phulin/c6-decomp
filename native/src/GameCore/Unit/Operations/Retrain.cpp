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

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab220
GameCore::Unit::Operations::Retrain * Retrain::Create() { return new Retrain(); }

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

// Linux XP2 RVA 0x2dab330
Types::TypeHash Retrain::GetOperationHash() {
    return Types::TypeHash::RETRAIN;
}

} // namespace GameCore::Unit::Operations
