#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Leader.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201350
void Leader::SetInheritFrom(const char * inheritFrom) {
    if (inheritFrom) m_InheritFrom = inheritFrom;
    else m_InheritFrom.Clear();
}

// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x227db30
// Linux XP2 RVA 0x227dbb0

} // namespace GameCore::Definition
