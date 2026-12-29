#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ProposalBlocker.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d730
const char * ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}

} // namespace GameCore::Definition
