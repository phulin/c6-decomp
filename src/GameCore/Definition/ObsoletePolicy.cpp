#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "au/GameCore/Definition/ObsoletePolicy.cpp.h"







namespace GameCore::Definition {

// Linux XP2 RVA 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char * obsoletePolicy) {
    if (obsoletePolicy) m_ObsoletePolicy = obsoletePolicy;
    else m_ObsoletePolicy.Clear();
}



// Linux XP2 RVA 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass) {
    if (requiresAvailableGreatPersonClass) m_RequiresAvailableGreatPersonClass = requiresAvailableGreatPersonClass;
    else m_RequiresAvailableGreatPersonClass.Clear();
}





















} // namespace GameCore::Definition
