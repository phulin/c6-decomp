#include "GameCore/Unit/Operations/Embark.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9cbb0
GameCore::Unit::Operations::Embark * Embark::Create() { return new Embark(); }

// Linux XP2 RVA 0x2d9cb80
void Embark::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9cc20
UnitOperationTypes Embark::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cc50
Embark::Embark() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9cc80
bool Embark::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

// Linux XP2 RVA 0x2d9cc90
void Embark::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9cca0
Types::TypeHash Embark::GetOperationHash() {
    return Types::TypeHash::EMBARK;
}

} // namespace GameCore::Unit::Operations
