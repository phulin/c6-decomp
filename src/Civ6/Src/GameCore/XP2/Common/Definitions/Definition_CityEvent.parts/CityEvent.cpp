#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/CityEvent.cpp.h"

// Linux XP2 RVA 0x210e160
int32 GameCore::Definition::CityEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b230
const char * CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition
