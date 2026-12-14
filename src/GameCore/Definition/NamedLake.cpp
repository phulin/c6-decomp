#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203990
void NamedLake::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22039b0
void NamedLake::SetNamedLakeType(const char* namedLakeType) {
    m_NamedLakeType = namedLakeType ? namedLakeType : "";
    m_NamedLakeTypeHash = namedLakeType ? GameCore::Utilities::MakeHash(namedLakeType) : 0;
}

// Linux XP2 RVA 0x223fcf0
NamedLake::NamedLake() = default;

// Linux XP2 RVA 0x227e2d0
// Linux XP2 RVA 0x227e310
NamedLake::~NamedLake() = default;

// Linux XP2 RVA 0x231d140
void NamedLake::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d170
const char* NamedLake::GetTypeName() const {
    return m_NamedLakeType.c_str();
}

} // namespace GameCore::Definition
