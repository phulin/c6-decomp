#include "String/BasicT.inl"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2230010
void GameCore::Definition::DistrictReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228f240
int32 GameCore::Definition::DistrictReplace::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c4d90
void GameCore::Definition::DistrictReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c52c0
uint32 GameCore::Definition::DistrictReplace::GetTypeHash() const {
    return m_CivUniqueDistrictTypeHash;
}

// Linux XP2 RVA 0x2939440
uint32 GameCore::Definition::DistrictReplace::GetCivUniqueDistrictTypeHash() const {
    return m_CivUniqueDistrictTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dd960
const GameCore::Definition::District * DistrictReplace::GetBaseDistrictReference() const { return m_BaseDistrictReference; }

// Linux XP2 RVA 0x20f32b0
const GameCore::Definition::District * DistrictReplace::GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }

// Linux XP2 RVA 0x21f5320
void DistrictReplace::SetCivUniqueDistrictType(const char * civUniqueDistrictType) {
    if (civUniqueDistrictType) {
        m_CivUniqueDistrictType = civUniqueDistrictType;
        m_CivUniqueDistrictTypeHash = GameCore::Utilities::MakeHash(civUniqueDistrictType);
    } else {
        m_CivUniqueDistrictType.Empty();
        m_CivUniqueDistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f5360
void DistrictReplace::SetReplacesDistrictType(const char * replacesDistrictType) {
    if (replacesDistrictType) {
        m_ReplacesDistrictType = replacesDistrictType;
    } else {
        m_ReplacesDistrictType.Empty();
    }
}

// Linux XP2 RVA 0x228f9d0
void DistrictReplace::SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference) { m_BaseDistrictReference = baseDistrictReference; }

// Linux XP2 RVA 0x228fa00
void DistrictReplace::SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference) { m_ReplacementDistrictReference = replacementDistrictReference; }

// Linux XP2 RVA 0x231bb40
void DistrictReplace::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bb70
const char * DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

// Linux XP2 RVA 0x2baaff0
const char * DistrictReplace::GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }

// Linux XP2 RVA 0x222ffb0
DistrictReplace::DistrictReplace() = default;

// Linux XP2 RVA 0x227b0a0
// Linux XP2 RVA 0x227b0d0
DistrictReplace::~DistrictReplace() = default;

} // namespace GameCore::Definition
