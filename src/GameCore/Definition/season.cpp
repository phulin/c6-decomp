#include "GameCore/Definition/season.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217630
void Season::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2217650
void Season::SetSeasonType(const char* seasonType) {
    m_SeasonType = seasonType ? seasonType : "";
    m_SeasonTypeHash = seasonType ? c6::initialization::MakeHash(seasonType) : 0;
}

// Linux XP2 RVA 0x226e1e0
Season::Season() = default;

// Linux XP2 RVA 0x2280320
// Linux XP2 RVA 0x2280350
Season::~Season() = default;

// XP2 pending 0x231e310
void Season::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e310: push   r14
    0x231e312: push   rbx
    0x231e313: push   rax
    0x231e314: mov    r14,rsi
    0x231e317: mov    rbx,rdi
    0x231e31a: call   1e5b410 <GameCore::Definition::Season::GetTypeName() const@plt>
    0x231e31f: mov    rdi,rbx
    0x231e322: mov    rsi,r14
    0x231e325: mov    rdx,rax
    0x231e328: add    rsp,0x8
    0x231e32c: pop    rbx
    0x231e32d: pop    r14
    0x231e32f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e310);
}

// Linux XP2 RVA 0x231e340
const char* Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
const char* Season::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
