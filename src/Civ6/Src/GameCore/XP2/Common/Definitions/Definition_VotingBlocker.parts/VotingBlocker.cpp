#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.parts/VotingBlocker.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/VotingBlocker.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f3b0
const char * VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}

} // namespace GameCore::Definition
