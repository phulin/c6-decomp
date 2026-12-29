#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ResourceCorporation.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e010
const char * ResourceCorporation::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition
