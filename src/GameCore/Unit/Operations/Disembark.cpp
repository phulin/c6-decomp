#include "GameCore/Unit/Operations/Disembark.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Disembark.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ca40
GameCore::Unit::Operations::Disembark * Disembark::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Disembark.cpp",
        17, 51, 0) Disembark();
}

// Linux XP2 RVA 0x2d9ca10
void Disembark::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9cab0
UnitOperationTypes Disembark::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cae0
Disembark::Disembark() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9cb10
bool Disembark::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

// Linux XP2 RVA 0x2d9cb20
void Disembark::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    kCallerData.bAction = true;
}

} // namespace GameCore::Unit::Operations
