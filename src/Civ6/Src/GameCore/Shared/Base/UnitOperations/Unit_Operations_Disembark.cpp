#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Disembark.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Disembark.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ca10
void Disembark::Register() {
    Manager::Edit().Register(Create());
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
