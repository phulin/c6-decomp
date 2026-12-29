#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "au/GameCore/Definition/ScoringLineItem.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e2e0
const char * ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}

} // namespace GameCore::Definition
