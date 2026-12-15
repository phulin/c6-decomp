#include "GameCore/Definition/ResolutionEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215020
void ResolutionEffect::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x2215040
void ResolutionEffect::SetResolutionType(const char* resolutionType) {
    m_ResolutionType = resolutionType ? resolutionType : "";
}

// Linux XP2 RVA 0x226b470
ResolutionEffect::ResolutionEffect() = default;

// Linux XP2 RVA 0x227fad0
// Linux XP2 RVA 0x227fb00
ResolutionEffect::~ResolutionEffect() = default;

// Linux XP2 RVA 0x231dd50
void ResolutionEffect::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x231f590
    [[nodiscard]] std::int32_t ResolutionEffect::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226b4d0
    void ResolutionEffect::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fc990
    void ResolutionEffect::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226b4e0
    void ResolutionEffect::SetResolutionEffectId(std::int32_t resolutionEffectId) { m_ResolutionEffectId = resolutionEffectId; }

    // Linux XP2 RVA 0x226b4f0
    void ResolutionEffect::SetWhichEffect(std::int32_t whichEffect) { m_WhichEffect = whichEffect; }

    // Linux XP2 RVA 0x2907880
    [[nodiscard]] const char* ResolutionEffect::GetModifierId() const { return m_ModifierId.c_str(); }

    // Linux XP2 RVA 0x242c490
    [[nodiscard]] std::int32_t ResolutionEffect::GetWhichEffect() const { return m_WhichEffect; }

}
