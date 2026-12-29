#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedLake.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d170
const char * NamedLake::GetTypeName() const {
    return m_NamedLakeType.c_str();
}

} // namespace GameCore::Definition
