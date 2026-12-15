#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a070
void Religion::SetColor(const char* color) {
    m_Color = color ? color : "";
}

// Linux XP2 RVA 0x220a090
void Religion::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x220a0b0
void Religion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x220a0d0
void Religion::SetReligionType(const char* religionType) {
    m_ReligionType = religionType ? religionType : "";
    m_ReligionTypeHash = religionType ? GameCore::Utilities::MakeHash(religionType) : 0;
}

// Linux XP2 RVA 0x2246310
Religion::Religion() = default;

// Linux XP2 RVA 0x227f970
// Linux XP2 RVA 0x227f9b0
Religion::~Religion() = default;

// Linux XP2 RVA 0x231dc90
void Religion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2289ea0
    [[nodiscard]] std::int32_t Religion::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22463a0
    void Religion::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fb990
    void Religion::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22463b0
    void Religion::SetIsPantheon(bool pantheon) { m_Pantheon = pantheon; }

    // Linux XP2 RVA 0x22463c0
    void Religion::SetIsRequiresCustomName(bool requiresCustomName) { m_RequiresCustomName = requiresCustomName; }

    // Linux XP2 RVA 0x27673d0
    [[nodiscard]] const char* Religion::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x29074a0
    [[nodiscard]] const char* Religion::GetReligionType() const { return m_ReligionType.c_str(); }

    // Linux XP2 RVA 0x231dcc0
    [[nodiscard]] const char* Religion::GetTypeName() const { return m_ReligionType.c_str(); }

    // Linux XP2 RVA 0x217a4e0
    [[nodiscard]] bool Religion::IsRequiresCustomName() const { return m_RequiresCustomName; }

    // Linux XP2 RVA 0x217a490
    [[nodiscard]] std::uint32_t Religion::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2907750
    [[nodiscard]] std::uint32_t Religion::GetReligionTypeHash() const { return m_ReligionTypeHash; }

    // Linux XP2 RVA 0x217a740
    [[nodiscard]] std::uint32_t Religion::GetTypeHash() const { return m_ReligionTypeHash; }

}
