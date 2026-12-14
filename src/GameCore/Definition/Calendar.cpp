#include "GameCore/Definition/Calendar.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eebc0
void Calendar::SetCalendarType(const char* calendarType) {
    m_CalendarType = calendarType ? calendarType : "";
    m_CalendarTypeHash = calendarType ? c6::initialization::MakeHash(calendarType) : 0;
}

// Linux XP2 RVA 0x21eec00
void Calendar::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x22283b0
Calendar::Calendar() = default;

// Linux XP2 RVA 0x2279870
// Linux XP2 RVA 0x22798a0
Calendar::~Calendar() = default;

// XP2 pending 0x231b1a0
void Calendar::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b1a0: push   r14
    0x231b1a2: push   rbx
    0x231b1a3: push   rax
    0x231b1a4: mov    r14,rsi
    0x231b1a7: mov    rbx,rdi
    0x231b1aa: call   1eccd50 <GameCore::Definition::Calendar::GetTypeName() const@plt>
    0x231b1af: mov    rdi,rbx
    0x231b1b2: mov    rsi,r14
    0x231b1b5: mov    rdx,rax
    0x231b1b8: add    rsp,0x8
    0x231b1bc: pop    rbx
    0x231b1bd: pop    r14
    0x231b1bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b1a0);
}

// Linux XP2 RVA 0x231b1d0
const char* Calendar::GetTypeName() const {
    return m_CalendarType.c_str();
}

} // namespace GameCore::Definition
