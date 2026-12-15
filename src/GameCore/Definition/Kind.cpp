#include "GameCore/Definition/Kind.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201270
void Kind::SetKind(const char* kind) {
    m_Kind = kind ? kind : "";
}

// Linux XP2 RVA 0x223d900
Kind::Kind() = default;

// Linux XP2 RVA 0x227dac0
// Linux XP2 RVA 0x227daf0
Kind::~Kind() = default;

// Linux XP2 RVA 0x231cc80
void Kind::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223d940
    void Kind::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e1f50
    void Kind::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223d950
    void Kind::SetHash(std::int32_t hash) { m_Hash = hash; }

}
