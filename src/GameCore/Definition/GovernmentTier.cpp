#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GovernmentTier.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentTier.cpp.h"

















namespace GameCore::Definition {





// Linux XP2 RVA 0x231c490
const char * GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}







} // namespace GameCore::Definition
