#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GovernmentTier.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentTier.cpp.h"

















namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb070
void GovernmentTier::SetTierType(const char * tierType) {
    if (tierType) {
        m_TierType = tierType;
        m_TierTypeHash = GameCore::Utilities::MakeHash(tierType);
    } else {
        m_TierType.Empty();
        m_TierTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231c490
const char * GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}







} // namespace GameCore::Definition
