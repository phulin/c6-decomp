#include "String/BasicT.inl"
#include "GameCore/Definition/Flavor.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2235090
void GameCore::Definition::Flavor::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22cd590
void GameCore::Definition::Flavor::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22cdac0
uint32 GameCore::Definition::Flavor::GetTypeHash() const {
    return m_FlavorTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9970
void Flavor::SetFlavorType(const char * flavorType) {
    if (flavorType) {
        m_FlavorType = flavorType;
        m_FlavorTypeHash = GameCore::Utilities::MakeHash(flavorType);
    } else {
        m_FlavorType.Empty();
        m_FlavorTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c0a0
void Flavor::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c0d0
const char * Flavor::GetTypeName() const {
    return m_FlavorType.c_str();
}

// Linux XP2 RVA 0x2235050
Flavor::Flavor() = default;

// Linux XP2 RVA 0x227c090
// Linux XP2 RVA 0x227c0c0
Flavor::~Flavor() = default;

} // namespace GameCore::Definition
