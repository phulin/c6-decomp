#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221de70
void UnitReplace::SetCivUniqueUnitType(const char* civUniqueUnitType) {
    m_CivUniqueUnitType = civUniqueUnitType ? civUniqueUnitType : "";
    m_CivUniqueUnitTypeHash = civUniqueUnitType ? GameCore::Utilities::MakeHash(civUniqueUnitType) : 0;
}

// Linux XP2 RVA 0x221deb0
void UnitReplace::SetReplacesUnitType(const char* replacesUnitType) {
    m_ReplacesUnitType = replacesUnitType ? replacesUnitType : "";
}

// Linux XP2 RVA 0x2276a30
UnitReplace::UnitReplace() = default;

// Linux XP2 RVA 0x2281990
// Linux XP2 RVA 0x22819c0
UnitReplace::~UnitReplace() = default;

// Linux XP2 RVA 0x231f1a0
void UnitReplace::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f1d0
const char* UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23245c0
    [[nodiscard]] std::int32_t UnitReplace::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2276a90
    void UnitReplace::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2316250
    void UnitReplace::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2316780
    [[nodiscard]] std::uint32_t UnitReplace::GetTypeHash() const { return m_CivUniqueUnitTypeHash; }

    // Linux XP2 RVA 0x23256c0
    void UnitReplace::SetBaseUnitReference(const Unit* baseUnitReference) { m_BaseUnitReference = baseUnitReference; }

    // Linux XP2 RVA 0x23256f0
    void UnitReplace::SetReplacementUnitReference(const Unit* replacementUnitReference) { m_ReplacementUnitReference = replacementUnitReference; }

    // Linux XP2 RVA 0x294d1f0
    [[nodiscard]] const Unit* UnitReplace::GetBaseUnitReference() const { return m_BaseUnitReference; }

    // Linux XP2 RVA 0x26aeb80
    [[nodiscard]] const Unit* UnitReplace::GetReplacementUnitReference() const { return m_ReplacementUnitReference; }

}
