#include "String/BasicT.inl"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ProposalBlocker.cpp.h"







namespace GameCore::Definition {







// Linux XP2 RVA 0x231d730
const char * ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}



} // namespace GameCore::Definition
