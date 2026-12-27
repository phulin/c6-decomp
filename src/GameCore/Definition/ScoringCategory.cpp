#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/ScoringCategory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ScoringCategory.cpp.h"















namespace GameCore::Definition {







// Linux XP2 RVA 0x231e280
const char * ScoringCategory::GetTypeName() const {
    return m_CategoryType.c_str();
}









} // namespace GameCore::Definition
