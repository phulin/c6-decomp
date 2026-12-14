#include "xp2/GameCore/WorldBuilder/ValueChangedEntry.hpp"

namespace xp2::GameCore::WorldBuilder {

// XP2 pending 0x2d5ae50
ValueChangedEntry::~ValueChangedEntry() {
    /* XP2 assembly
    0x2d5ae50: push   rbx
    0x2d5ae51: mov    rbx,rdi
    0x2d5ae54: lea    rdi,[rbx+0x30]
    0x2d5ae58: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d5ae5d: add    rbx,0x8
    0x2d5ae61: mov    rdi,rbx
    0x2d5ae64: pop    rbx
    0x2d5ae65: jmp    1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    */
    xp2::unimplemented(0x2d5ae50);
}

// XP2 pending 0x2d5cbf0
const GameCore::WorldBuilder::ValueEntry & ValueChangedEntry::GetChanged() const {
    /* XP2 assembly
    0x2d5cbf0: lea    rax,[rdi+0x30]
    0x2d5cbf4: ret
    */
    xp2::unimplemented(0x2d5cbf0);
}

// XP2 pending 0x2d66f80
unsigned int ValueChangedEntry::GetType() const {
    /* XP2 assembly
    0x2d66f80: mov    eax,DWORD PTR [rdi]
    0x2d66f82: ret
    */
    xp2::unimplemented(0x2d66f80);
}

// XP2 pending 0x2d66f90
const GameCore::WorldBuilder::ValueEntry & ValueChangedEntry::GetOriginal() const {
    /* XP2 assembly
    0x2d66f90: lea    rax,[rdi+0x8]
    0x2d66f94: ret
    */
    xp2::unimplemented(0x2d66f90);
}

// XP2 pending 0x2d74be0
ValueChangedEntry::ValueChangedEntry(unsigned int uiType) {
    /* XP2 assembly
    0x2d74be0: push   r14
    0x2d74be2: push   rbx
    0x2d74be3: push   rax
    0x2d74be4: mov    rbx,rdi
    0x2d74be7: mov    DWORD PTR [rbx],esi
    0x2d74be9: lea    r14,[rbx+0x8]
    0x2d74bed: mov    rdi,r14
    0x2d74bf0: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d74bf5: add    rbx,0x30
    0x2d74bf9: mov    rdi,rbx
    0x2d74bfc: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d74c01: add    rsp,0x8
    0x2d74c05: pop    rbx
    0x2d74c06: pop    r14
    0x2d74c08: ret
    0x2d74c09: mov    rbx,rax
    0x2d74c0c: mov    rdi,r14
    0x2d74c0f: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74c14: mov    rdi,rbx
    0x2d74c17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74be0);
}

// XP2 pending 0x2d74c20
ValueChangedEntry::ValueChangedEntry(GameCore::WorldBuilder::ValueChangedEntry && rhs) {
    /* XP2 assembly
    0x2d74c20: push   r15
    0x2d74c22: push   r14
    0x2d74c24: push   rbx
    0x2d74c25: mov    r15,rsi
    0x2d74c28: mov    rbx,rdi
    0x2d74c2b: mov    eax,DWORD PTR [r15]
    0x2d74c2e: mov    DWORD PTR [rbx],eax
    0x2d74c30: lea    r14,[rbx+0x8]
    0x2d74c34: lea    rsi,[r15+0x8]
    0x2d74c38: mov    rdi,r14
    0x2d74c3b: call   1f8aa60 <GameCore::WorldBuilder::ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d74c40: add    rbx,0x30
    0x2d74c44: add    r15,0x30
    0x2d74c48: mov    rdi,rbx
    0x2d74c4b: mov    rsi,r15
    0x2d74c4e: call   1f8aa60 <GameCore::WorldBuilder::ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d74c53: pop    rbx
    0x2d74c54: pop    r14
    0x2d74c56: pop    r15
    0x2d74c58: ret
    0x2d74c59: mov    rbx,rax
    0x2d74c5c: mov    rdi,r14
    0x2d74c5f: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74c64: mov    rdi,rbx
    0x2d74c67: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74c20);
}

// XP2 pending 0x2d75630
GameCore::WorldBuilder::ValueEntry & ValueChangedEntry::EditOriginal() {
    /* XP2 assembly
    0x2d75630: lea    rax,[rdi+0x8]
    0x2d75634: ret
    */
    xp2::unimplemented(0x2d75630);
}

// XP2 pending 0x2d75640
const GameCore::WorldBuilder::ValueEntry & ValueChangedEntry::GetCurrent() const {
    /* XP2 assembly
    0x2d75640: push   r14
    0x2d75642: push   rbx
    0x2d75643: push   rax
    0x2d75644: mov    rbx,rdi
    0x2d75647: lea    r14,[rbx+0x30]
    0x2d7564b: mov    rdi,r14
    0x2d7564e: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d75653: lea    rcx,[rbx+0x8]
    0x2d75657: test   al,al
    0x2d75659: cmovne rcx,r14
    0x2d7565d: mov    rax,rcx
    0x2d75660: add    rsp,0x8
    0x2d75664: pop    rbx
    0x2d75665: pop    r14
    0x2d75667: ret
    */
    xp2::unimplemented(0x2d75640);
}

// XP2 pending 0x2d75670
GameCore::WorldBuilder::ValueEntry & ValueChangedEntry::EditChanged() {
    /* XP2 assembly
    0x2d75670: lea    rax,[rdi+0x30]
    0x2d75674: ret
    */
    xp2::unimplemented(0x2d75670);
}

} // namespace xp2::GameCore::WorldBuilder
