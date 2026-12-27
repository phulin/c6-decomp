#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Map.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Map.cpp.h"



















































namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}



















} // namespace GameCore::Definition
