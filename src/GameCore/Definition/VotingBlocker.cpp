#include "GameCore/Definition/VotingBlocker.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/VotingBlocker.cpp.h"











namespace GameCore::Definition {







// Linux XP2 RVA 0x231f3b0
const char * VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}



} // namespace GameCore::Definition
