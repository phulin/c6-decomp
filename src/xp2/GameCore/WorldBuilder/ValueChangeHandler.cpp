#include "xp2/GameCore/WorldBuilder/ValueChangeHandler.hpp"

namespace xp2::GameCore::WorldBuilder {

// XP2 pending 0x2d5af20
ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    /* XP2 assembly
    0x2d5af20: mov    rax,QWORD PTR [rip+0xdb7dc9]        # 3b12cf0 <vtable for GameCore::WorldBuilder::ValueChangeHandler+0x19d38>
    0x2d5af27: add    rax,0x10
    0x2d5af2b: mov    QWORD PTR [rdi],rax
    0x2d5af2e: mov    QWORD PTR [rdi+0x8],rsi
    0x2d5af32: ret
    */
    xp2::unimplemented(0x2d5af20);
}

// XP2 pending 0x2d5ccd0
bool ValueChangeHandler::Validate(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d5ccd0: mov    al,0x1
    0x2d5ccd2: ret
    */
    xp2::unimplemented(0x2d5ccd0);
}

// XP2 pending 0x2d5cce0
// XP2 pending 0x2d757c0
ValueChangeHandler::~ValueChangeHandler() {
    /* XP2 assembly
    0x2d5cce0: ret
    */
    /* XP2 assembly
    0x2d757c0: push   rbx
    0x2d757c1: mov    rbx,rdi
    0x2d757c4: call   1ea6b50 <GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler()@plt>
    0x2d757c9: mov    rdi,rbx
    0x2d757cc: pop    rbx
    0x2d757cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5cce0);
}

// XP2 pending 0x2d5de60
bool ValueChangeHandler::Validate(const GameCore::Player::ComponentID & kID, unsigned int uiType) {
    /* XP2 assembly
    0x2d5de60: mov    al,0x1
    0x2d5de62: ret
    */
    xp2::unimplemented(0x2d5de60);
}

// XP2 pending 0x2d74c70
GameCore::WorldBuilder::ValueChangedEntry * ValueChangeHandler::Add(const GameCore::Player::ComponentID & kID, unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74c70: push   rbp
    0x2d74c71: push   r15
    0x2d74c73: push   r14
    0x2d74c75: push   r13
    0x2d74c77: push   r12
    0x2d74c79: push   rbx
    0x2d74c7a: push   rax
    0x2d74c7b: mov    r15,rcx
    0x2d74c7e: mov    ebp,edx
    0x2d74c80: mov    r14,rsi
    0x2d74c83: mov    rbx,rdi
    0x2d74c86: cmp    QWORD PTR [rbx+0x8],0x0
    0x2d74c8b: je     2d74d06
    0x2d74c8d: mov    rax,QWORD PTR [rbx]
    0x2d74c90: mov    rdi,rbx
    0x2d74c93: mov    rsi,r14
    0x2d74c96: mov    edx,ebp
    0x2d74c98: call   QWORD PTR [rax+0x8]
    0x2d74c9b: test   al,al
    0x2d74c9d: je     2d74d06
    0x2d74c9f: mov    r12,QWORD PTR [rbx+0x8]
    0x2d74ca3: mov    r13,rsp
    0x2d74ca6: mov    rdi,r13
    0x2d74ca9: mov    rsi,r14
    0x2d74cac: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d74cb1: mov    rdi,r12
    0x2d74cb4: mov    rsi,r13
    0x2d74cb7: call   1f13ac0 <GameCore::WorldBuilder::ChangedObjects::Add(GameCore::Player::ComponentID)@plt>
    0x2d74cbc: test   rax,rax
    0x2d74cbf: je     2d74d06
    0x2d74cc1: mov    rdi,rax
    0x2d74cc4: mov    esi,ebp
    0x2d74cc6: mov    rdx,r15
    0x2d74cc9: call   1f3b540 <GameCore::WorldBuilder::ChangedObjectEntry::Add(unsigned int, char const*)@plt>
    0x2d74cce: mov    r15,rax
    0x2d74cd1: test   r15,r15
    0x2d74cd4: je     2d74d06
    0x2d74cd6: mov    rdi,r15
    0x2d74cd9: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d74cde: mov    rdi,rax
    0x2d74ce1: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74ce6: test   al,al
    0x2d74ce8: jne    2d74d09
    0x2d74cea: mov    rax,QWORD PTR [rbx]
    0x2d74ced: mov    rbp,QWORD PTR [rax+0x10]
    0x2d74cf1: mov    rdi,r15
    0x2d74cf4: call   1e947e0 <GameCore::WorldBuilder::ValueChangedEntry::EditOriginal()@plt>
    0x2d74cf9: mov    rdi,rbx
    0x2d74cfc: mov    rsi,r14
    0x2d74cff: mov    rdx,rax
    0x2d74d02: call   rbp
    0x2d74d04: jmp    2d74d09
    0x2d74d06: xor    r15d,r15d
    0x2d74d09: mov    rax,r15
    0x2d74d0c: add    rsp,0x8
    0x2d74d10: pop    rbx
    0x2d74d11: pop    r12
    0x2d74d13: pop    r13
    0x2d74d15: pop    r14
    0x2d74d17: pop    r15
    0x2d74d19: pop    rbp
    0x2d74d1a: ret
    */
    xp2::unimplemented(0x2d74c70);
}

// XP2 pending 0x2d74eb0
const GameCore::WorldBuilder::ValueEntry & ValueChangeHandler::Get(const GameCore::Player::ComponentID & kID, unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74eb0: push   rax
    0x2d74eb1: mov    rax,QWORD PTR [rdi]
    0x2d74eb4: call   QWORD PTR [rax+0x30]
    0x2d74eb7: test   rax,rax
    0x2d74eba: je     2d74ec6
    0x2d74ebc: mov    rdi,rax
    0x2d74ebf: call   1f2ef40 <GameCore::WorldBuilder::ValueChangedEntry::GetCurrent() const@plt>
    0x2d74ec4: pop    rcx
    0x2d74ec5: ret
    0x2d74ec6: lea    rax,[rip+0xe92e1b]        # 3c07ce8 <GameCore::WorldBuilder::ms_kEmptyValueEntry>
    0x2d74ecd: pop    rcx
    0x2d74ece: ret
    */
    xp2::unimplemented(0x2d74eb0);
}

// XP2 pending 0x2d74ed0
void ValueChangeHandler::Remove(const GameCore::Player::ComponentID & kID, unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d74ed0: push   rbp
    0x2d74ed1: push   r15
    0x2d74ed3: push   r14
    0x2d74ed5: push   r12
    0x2d74ed7: push   rbx
    0x2d74ed8: sub    rsp,0x30
    0x2d74edc: mov    rbx,rcx
    0x2d74edf: mov    r14d,edx
    0x2d74ee2: mov    r15,rsi
    0x2d74ee5: mov    rbp,rdi
    0x2d74ee8: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74eed: mov    rdi,rax
    0x2d74ef0: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d74ef5: test   al,al
    0x2d74ef7: je     2d74f8f
    0x2d74efd: mov    rax,QWORD PTR [rbp+0x0]
    0x2d74f01: mov    rdi,rbp
    0x2d74f04: mov    rsi,r15
    0x2d74f07: mov    edx,r14d
    0x2d74f0a: mov    rcx,rbx
    0x2d74f0d: call   QWORD PTR [rax+0x30]
    0x2d74f10: mov    rbx,rax
    0x2d74f13: test   rbx,rbx
    0x2d74f16: je     2d74f8f
    0x2d74f18: mov    rdi,rbx
    0x2d74f1b: call   1f1da40 <GameCore::WorldBuilder::ValueChangedEntry::GetChanged() const@plt>
    0x2d74f20: mov    rdi,rax
    0x2d74f23: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74f28: test   al,al
    0x2d74f2a: je     2d74f8f
    0x2d74f2c: mov    rdi,rbx
    0x2d74f2f: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d74f34: mov    rdi,rax
    0x2d74f37: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d74f3c: test   al,al
    0x2d74f3e: je     2d74f8f
    0x2d74f40: lea    r12,[rsp+0x8]
    0x2d74f45: mov    rdi,r12
    0x2d74f48: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d74f4d: mov    rdi,rbx
    0x2d74f50: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d74f55: mov    rdi,r12
    0x2d74f58: mov    rsi,rax
    0x2d74f5b: call   1f5cef0 <GameCore::WorldBuilder::ValueEntry::Copy(GameCore::WorldBuilder::ValueEntry const&)@plt>
    0x2d74f60: mov    rax,QWORD PTR [rbp+0x0]
    0x2d74f64: lea    rcx,[rsp+0x8]
    0x2d74f69: mov    rdi,rbp
    0x2d74f6c: mov    rsi,r15
    0x2d74f6f: mov    edx,r14d
    0x2d74f72: call   QWORD PTR [rax+0x38]
    0x2d74f75: mov    rdi,rbx
    0x2d74f78: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d74f7d: mov    rdi,rax
    0x2d74f80: call   1f79ca0 <GameCore::WorldBuilder::ValueEntry::Clear()@plt>
    0x2d74f85: lea    rdi,[rsp+0x8]
    0x2d74f8a: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74f8f: add    rsp,0x30
    0x2d74f93: pop    rbx
    0x2d74f94: pop    r12
    0x2d74f96: pop    r14
    0x2d74f98: pop    r15
    0x2d74f9a: pop    rbp
    0x2d74f9b: ret
    0x2d74f9c: mov    rbx,rax
    0x2d74f9f: lea    rdi,[rsp+0x8]
    0x2d74fa4: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d74fa9: mov    rdi,rbx
    0x2d74fac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d74ed0);
}

// XP2 pending 0x2d74fc0
void ValueChangeHandler::Set(const GameCore::Player::ComponentID & kID, unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d74fc0: push   rbp
    0x2d74fc1: push   r15
    0x2d74fc3: push   r14
    0x2d74fc5: push   r12
    0x2d74fc7: push   rbx
    0x2d74fc8: mov    r14,rcx
    0x2d74fcb: mov    ebp,edx
    0x2d74fcd: mov    r15,rsi
    0x2d74fd0: mov    rbx,rdi
    0x2d74fd3: mov    rax,QWORD PTR [rbx]
    0x2d74fd6: call   QWORD PTR [rax+0x8]
    0x2d74fd9: test   al,al
    0x2d74fdb: je     2d75039
    0x2d74fdd: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d74fe2: mov    rdi,rax
    0x2d74fe5: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d74fea: test   al,al
    0x2d74fec: je     2d75010
    0x2d74fee: mov    rax,QWORD PTR [rbx]
    0x2d74ff1: mov    r12,QWORD PTR [rax+0x30]
    0x2d74ff5: mov    rdi,r14
    0x2d74ff8: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d74ffd: mov    rdi,rbx
    0x2d75000: mov    rsi,r15
    0x2d75003: mov    edx,ebp
    0x2d75005: mov    rcx,rax
    0x2d75008: call   r12
    0x2d7500b: mov    rbp,rax
    0x2d7500e: jmp    2d75012
    0x2d75010: xor    ebp,ebp
    0x2d75012: mov    rax,QWORD PTR [rbx]
    0x2d75015: mov    rdi,rbx
    0x2d75018: mov    rsi,r15
    0x2d7501b: mov    rdx,r14
    0x2d7501e: call   QWORD PTR [rax+0x18]
    0x2d75021: test   rbp,rbp
    0x2d75024: je     2d75039
    0x2d75026: mov    rdi,rbp
    0x2d75029: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d7502e: mov    rdi,rax
    0x2d75031: mov    rsi,r14
    0x2d75034: call   1e3e2f0 <GameCore::WorldBuilder::ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d75039: pop    rbx
    0x2d7503a: pop    r12
    0x2d7503c: pop    r14
    0x2d7503e: pop    r15
    0x2d75040: pop    rbp
    0x2d75041: ret
    */
    xp2::unimplemented(0x2d74fc0);
}

// XP2 pending 0x2d75050
GameCore::WorldBuilder::ValueChangedEntry * ValueChangeHandler::Add(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d75050: push   r15
    0x2d75052: push   r14
    0x2d75054: push   r13
    0x2d75056: push   r12
    0x2d75058: push   rbx
    0x2d75059: sub    rsp,0x10
    0x2d7505d: mov    r15,rdx
    0x2d75060: mov    r14,rsi
    0x2d75063: mov    rbx,rdi
    0x2d75066: cmp    QWORD PTR [rbx+0x8],0x0
    0x2d7506b: je     2d750f8
    0x2d75071: mov    rax,QWORD PTR [rbx]
    0x2d75074: mov    rdi,rbx
    0x2d75077: mov    rsi,r14
    0x2d7507a: mov    rdx,r15
    0x2d7507d: call   QWORD PTR [rax]
    0x2d7507f: test   al,al
    0x2d75081: je     2d750f8
    0x2d75083: mov    r12,QWORD PTR [rbx+0x8]
    0x2d75087: lea    r13,[rsp+0x8]
    0x2d7508c: mov    rdi,r13
    0x2d7508f: mov    rsi,r14
    0x2d75092: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d75097: mov    rdi,r12
    0x2d7509a: mov    rsi,r13
    0x2d7509d: call   1f13ac0 <GameCore::WorldBuilder::ChangedObjects::Add(GameCore::Player::ComponentID)@plt>
    0x2d750a2: mov    r12,rax
    0x2d750a5: test   r12,r12
    0x2d750a8: je     2d750f8
    0x2d750aa: mov    rdi,r14
    0x2d750ad: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d750b2: mov    rdi,r12
    0x2d750b5: mov    esi,eax
    0x2d750b7: mov    rdx,r15
    0x2d750ba: call   1f3b540 <GameCore::WorldBuilder::ChangedObjectEntry::Add(unsigned int, char const*)@plt>
    0x2d750bf: mov    r15,rax
    0x2d750c2: test   r15,r15
    0x2d750c5: je     2d750f8
    0x2d750c7: mov    rdi,r15
    0x2d750ca: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d750cf: mov    rdi,rax
    0x2d750d2: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d750d7: test   al,al
    0x2d750d9: jne    2d750fb
    0x2d750db: mov    rax,QWORD PTR [rbx]
    0x2d750de: mov    r12,QWORD PTR [rax+0x10]
    0x2d750e2: mov    rdi,r15
    0x2d750e5: call   1e947e0 <GameCore::WorldBuilder::ValueChangedEntry::EditOriginal()@plt>
    0x2d750ea: mov    rdi,rbx
    0x2d750ed: mov    rsi,r14
    0x2d750f0: mov    rdx,rax
    0x2d750f3: call   r12
    0x2d750f6: jmp    2d750fb
    0x2d750f8: xor    r15d,r15d
    0x2d750fb: mov    rax,r15
    0x2d750fe: add    rsp,0x10
    0x2d75102: pop    rbx
    0x2d75103: pop    r12
    0x2d75105: pop    r13
    0x2d75107: pop    r14
    0x2d75109: pop    r15
    0x2d7510b: ret
    */
    xp2::unimplemented(0x2d75050);
}

// XP2 pending 0x2d75110
const GameCore::WorldBuilder::ValueEntry & ValueChangeHandler::Get(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d75110: push   rax
    0x2d75111: mov    rax,QWORD PTR [rdi]
    0x2d75114: xor    edx,edx
    0x2d75116: call   QWORD PTR [rax+0x50]
    0x2d75119: test   rax,rax
    0x2d7511c: je     2d75128
    0x2d7511e: mov    rdi,rax
    0x2d75121: call   1f2ef40 <GameCore::WorldBuilder::ValueChangedEntry::GetCurrent() const@plt>
    0x2d75126: pop    rcx
    0x2d75127: ret
    0x2d75128: lea    rax,[rip+0xe92bb9]        # 3c07ce8 <GameCore::WorldBuilder::ms_kEmptyValueEntry>
    0x2d7512f: pop    rcx
    0x2d75130: ret
    */
    xp2::unimplemented(0x2d75110);
}

// XP2 pending 0x2d75140
void ValueChangeHandler::Remove(const GameCore::Player::ComponentID & kID, const char * pszName) {
    /* XP2 assembly
    0x2d75140: push   r15
    0x2d75142: push   r14
    0x2d75144: push   r12
    0x2d75146: push   rbx
    0x2d75147: sub    rsp,0x28
    0x2d7514b: mov    rbx,rdx
    0x2d7514e: mov    r14,rsi
    0x2d75151: mov    r12,rdi
    0x2d75154: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d75159: mov    rdi,rax
    0x2d7515c: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d75161: test   al,al
    0x2d75163: je     2d751ef
    0x2d75169: mov    rax,QWORD PTR [r12]
    0x2d7516d: mov    rdi,r12
    0x2d75170: mov    rsi,r14
    0x2d75173: mov    rdx,rbx
    0x2d75176: call   QWORD PTR [rax+0x50]
    0x2d75179: mov    r15,rax
    0x2d7517c: test   r15,r15
    0x2d7517f: je     2d751ef
    0x2d75181: mov    rdi,r15
    0x2d75184: call   1f1da40 <GameCore::WorldBuilder::ValueChangedEntry::GetChanged() const@plt>
    0x2d75189: mov    rdi,rax
    0x2d7518c: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d75191: test   al,al
    0x2d75193: je     2d751ef
    0x2d75195: mov    rdi,r15
    0x2d75198: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d7519d: mov    rdi,rax
    0x2d751a0: call   1edc780 <GameCore::WorldBuilder::ValueEntry::IsValid() const@plt>
    0x2d751a5: test   al,al
    0x2d751a7: je     2d751ef
    0x2d751a9: mov    rbx,rsp
    0x2d751ac: mov    rdi,rbx
    0x2d751af: call   1f2cb90 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d751b4: mov    rdi,r15
    0x2d751b7: call   1e69750 <GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const@plt>
    0x2d751bc: mov    rdi,rbx
    0x2d751bf: mov    rsi,rax
    0x2d751c2: call   1f5cef0 <GameCore::WorldBuilder::ValueEntry::Copy(GameCore::WorldBuilder::ValueEntry const&)@plt>
    0x2d751c7: mov    rax,QWORD PTR [r12]
    0x2d751cb: mov    rdx,rsp
    0x2d751ce: mov    rdi,r12
    0x2d751d1: mov    rsi,r14
    0x2d751d4: call   QWORD PTR [rax+0x58]
    0x2d751d7: mov    rdi,r15
    0x2d751da: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d751df: mov    rdi,rax
    0x2d751e2: call   1f79ca0 <GameCore::WorldBuilder::ValueEntry::Clear()@plt>
    0x2d751e7: mov    rdi,rsp
    0x2d751ea: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d751ef: add    rsp,0x28
    0x2d751f3: pop    rbx
    0x2d751f4: pop    r12
    0x2d751f6: pop    r14
    0x2d751f8: pop    r15
    0x2d751fa: ret
    0x2d751fb: mov    rbx,rax
    0x2d751fe: mov    rdi,rsp
    0x2d75201: call   1fb92d8 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d75206: mov    rdi,rbx
    0x2d75209: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d75140);
}

// XP2 pending 0x2d75210
void ValueChangeHandler::Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d75210: push   r15
    0x2d75212: push   r14
    0x2d75214: push   r12
    0x2d75216: push   rbx
    0x2d75217: push   rax
    0x2d75218: mov    r14,rdx
    0x2d7521b: mov    r15,rsi
    0x2d7521e: mov    rbx,rdi
    0x2d75221: mov    rax,QWORD PTR [rbx]
    0x2d75224: xor    edx,edx
    0x2d75226: call   QWORD PTR [rax]
    0x2d75228: test   al,al
    0x2d7522a: je     2d75287
    0x2d7522c: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d75231: mov    rdi,rax
    0x2d75234: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d75239: test   al,al
    0x2d7523b: je     2d7525d
    0x2d7523d: mov    rax,QWORD PTR [rbx]
    0x2d75240: mov    r12,QWORD PTR [rax+0x50]
    0x2d75244: mov    rdi,r14
    0x2d75247: call   1f90550 <GameCore::WorldBuilder::ValueEntry::GetName() const@plt>
    0x2d7524c: mov    rdi,rbx
    0x2d7524f: mov    rsi,r15
    0x2d75252: mov    rdx,rax
    0x2d75255: call   r12
    0x2d75258: mov    r12,rax
    0x2d7525b: jmp    2d75260
    0x2d7525d: xor    r12d,r12d
    0x2d75260: mov    rax,QWORD PTR [rbx]
    0x2d75263: mov    rdi,rbx
    0x2d75266: mov    rsi,r15
    0x2d75269: mov    rdx,r14
    0x2d7526c: call   QWORD PTR [rax+0x18]
    0x2d7526f: test   r12,r12
    0x2d75272: je     2d75287
    0x2d75274: mov    rdi,r12
    0x2d75277: call   1ef27b0 <GameCore::WorldBuilder::ValueChangedEntry::EditChanged()@plt>
    0x2d7527c: mov    rdi,rax
    0x2d7527f: mov    rsi,r14
    0x2d75282: call   1e3e2f0 <GameCore::WorldBuilder::ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d75287: add    rsp,0x8
    0x2d7528b: pop    rbx
    0x2d7528c: pop    r12
    0x2d7528e: pop    r14
    0x2d75290: pop    r15
    0x2d75292: ret
    */
    xp2::unimplemented(0x2d75210);
}

// XP2 pending 0x2d757a0
bool ValueChangeHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d757a0: mov    al,0x1
    0x2d757a2: ret
    */
    xp2::unimplemented(0x2d757a0);
}

// XP2 pending 0x2d757b0
bool ValueChangeHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry) {
    /* XP2 assembly
    0x2d757b0: mov    al,0x1
    0x2d757b2: ret
    */
    xp2::unimplemented(0x2d757b0);
}

} // namespace xp2::GameCore::WorldBuilder
