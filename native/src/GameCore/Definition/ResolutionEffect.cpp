#include "String/BasicT.inl"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x226b4d0
void GameCore::Definition::ResolutionEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226b4e0
void GameCore::Definition::ResolutionEffect::SetResolutionEffectId(int32 resolutionEffectId) {
    this->m_ResolutionEffectId = resolutionEffectId;
}

// Linux XP2 RVA 0x226b4f0
void GameCore::Definition::ResolutionEffect::SetWhichEffect(int32 whichEffect) {
    this->m_WhichEffect = whichEffect;
}

// Linux XP2 RVA 0x22fc990
void GameCore::Definition::ResolutionEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x231f590
int32 GameCore::Definition::ResolutionEffect::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x242c490
int32 GameCore::Definition::ResolutionEffect::GetWhichEffect() const {
    return m_WhichEffect;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215020
void ResolutionEffect::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x2215040
void ResolutionEffect::SetResolutionType(const char * resolutionType) {
    if (resolutionType) {
        m_ResolutionType = resolutionType;
    } else {
        m_ResolutionType.Empty();
    }
}

// Linux XP2 RVA 0x231dd50
void ResolutionEffect::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2907880
const char * ResolutionEffect::GetModifierId() const { return m_ModifierId.c_str(); }

// Linux XP2 RVA 0x226b470
ResolutionEffect::ResolutionEffect() = default;

// Linux XP2 RVA 0x227fad0
// Linux XP2 RVA 0x227fb00
ResolutionEffect::~ResolutionEffect() = default;

} // namespace GameCore::Definition
