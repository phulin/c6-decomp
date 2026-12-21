#include "String/BasicT.inl"
#include "GameCore/Definition/Religion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x217a490
uint32 GameCore::Definition::Religion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x217a4e0
bool GameCore::Definition::Religion::IsRequiresCustomName() const {
    return m_RequiresCustomName;
}

// Linux XP2 RVA 0x217a740
uint32 GameCore::Definition::Religion::GetTypeHash() const {
    return m_ReligionTypeHash;
}

// Linux XP2 RVA 0x22463a0
void GameCore::Definition::Religion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22463b0
void GameCore::Definition::Religion::SetIsPantheon(bool pantheon) {
    this->m_Pantheon = pantheon;
}

// Linux XP2 RVA 0x22463c0
void GameCore::Definition::Religion::SetIsRequiresCustomName(bool requiresCustomName) {
    this->m_RequiresCustomName = requiresCustomName;
}

// Linux XP2 RVA 0x2289ea0
int32 GameCore::Definition::Religion::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22fb990
void GameCore::Definition::Religion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2907750
uint32 GameCore::Definition::Religion::GetReligionTypeHash() const {
    return m_ReligionTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a070
void Religion::SetColor(const char * color) {
    if (color) m_Color = color;
    else m_Color.Empty();
}

// Linux XP2 RVA 0x220a090
void Religion::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x220a0b0
void Religion::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x220a0d0
void Religion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
        m_ReligionTypeHash = GameCore::Utilities::MakeHash(religionType);
    } else {
        m_ReligionType.Empty();
        m_ReligionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dc90
void Religion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231dcc0
const char * Religion::GetTypeName() const { return m_ReligionType.c_str(); }

// Linux XP2 RVA 0x27673d0
const char * Religion::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x29074a0
const char * Religion::GetReligionType() const { return m_ReligionType.c_str(); }

// Linux XP2 RVA 0x2246310
Religion::Religion() = default;

// Linux XP2 RVA 0x227f970
// Linux XP2 RVA 0x227f9b0
Religion::~Religion() = default;

} // namespace GameCore::Definition
