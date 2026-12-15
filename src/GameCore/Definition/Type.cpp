#include "GameCore/Definition/Type.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ae00
void Type::SetKind(const char* kind) {
    m_Kind = kind ? kind : "";
}

// Linux XP2 RVA 0x221ae20
void Type::SetType(const char* type) {
    m_Type = type ? type : "";
    m_TypeHash = type ? GameCore::Utilities::MakeHash(type) : 0;
}

// Linux XP2 RVA 0x22732b0
Type::Type() = default;

// Linux XP2 RVA 0x2281140
// Linux XP2 RVA 0x2281170
Type::~Type() = default;

// Linux XP2 RVA 0x231ec40
void Type::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ec70
const char* Type::GetTypeName() const {
    return m_Type.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2273310
    void Type::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230eeb0
    void Type::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x230f3e0
    [[nodiscard]] std::uint32_t Type::GetTypeHash() const { return m_TypeHash; }

    // Linux XP2 RVA 0x2273320
    void Type::SetHash(std::int32_t hash) { m_Hash = hash; }

}
