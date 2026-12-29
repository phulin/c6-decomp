#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedSea.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d2b0
const char * NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}

} // namespace GameCore::Definition
