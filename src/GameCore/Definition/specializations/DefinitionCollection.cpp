// XP2 GameCore::Definition::DefinitionCollection
// Original specialization sites, retained for comparison with the shared template.

// GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::size() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22afbb0
// template std::uint32_t DefinitionCollection<Boost>::size() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2849970
// template std::uint32_t DefinitionCollection<Boost>::GetCount() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x206ba90
// template std::uint32_t DefinitionCollection<DiplomaticStateTransition>::GetCount() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::size() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x206fff0
// template std::uint32_t DefinitionCollection<DiplomaticStateTransition>::size() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::size() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22d6c00
// template std::uint32_t DefinitionCollection<GovernorPromotionModifier>::size() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::size() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22d7500
// template std::uint32_t DefinitionCollection<GovernorReplace>::size() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2b0d580
// template std::uint32_t DefinitionCollection<GovernorReplace>::GetCount() const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e4d0
// template const Improvement_ValidFeature* DefinitionCollection<Improvement_ValidFeature>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e150
// template const Improvement_ValidTerrain* DefinitionCollection<Improvement_ValidTerrain>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a133c0
// template const RandomEvent_Damage* DefinitionCollection<RandomEvent_Damage>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2974f70
// template const RandomEvent_Notification* DefinitionCollection<RandomEvent_Notification>::At(std::uint32_t) const;

#include "GameCore/Definition/specializations/DefinitionCollection.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22463d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22463d0: xorps  xmm0,xmm0
    0x22463d3: movups XMMWORD PTR [rdi],xmm0
    0x22463d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22463de: ret
    */
    xp2::unimplemented(0x22463d0);
}

// XP2 pending 0x224a070
DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x224a070: push   rbx
    0x224a071: mov    rbx,rdi
    0x224a074: call   1fa6480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::clear()@plt>
    0x224a079: mov    rdi,rbx
    0x224a07c: pop    rbx
    0x224a07d: jmp    1e30350 <std::__1::__vector_base<GameCore::Definition::Adjacency_YieldChange*, std::__1::allocator<GameCore::Definition::Adjacency_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x224a070);
}

// XP2 pending 0x2281f20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::begin() {
    /* XP2 assembly
    0x2281f20: mov    rax,QWORD PTR [rdi]
    0x2281f23: ret
    */
    xp2::unimplemented(0x2281f20);
}

// XP2 pending 0x2281f30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::end() {
    /* XP2 assembly
    0x2281f30: mov    rax,QWORD PTR [rdi+0x8]
    0x2281f34: ret
    */
    xp2::unimplemented(0x2281f30);
}

// XP2 pending 0x228fa40
const GameCore::Definition::Adjacency_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228fa40: push   rbp
    0x228fa41: push   r15
    0x228fa43: push   r14
    0x228fa45: push   rbx
    0x228fa46: push   rax
    0x228fa47: mov    r14d,esi
    0x228fa4a: mov    rbp,QWORD PTR [rdi]
    0x228fa4d: mov    r15,QWORD PTR [rdi+0x8]
    0x228fa51: cmp    rbp,r15
    0x228fa54: je     228fa7a
    0x228fa56: cs nop WORD PTR [rax+rax*1+0x0]
    0x228fa60: mov    rbx,QWORD PTR [rbp+0x0]
    0x228fa64: mov    rdi,rbx
    0x228fa67: call   1e38a10 <GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const@plt>
    0x228fa6c: cmp    eax,r14d
    0x228fa6f: je     228fa7c
    0x228fa71: add    rbp,0x8
    0x228fa75: cmp    r15,rbp
    0x228fa78: jne    228fa60
    0x228fa7a: xor    ebx,ebx
    0x228fa7c: mov    rax,rbx
    0x228fa7f: add    rsp,0x8
    0x228fa83: pop    rbx
    0x228fa84: pop    r14
    0x228fa86: pop    r15
    0x228fa88: pop    rbp
    0x228fa89: ret
    */
    xp2::unimplemented(0x228fa40);
}

// XP2 pending 0x229da40
void DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::clear() {
    /* XP2 assembly
    0x229da40: push   r15
    0x229da42: push   r14
    0x229da44: push   rbx
    0x229da45: mov    r14,rdi
    0x229da48: mov    rbx,QWORD PTR [r14]
    0x229da4b: mov    r15,QWORD PTR [r14+0x8]
    0x229da4f: cmp    rbx,r15
    0x229da52: je     229da77
    0x229da54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229da60: mov    rdi,QWORD PTR [rbx]
    0x229da63: test   rdi,rdi
    0x229da66: je     229da6e
    0x229da68: mov    rax,QWORD PTR [rdi]
    0x229da6b: call   QWORD PTR [rax+0x8]
    0x229da6e: add    rbx,0x8
    0x229da72: cmp    r15,rbx
    0x229da75: jne    229da60
    0x229da77: mov    rax,QWORD PTR [r14]
    0x229da7a: mov    QWORD PTR [r14+0x8],rax
    0x229da7e: pop    rbx
    0x229da7f: pop    r14
    0x229da81: pop    r15
    0x229da83: ret
    */
    xp2::unimplemented(0x229da40);
}

// XP2 pending 0x22a6800
void DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a6800: mov    esi,esi
    0x22a6802: jmp    1f2a510 <std::__1::vector<GameCore::Definition::Adjacency_YieldChange*, std::__1::allocator<GameCore::Definition::Adjacency_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22a6800);
}

// XP2 pending 0x22a6820
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::size() const {
    /* XP2 assembly
    0x22a6820: mov    rax,QWORD PTR [rdi+0x8]
    0x22a6824: sub    rax,QWORD PTR [rdi]
    0x22a6827: shr    rax,0x3
    0x22a682b: ret
    */
    xp2::unimplemented(0x22a6820);
}

// XP2 pending 0x22a6830
void DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">>::push_back(GameCore::Definition::Adjacency_YieldChange * value) {
    /* XP2 assembly
    0x22a6830: push   rax
    0x22a6831: mov    QWORD PTR [rsp],rsi
    0x22a6835: mov    rax,QWORD PTR [rdi+0x8]
    0x22a6839: cmp    rax,QWORD PTR [rdi+0x10]
    0x22a683d: jae    22a684d
    0x22a683f: mov    rcx,QWORD PTR [rsp]
    0x22a6843: mov    QWORD PTR [rax],rcx
    0x22a6846: add    QWORD PTR [rdi+0x8],0x8
    0x22a684b: pop    rax
    0x22a684c: ret
    0x22a684d: mov    rsi,rsp
    0x22a6850: call   1f1e3f0 <void std::__1::vector<GameCore::Definition::Adjacency_YieldChange*, std::__1::allocator<GameCore::Definition::Adjacency_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Adjacency_YieldChange*>(GameCore::Definition::Adjacency_YieldChange*&&)@plt>
    0x22a6855: pop    rax
    0x22a6856: ret
    */
    xp2::unimplemented(0x22a6830);
}

// XP2 pending 0x22463e0
DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22463e0: xorps  xmm0,xmm0
    0x22463e3: movups XMMWORD PTR [rdi],xmm0
    0x22463e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22463ee: ret
    */
    xp2::unimplemented(0x22463e0);
}

// XP2 pending 0x224a050
DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x224a050: push   rbx
    0x224a051: mov    rbx,rdi
    0x224a054: call   1e36250 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::clear()@plt>
    0x224a059: mov    rdi,rbx
    0x224a05c: pop    rbx
    0x224a05d: jmp    1e25a10 <std::__1::__vector_base<GameCore::Definition::Adjacent_AppealYieldChange*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x224a050);
}

// XP2 pending 0x2282220
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::begin() {
    /* XP2 assembly
    0x2282220: mov    rax,QWORD PTR [rdi]
    0x2282223: ret
    */
    xp2::unimplemented(0x2282220);
}

// XP2 pending 0x2282230
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::end() {
    /* XP2 assembly
    0x2282230: mov    rax,QWORD PTR [rdi+0x8]
    0x2282234: ret
    */
    xp2::unimplemented(0x2282230);
}

// XP2 pending 0x228d210
const GameCore::Definition::Adjacent_AppealYieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228d210: push   rbp
    0x228d211: push   r15
    0x228d213: push   r14
    0x228d215: push   rbx
    0x228d216: push   rax
    0x228d217: mov    r14d,esi
    0x228d21a: mov    rbp,QWORD PTR [rdi]
    0x228d21d: mov    r15,QWORD PTR [rdi+0x8]
    0x228d221: cmp    rbp,r15
    0x228d224: je     228d24a
    0x228d226: cs nop WORD PTR [rax+rax*1+0x0]
    0x228d230: mov    rbx,QWORD PTR [rbp+0x0]
    0x228d234: mov    rdi,rbx
    0x228d237: call   1e957b0 <GameCore::Definition::Adjacent_AppealYieldChange::GetDatabaseRowId() const@plt>
    0x228d23c: cmp    eax,r14d
    0x228d23f: je     228d24c
    0x228d241: add    rbp,0x8
    0x228d245: cmp    r15,rbp
    0x228d248: jne    228d230
    0x228d24a: xor    ebx,ebx
    0x228d24c: mov    rax,rbx
    0x228d24f: add    rsp,0x8
    0x228d253: pop    rbx
    0x228d254: pop    r14
    0x228d256: pop    r15
    0x228d258: pop    rbp
    0x228d259: ret
    */
    xp2::unimplemented(0x228d210);
}

// XP2 pending 0x229dab0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::clear() {
    /* XP2 assembly
    0x229dab0: push   r15
    0x229dab2: push   r14
    0x229dab4: push   rbx
    0x229dab5: mov    r14,rdi
    0x229dab8: mov    rbx,QWORD PTR [r14]
    0x229dabb: mov    r15,QWORD PTR [r14+0x8]
    0x229dabf: cmp    rbx,r15
    0x229dac2: je     229dae7
    0x229dac4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dad0: mov    rdi,QWORD PTR [rbx]
    0x229dad3: test   rdi,rdi
    0x229dad6: je     229dade
    0x229dad8: mov    rax,QWORD PTR [rdi]
    0x229dadb: call   QWORD PTR [rax+0x8]
    0x229dade: add    rbx,0x8
    0x229dae2: cmp    r15,rbx
    0x229dae5: jne    229dad0
    0x229dae7: mov    rax,QWORD PTR [r14]
    0x229daea: mov    QWORD PTR [r14+0x8],rax
    0x229daee: pop    rbx
    0x229daef: pop    r14
    0x229daf1: pop    r15
    0x229daf3: ret
    */
    xp2::unimplemented(0x229dab0);
}

// XP2 pending 0x22a6b00
void DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a6b00: mov    esi,esi
    0x22a6b02: jmp    1ee5e80 <std::__1::vector<GameCore::Definition::Adjacent_AppealYieldChange*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22a6b00);
}

// XP2 pending 0x22a6b20
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::size() const {
    /* XP2 assembly
    0x22a6b20: mov    rax,QWORD PTR [rdi+0x8]
    0x22a6b24: sub    rax,QWORD PTR [rdi]
    0x22a6b27: shr    rax,0x3
    0x22a6b2b: ret
    */
    xp2::unimplemented(0x22a6b20);
}

// XP2 pending 0x22a6b30
void DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::push_back(GameCore::Definition::Adjacent_AppealYieldChange * value) {
    /* XP2 assembly
    0x22a6b30: push   rax
    0x22a6b31: mov    QWORD PTR [rsp],rsi
    0x22a6b35: mov    rax,QWORD PTR [rdi+0x8]
    0x22a6b39: cmp    rax,QWORD PTR [rdi+0x10]
    0x22a6b3d: jae    22a6b4d
    0x22a6b3f: mov    rcx,QWORD PTR [rsp]
    0x22a6b43: mov    QWORD PTR [rax],rcx
    0x22a6b46: add    QWORD PTR [rdi+0x8],0x8
    0x22a6b4b: pop    rax
    0x22a6b4c: ret
    0x22a6b4d: mov    rsi,rsp
    0x22a6b50: call   1f81e50 <void std::__1::vector<GameCore::Definition::Adjacent_AppealYieldChange*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Adjacent_AppealYieldChange*>(GameCore::Definition::Adjacent_AppealYieldChange*&&)@plt>
    0x22a6b55: pop    rax
    0x22a6b56: ret
    */
    xp2::unimplemented(0x22a6b30);
}

// XP2 pending 0x2246400
DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246400: xorps  xmm0,xmm0
    0x2246403: movups XMMWORD PTR [rdi],xmm0
    0x2246406: mov    QWORD PTR [rdi+0x10],0x0
    0x224640e: ret
    */
    xp2::unimplemented(0x2246400);
}

// XP2 pending 0x224a010
DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::~DefinitionCollection() {
    /* XP2 assembly
    0x224a010: push   rbx
    0x224a011: mov    rbx,rdi
    0x224a014: call   1eab410 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::clear()@plt>
    0x224a019: mov    rdi,rbx
    0x224a01c: pop    rbx
    0x224a01d: jmp    1f96aa0 <std::__1::__vector_base<GameCore::Definition::AgendaPreferredLeader*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x224a010);
}

// XP2 pending 0x2282cf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::begin() {
    /* XP2 assembly
    0x2282cf0: mov    rax,QWORD PTR [rdi]
    0x2282cf3: ret
    */
    xp2::unimplemented(0x2282cf0);
}

// XP2 pending 0x2282d00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::end() {
    /* XP2 assembly
    0x2282d00: mov    rax,QWORD PTR [rdi+0x8]
    0x2282d04: ret
    */
    xp2::unimplemented(0x2282d00);
}

// XP2 pending 0x2299410
const GameCore::Definition::AgendaPreferredLeader * DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2299410: push   rbp
    0x2299411: push   r15
    0x2299413: push   r14
    0x2299415: push   rbx
    0x2299416: push   rax
    0x2299417: mov    r14d,esi
    0x229941a: mov    rbp,QWORD PTR [rdi]
    0x229941d: mov    r15,QWORD PTR [rdi+0x8]
    0x2299421: cmp    rbp,r15
    0x2299424: je     229944a
    0x2299426: cs nop WORD PTR [rax+rax*1+0x0]
    0x2299430: mov    rbx,QWORD PTR [rbp+0x0]
    0x2299434: mov    rdi,rbx
    0x2299437: call   1faaf00 <GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const@plt>
    0x229943c: cmp    eax,r14d
    0x229943f: je     229944c
    0x2299441: add    rbp,0x8
    0x2299445: cmp    r15,rbp
    0x2299448: jne    2299430
    0x229944a: xor    ebx,ebx
    0x229944c: mov    rax,rbx
    0x229944f: add    rsp,0x8
    0x2299453: pop    rbx
    0x2299454: pop    r14
    0x2299456: pop    r15
    0x2299458: pop    rbp
    0x2299459: ret
    */
    xp2::unimplemented(0x2299410);
}

// XP2 pending 0x229db90
void DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::clear() {
    /* XP2 assembly
    0x229db90: push   r15
    0x229db92: push   r14
    0x229db94: push   rbx
    0x229db95: mov    r14,rdi
    0x229db98: mov    rbx,QWORD PTR [r14]
    0x229db9b: mov    r15,QWORD PTR [r14+0x8]
    0x229db9f: cmp    rbx,r15
    0x229dba2: je     229dbc7
    0x229dba4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dbb0: mov    rdi,QWORD PTR [rbx]
    0x229dbb3: test   rdi,rdi
    0x229dbb6: je     229dbbe
    0x229dbb8: mov    rax,QWORD PTR [rdi]
    0x229dbbb: call   QWORD PTR [rax+0x8]
    0x229dbbe: add    rbx,0x8
    0x229dbc2: cmp    r15,rbx
    0x229dbc5: jne    229dbb0
    0x229dbc7: mov    rax,QWORD PTR [r14]
    0x229dbca: mov    QWORD PTR [r14+0x8],rax
    0x229dbce: pop    rbx
    0x229dbcf: pop    r14
    0x229dbd1: pop    r15
    0x229dbd3: ret
    */
    xp2::unimplemented(0x229db90);
}

// XP2 pending 0x22a7610
void DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a7610: mov    esi,esi
    0x22a7612: jmp    1e04880 <std::__1::vector<GameCore::Definition::AgendaPreferredLeader*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22a7610);
}

// XP2 pending 0x22a7630
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::size() const {
    /* XP2 assembly
    0x22a7630: mov    rax,QWORD PTR [rdi+0x8]
    0x22a7634: sub    rax,QWORD PTR [rdi]
    0x22a7637: shr    rax,0x3
    0x22a763b: ret
    */
    xp2::unimplemented(0x22a7630);
}

// XP2 pending 0x22a7640
void DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::push_back(GameCore::Definition::AgendaPreferredLeader * value) {
    /* XP2 assembly
    0x22a7640: push   rax
    0x22a7641: mov    QWORD PTR [rsp],rsi
    0x22a7645: mov    rax,QWORD PTR [rdi+0x8]
    0x22a7649: cmp    rax,QWORD PTR [rdi+0x10]
    0x22a764d: jae    22a765d
    0x22a764f: mov    rcx,QWORD PTR [rsp]
    0x22a7653: mov    QWORD PTR [rax],rcx
    0x22a7656: add    QWORD PTR [rdi+0x8],0x8
    0x22a765b: pop    rax
    0x22a765c: ret
    0x22a765d: mov    rsi,rsp
    0x22a7660: call   1e05b90 <void std::__1::vector<GameCore::Definition::AgendaPreferredLeader*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader*> >::__emplace_back_slow_path<GameCore::Definition::AgendaPreferredLeader*>(GameCore::Definition::AgendaPreferredLeader*&&)@plt>
    0x22a7665: pop    rax
    0x22a7666: ret
    */
    xp2::unimplemented(0x22a7640);
}

// XP2 pending 0x2246420
DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246420: xorps  xmm0,xmm0
    0x2246423: movups XMMWORD PTR [rdi],xmm0
    0x2246426: mov    QWORD PTR [rdi+0x10],0x0
    0x224642e: ret
    */
    xp2::unimplemented(0x2246420);
}

// XP2 pending 0x2249fd0
DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249fd0: push   rbx
    0x2249fd1: mov    rbx,rdi
    0x2249fd4: call   1e8a9a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::clear()@plt>
    0x2249fd9: mov    rdi,rbx
    0x2249fdc: pop    rbx
    0x2249fdd: jmp    1ec2ff0 <std::__1::__vector_base<GameCore::Definition::AgendaTrait*, std::__1::allocator<GameCore::Definition::AgendaTrait*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249fd0);
}

// XP2 pending 0x229dc70
void DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::clear() {
    /* XP2 assembly
    0x229dc70: push   r15
    0x229dc72: push   r14
    0x229dc74: push   rbx
    0x229dc75: mov    r14,rdi
    0x229dc78: mov    rbx,QWORD PTR [r14]
    0x229dc7b: mov    r15,QWORD PTR [r14+0x8]
    0x229dc7f: cmp    rbx,r15
    0x229dc82: je     229dca7
    0x229dc84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dc90: mov    rdi,QWORD PTR [rbx]
    0x229dc93: test   rdi,rdi
    0x229dc96: je     229dc9e
    0x229dc98: mov    rax,QWORD PTR [rdi]
    0x229dc9b: call   QWORD PTR [rax+0x8]
    0x229dc9e: add    rbx,0x8
    0x229dca2: cmp    r15,rbx
    0x229dca5: jne    229dc90
    0x229dca7: mov    rax,QWORD PTR [r14]
    0x229dcaa: mov    QWORD PTR [r14+0x8],rax
    0x229dcae: pop    rbx
    0x229dcaf: pop    r14
    0x229dcb1: pop    r15
    0x229dcb3: ret
    */
    xp2::unimplemented(0x229dc70);
}

// XP2 pending 0x22a8140
void DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a8140: mov    esi,esi
    0x22a8142: jmp    1e04340 <std::__1::vector<GameCore::Definition::AgendaTrait*, std::__1::allocator<GameCore::Definition::AgendaTrait*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22a8140);
}

// XP2 pending 0x22a8160
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::size() const {
    /* XP2 assembly
    0x22a8160: mov    rax,QWORD PTR [rdi+0x8]
    0x22a8164: sub    rax,QWORD PTR [rdi]
    0x22a8167: shr    rax,0x3
    0x22a816b: ret
    */
    xp2::unimplemented(0x22a8160);
}

// XP2 pending 0x22a8170
void DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::push_back(GameCore::Definition::AgendaTrait * value) {
    /* XP2 assembly
    0x22a8170: push   rax
    0x22a8171: mov    QWORD PTR [rsp],rsi
    0x22a8175: mov    rax,QWORD PTR [rdi+0x8]
    0x22a8179: cmp    rax,QWORD PTR [rdi+0x10]
    0x22a817d: jae    22a818d
    0x22a817f: mov    rcx,QWORD PTR [rsp]
    0x22a8183: mov    QWORD PTR [rax],rcx
    0x22a8186: add    QWORD PTR [rdi+0x8],0x8
    0x22a818b: pop    rax
    0x22a818c: ret
    0x22a818d: mov    rsi,rsp
    0x22a8190: call   1eb3930 <void std::__1::vector<GameCore::Definition::AgendaTrait*, std::__1::allocator<GameCore::Definition::AgendaTrait*> >::__emplace_back_slow_path<GameCore::Definition::AgendaTrait*>(GameCore::Definition::AgendaTrait*&&)@plt>
    0x22a8195: pop    rax
    0x22a8196: ret
    */
    xp2::unimplemented(0x22a8170);
}

// XP2 pending 0x231aa20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::begin() {
    /* XP2 assembly
    0x231aa20: mov    rax,QWORD PTR [rdi]
    0x231aa23: ret
    */
    xp2::unimplemented(0x231aa20);
}

// XP2 pending 0x231aa30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">>::end() {
    /* XP2 assembly
    0x231aa30: mov    rax,QWORD PTR [rdi+0x8]
    0x231aa34: ret
    */
    xp2::unimplemented(0x231aa30);
}

// XP2 pending 0x210abd0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::GetCount() const {
    /* XP2 assembly
    0x210abd0: jmp    1e64970 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::size() const@plt>
    */
    xp2::unimplemented(0x210abd0);
}

// XP2 pending 0x210abe0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::size() const {
    /* XP2 assembly
    0x210abe0: mov    rax,QWORD PTR [rdi+0x8]
    0x210abe4: sub    rax,QWORD PTR [rdi]
    0x210abe7: shr    rax,0x3
    0x210abeb: ret
    */
    xp2::unimplemented(0x210abe0);
}

// XP2 pending 0x210ad00
const GameCore::Definition::AiBuildSpecialization * DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210ad00: push   rbp
    0x210ad01: push   r15
    0x210ad03: push   r14
    0x210ad05: push   rbx
    0x210ad06: push   rax
    0x210ad07: mov    r14d,esi
    0x210ad0a: mov    rbp,QWORD PTR [rdi]
    0x210ad0d: mov    r15,QWORD PTR [rdi+0x8]
    0x210ad11: cmp    rbp,r15
    0x210ad14: je     210ad3a
    0x210ad16: cs nop WORD PTR [rax+rax*1+0x0]
    0x210ad20: mov    rbx,QWORD PTR [rbp+0x0]
    0x210ad24: mov    rdi,rbx
    0x210ad27: call   1e86110 <GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const@plt>
    0x210ad2c: cmp    eax,r14d
    0x210ad2f: je     210ad3c
    0x210ad31: add    rbp,0x8
    0x210ad35: cmp    r15,rbp
    0x210ad38: jne    210ad20
    0x210ad3a: xor    ebx,ebx
    0x210ad3c: mov    rax,rbx
    0x210ad3f: add    rsp,0x8
    0x210ad43: pop    rbx
    0x210ad44: pop    r14
    0x210ad46: pop    r15
    0x210ad48: pop    rbp
    0x210ad49: ret
    */
    xp2::unimplemented(0x210ad00);
}

// XP2 pending 0x2246430
DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246430: xorps  xmm0,xmm0
    0x2246433: movups XMMWORD PTR [rdi],xmm0
    0x2246436: mov    QWORD PTR [rdi+0x10],0x0
    0x224643e: ret
    */
    xp2::unimplemented(0x2246430);
}

// XP2 pending 0x2249fb0
DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249fb0: push   rbx
    0x2249fb1: mov    rbx,rdi
    0x2249fb4: call   1e56b60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::clear()@plt>
    0x2249fb9: mov    rdi,rbx
    0x2249fbc: pop    rbx
    0x2249fbd: jmp    1ea4840 <std::__1::__vector_base<GameCore::Definition::AiBuildSpecialization*, std::__1::allocator<GameCore::Definition::AiBuildSpecialization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249fb0);
}

// XP2 pending 0x2282e40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::begin() {
    /* XP2 assembly
    0x2282e40: mov    rax,QWORD PTR [rdi]
    0x2282e43: ret
    */
    xp2::unimplemented(0x2282e40);
}

// XP2 pending 0x2282e50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::end() {
    /* XP2 assembly
    0x2282e50: mov    rax,QWORD PTR [rdi+0x8]
    0x2282e54: ret
    */
    xp2::unimplemented(0x2282e50);
}

// XP2 pending 0x229dce0
void DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::clear() {
    /* XP2 assembly
    0x229dce0: push   r15
    0x229dce2: push   r14
    0x229dce4: push   rbx
    0x229dce5: mov    r14,rdi
    0x229dce8: mov    rbx,QWORD PTR [r14]
    0x229dceb: mov    r15,QWORD PTR [r14+0x8]
    0x229dcef: cmp    rbx,r15
    0x229dcf2: je     229dd17
    0x229dcf4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dd00: mov    rdi,QWORD PTR [rbx]
    0x229dd03: test   rdi,rdi
    0x229dd06: je     229dd0e
    0x229dd08: mov    rax,QWORD PTR [rdi]
    0x229dd0b: call   QWORD PTR [rax+0x8]
    0x229dd0e: add    rbx,0x8
    0x229dd12: cmp    r15,rbx
    0x229dd15: jne    229dd00
    0x229dd17: mov    rax,QWORD PTR [r14]
    0x229dd1a: mov    QWORD PTR [r14+0x8],rax
    0x229dd1e: pop    rbx
    0x229dd1f: pop    r14
    0x229dd21: pop    r15
    0x229dd23: ret
    */
    xp2::unimplemented(0x229dce0);
}

// XP2 pending 0x22a8440
void DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a8440: mov    esi,esi
    0x22a8442: jmp    1f358b0 <std::__1::vector<GameCore::Definition::AiBuildSpecialization*, std::__1::allocator<GameCore::Definition::AiBuildSpecialization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22a8440);
}

// XP2 pending 0x22a8460
void DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">>::push_back(GameCore::Definition::AiBuildSpecialization * value) {
    /* XP2 assembly
    0x22a8460: push   rax
    0x22a8461: mov    QWORD PTR [rsp],rsi
    0x22a8465: mov    rax,QWORD PTR [rdi+0x8]
    0x22a8469: cmp    rax,QWORD PTR [rdi+0x10]
    0x22a846d: jae    22a847d
    0x22a846f: mov    rcx,QWORD PTR [rsp]
    0x22a8473: mov    QWORD PTR [rax],rcx
    0x22a8476: add    QWORD PTR [rdi+0x8],0x8
    0x22a847b: pop    rax
    0x22a847c: ret
    0x22a847d: mov    rsi,rsp
    0x22a8480: call   1f97440 <void std::__1::vector<GameCore::Definition::AiBuildSpecialization*, std::__1::allocator<GameCore::Definition::AiBuildSpecialization*> >::__emplace_back_slow_path<GameCore::Definition::AiBuildSpecialization*>(GameCore::Definition::AiBuildSpecialization*&&)@plt>
    0x22a8485: pop    rax
    0x22a8486: ret
    */
    xp2::unimplemented(0x22a8460);
}

// XP2 pending 0x21dd5e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::begin() const {
    /* XP2 assembly
    0x21dd5e0: mov    rax,QWORD PTR [rdi]
    0x21dd5e3: ret
    */
    xp2::unimplemented(0x21dd5e0);
}

// XP2 pending 0x21dd5f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::end() const {
    /* XP2 assembly
    0x21dd5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd5f4: ret
    */
    xp2::unimplemented(0x21dd5f0);
}

// XP2 pending 0x2246450
DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246450: xorps  xmm0,xmm0
    0x2246453: movups XMMWORD PTR [rdi],xmm0
    0x2246456: mov    QWORD PTR [rdi+0x10],0x0
    0x224645e: ret
    */
    xp2::unimplemented(0x2246450);
}

// XP2 pending 0x2249f70
DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249f70: push   rbx
    0x2249f71: mov    rbx,rdi
    0x2249f74: call   1f1f990 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::clear()@plt>
    0x2249f79: mov    rdi,rbx
    0x2249f7c: pop    rbx
    0x2249f7d: jmp    1e65950 <std::__1::__vector_base<GameCore::Definition::AiList*, std::__1::allocator<GameCore::Definition::AiList*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249f70);
}

// XP2 pending 0x2282ec0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::begin() {
    /* XP2 assembly
    0x2282ec0: mov    rax,QWORD PTR [rdi]
    0x2282ec3: ret
    */
    xp2::unimplemented(0x2282ec0);
}

// XP2 pending 0x2282ed0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::end() {
    /* XP2 assembly
    0x2282ed0: mov    rax,QWORD PTR [rdi+0x8]
    0x2282ed4: ret
    */
    xp2::unimplemented(0x2282ed0);
}

// XP2 pending 0x229ddc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::clear() {
    /* XP2 assembly
    0x229ddc0: push   r15
    0x229ddc2: push   r14
    0x229ddc4: push   rbx
    0x229ddc5: mov    r14,rdi
    0x229ddc8: mov    rbx,QWORD PTR [r14]
    0x229ddcb: mov    r15,QWORD PTR [r14+0x8]
    0x229ddcf: cmp    rbx,r15
    0x229ddd2: je     229ddf7
    0x229ddd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dde0: mov    rdi,QWORD PTR [rbx]
    0x229dde3: test   rdi,rdi
    0x229dde6: je     229ddee
    0x229dde8: mov    rax,QWORD PTR [rdi]
    0x229ddeb: call   QWORD PTR [rax+0x8]
    0x229ddee: add    rbx,0x8
    0x229ddf2: cmp    r15,rbx
    0x229ddf5: jne    229dde0
    0x229ddf7: mov    rax,QWORD PTR [r14]
    0x229ddfa: mov    QWORD PTR [r14+0x8],rax
    0x229ddfe: pop    rbx
    0x229ddff: pop    r14
    0x229de01: pop    r15
    0x229de03: ret
    */
    xp2::unimplemented(0x229ddc0);
}

// XP2 pending 0x22a8f50
void DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a8f50: mov    esi,esi
    0x22a8f52: jmp    1ef44a0 <std::__1::vector<GameCore::Definition::AiList*, std::__1::allocator<GameCore::Definition::AiList*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22a8f50);
}

// XP2 pending 0x22a8f70
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::size() const {
    /* XP2 assembly
    0x22a8f70: mov    rax,QWORD PTR [rdi+0x8]
    0x22a8f74: sub    rax,QWORD PTR [rdi]
    0x22a8f77: shr    rax,0x3
    0x22a8f7b: ret
    */
    xp2::unimplemented(0x22a8f70);
}

// XP2 pending 0x22a8f80
void DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">>::push_back(GameCore::Definition::AiList * value) {
    /* XP2 assembly
    0x22a8f80: push   rax
    0x22a8f81: mov    QWORD PTR [rsp],rsi
    0x22a8f85: mov    rax,QWORD PTR [rdi+0x8]
    0x22a8f89: cmp    rax,QWORD PTR [rdi+0x10]
    0x22a8f8d: jae    22a8f9d
    0x22a8f8f: mov    rcx,QWORD PTR [rsp]
    0x22a8f93: mov    QWORD PTR [rax],rcx
    0x22a8f96: add    QWORD PTR [rdi+0x8],0x8
    0x22a8f9b: pop    rax
    0x22a8f9c: ret
    0x22a8f9d: mov    rsi,rsp
    0x22a8fa0: call   1ed2f20 <void std::__1::vector<GameCore::Definition::AiList*, std::__1::allocator<GameCore::Definition::AiList*> >::__emplace_back_slow_path<GameCore::Definition::AiList*>(GameCore::Definition::AiList*&&)@plt>
    0x22a8fa5: pop    rax
    0x22a8fa6: ret
    */
    xp2::unimplemented(0x22a8f80);
}

// XP2 pending 0x2246490
DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246490: xorps  xmm0,xmm0
    0x2246493: movups XMMWORD PTR [rdi],xmm0
    0x2246496: mov    QWORD PTR [rdi+0x10],0x0
    0x224649e: ret
    */
    xp2::unimplemented(0x2246490);
}

// XP2 pending 0x2249ef0
DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249ef0: push   rbx
    0x2249ef1: mov    rbx,rdi
    0x2249ef4: call   1ec0330 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::clear()@plt>
    0x2249ef9: mov    rdi,rbx
    0x2249efc: pop    rbx
    0x2249efd: jmp    1fb7670 <std::__1::__vector_base<GameCore::Definition::AllianceEffect*, std::__1::allocator<GameCore::Definition::AllianceEffect*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249ef0);
}

// XP2 pending 0x229df80
void DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::clear() {
    /* XP2 assembly
    0x229df80: push   r15
    0x229df82: push   r14
    0x229df84: push   rbx
    0x229df85: mov    r14,rdi
    0x229df88: mov    rbx,QWORD PTR [r14]
    0x229df8b: mov    r15,QWORD PTR [r14+0x8]
    0x229df8f: cmp    rbx,r15
    0x229df92: je     229dfb7
    0x229df94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dfa0: mov    rdi,QWORD PTR [rbx]
    0x229dfa3: test   rdi,rdi
    0x229dfa6: je     229dfae
    0x229dfa8: mov    rax,QWORD PTR [rdi]
    0x229dfab: call   QWORD PTR [rax+0x8]
    0x229dfae: add    rbx,0x8
    0x229dfb2: cmp    r15,rbx
    0x229dfb5: jne    229dfa0
    0x229dfb7: mov    rax,QWORD PTR [r14]
    0x229dfba: mov    QWORD PTR [r14+0x8],rax
    0x229dfbe: pop    rbx
    0x229dfbf: pop    r14
    0x229dfc1: pop    r15
    0x229dfc3: ret
    */
    xp2::unimplemented(0x229df80);
}

// XP2 pending 0x22aaa80
void DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22aaa80: mov    esi,esi
    0x22aaa82: jmp    1dff1c0 <std::__1::vector<GameCore::Definition::AllianceEffect*, std::__1::allocator<GameCore::Definition::AllianceEffect*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22aaa80);
}

// XP2 pending 0x22aaaa0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::size() const {
    /* XP2 assembly
    0x22aaaa0: mov    rax,QWORD PTR [rdi+0x8]
    0x22aaaa4: sub    rax,QWORD PTR [rdi]
    0x22aaaa7: shr    rax,0x3
    0x22aaaab: ret
    */
    xp2::unimplemented(0x22aaaa0);
}

// XP2 pending 0x22aaab0
void DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::push_back(GameCore::Definition::AllianceEffect * value) {
    /* XP2 assembly
    0x22aaab0: push   rax
    0x22aaab1: mov    QWORD PTR [rsp],rsi
    0x22aaab5: mov    rax,QWORD PTR [rdi+0x8]
    0x22aaab9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22aaabd: jae    22aaacd
    0x22aaabf: mov    rcx,QWORD PTR [rsp]
    0x22aaac3: mov    QWORD PTR [rax],rcx
    0x22aaac6: add    QWORD PTR [rdi+0x8],0x8
    0x22aaacb: pop    rax
    0x22aaacc: ret
    0x22aaacd: mov    rsi,rsp
    0x22aaad0: call   1f40390 <void std::__1::vector<GameCore::Definition::AllianceEffect*, std::__1::allocator<GameCore::Definition::AllianceEffect*> >::__emplace_back_slow_path<GameCore::Definition::AllianceEffect*>(GameCore::Definition::AllianceEffect*&&)@plt>
    0x22aaad5: pop    rax
    0x22aaad6: ret
    */
    xp2::unimplemented(0x22aaab0);
}

// XP2 pending 0x231ac00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::begin() {
    /* XP2 assembly
    0x231ac00: mov    rax,QWORD PTR [rdi]
    0x231ac03: ret
    */
    xp2::unimplemented(0x231ac00);
}

// XP2 pending 0x231ac10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">>::end() {
    /* XP2 assembly
    0x231ac10: mov    rax,QWORD PTR [rdi+0x8]
    0x231ac14: ret
    */
    xp2::unimplemented(0x231ac10);
}

// XP2 pending 0x22464b0
DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22464b0: xorps  xmm0,xmm0
    0x22464b3: movups XMMWORD PTR [rdi],xmm0
    0x22464b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22464be: ret
    */
    xp2::unimplemented(0x22464b0);
}

// XP2 pending 0x2249eb0
DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249eb0: push   rbx
    0x2249eb1: mov    rbx,rdi
    0x2249eb4: call   1e25f90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::clear()@plt>
    0x2249eb9: mov    rdi,rbx
    0x2249ebc: pop    rbx
    0x2249ebd: jmp    1e2bbf0 <std::__1::__vector_base<GameCore::Definition::AppealHousingChange*, std::__1::allocator<GameCore::Definition::AppealHousingChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249eb0);
}

// XP2 pending 0x228d900
const GameCore::Definition::AppealHousingChange * DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228d900: push   rbp
    0x228d901: push   r15
    0x228d903: push   r14
    0x228d905: push   rbx
    0x228d906: push   rax
    0x228d907: mov    r14d,esi
    0x228d90a: mov    rbp,QWORD PTR [rdi]
    0x228d90d: mov    r15,QWORD PTR [rdi+0x8]
    0x228d911: cmp    rbp,r15
    0x228d914: je     228d93a
    0x228d916: cs nop WORD PTR [rax+rax*1+0x0]
    0x228d920: mov    rbx,QWORD PTR [rbp+0x0]
    0x228d924: mov    rdi,rbx
    0x228d927: call   1f2af30 <GameCore::Definition::AppealHousingChange::GetDatabaseRowId() const@plt>
    0x228d92c: cmp    eax,r14d
    0x228d92f: je     228d93c
    0x228d931: add    rbp,0x8
    0x228d935: cmp    r15,rbp
    0x228d938: jne    228d920
    0x228d93a: xor    ebx,ebx
    0x228d93c: mov    rax,rbx
    0x228d93f: add    rsp,0x8
    0x228d943: pop    rbx
    0x228d944: pop    r14
    0x228d946: pop    r15
    0x228d948: pop    rbp
    0x228d949: ret
    */
    xp2::unimplemented(0x228d900);
}

// XP2 pending 0x229e060
void DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::clear() {
    /* XP2 assembly
    0x229e060: push   r15
    0x229e062: push   r14
    0x229e064: push   rbx
    0x229e065: mov    r14,rdi
    0x229e068: mov    rbx,QWORD PTR [r14]
    0x229e06b: mov    r15,QWORD PTR [r14+0x8]
    0x229e06f: cmp    rbx,r15
    0x229e072: je     229e097
    0x229e074: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e080: mov    rdi,QWORD PTR [rbx]
    0x229e083: test   rdi,rdi
    0x229e086: je     229e08e
    0x229e088: mov    rax,QWORD PTR [rdi]
    0x229e08b: call   QWORD PTR [rax+0x8]
    0x229e08e: add    rbx,0x8
    0x229e092: cmp    r15,rbx
    0x229e095: jne    229e080
    0x229e097: mov    rax,QWORD PTR [r14]
    0x229e09a: mov    QWORD PTR [r14+0x8],rax
    0x229e09e: pop    rbx
    0x229e09f: pop    r14
    0x229e0a1: pop    r15
    0x229e0a3: ret
    */
    xp2::unimplemented(0x229e060);
}

// XP2 pending 0x22ab590
void DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ab590: mov    esi,esi
    0x22ab592: jmp    1efef60 <std::__1::vector<GameCore::Definition::AppealHousingChange*, std::__1::allocator<GameCore::Definition::AppealHousingChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ab590);
}

// XP2 pending 0x22ab5b0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::size() const {
    /* XP2 assembly
    0x22ab5b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ab5b4: sub    rax,QWORD PTR [rdi]
    0x22ab5b7: shr    rax,0x3
    0x22ab5bb: ret
    */
    xp2::unimplemented(0x22ab5b0);
}

// XP2 pending 0x22ab5c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::push_back(GameCore::Definition::AppealHousingChange * value) {
    /* XP2 assembly
    0x22ab5c0: push   rax
    0x22ab5c1: mov    QWORD PTR [rsp],rsi
    0x22ab5c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22ab5c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ab5cd: jae    22ab5dd
    0x22ab5cf: mov    rcx,QWORD PTR [rsp]
    0x22ab5d3: mov    QWORD PTR [rax],rcx
    0x22ab5d6: add    QWORD PTR [rdi+0x8],0x8
    0x22ab5db: pop    rax
    0x22ab5dc: ret
    0x22ab5dd: mov    rsi,rsp
    0x22ab5e0: call   1eabb40 <void std::__1::vector<GameCore::Definition::AppealHousingChange*, std::__1::allocator<GameCore::Definition::AppealHousingChange*> >::__emplace_back_slow_path<GameCore::Definition::AppealHousingChange*>(GameCore::Definition::AppealHousingChange*&&)@plt>
    0x22ab5e5: pop    rax
    0x22ab5e6: ret
    */
    xp2::unimplemented(0x22ab5c0);
}

// XP2 pending 0x231ac90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::begin() {
    /* XP2 assembly
    0x231ac90: mov    rax,QWORD PTR [rdi]
    0x231ac93: ret
    */
    xp2::unimplemented(0x231ac90);
}

// XP2 pending 0x231aca0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::end() {
    /* XP2 assembly
    0x231aca0: mov    rax,QWORD PTR [rdi+0x8]
    0x231aca4: ret
    */
    xp2::unimplemented(0x231aca0);
}

// XP2 pending 0x2246520
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246520: xorps  xmm0,xmm0
    0x2246523: movups XMMWORD PTR [rdi],xmm0
    0x2246526: mov    QWORD PTR [rdi+0x10],0x0
    0x224652e: ret
    */
    xp2::unimplemented(0x2246520);
}

// XP2 pending 0x2249dd0
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249dd0: push   rbx
    0x2249dd1: mov    rbx,rdi
    0x2249dd4: call   1e2d640 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::clear()@plt>
    0x2249dd9: mov    rdi,rbx
    0x2249ddc: pop    rbx
    0x2249ddd: jmp    1e8ee00 <std::__1::__vector_base<GameCore::Definition::BarbarianTribeForce*, std::__1::allocator<GameCore::Definition::BarbarianTribeForce*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249dd0);
}

// XP2 pending 0x229e370
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::clear() {
    /* XP2 assembly
    0x229e370: push   r15
    0x229e372: push   r14
    0x229e374: push   rbx
    0x229e375: mov    r14,rdi
    0x229e378: mov    rbx,QWORD PTR [r14]
    0x229e37b: mov    r15,QWORD PTR [r14+0x8]
    0x229e37f: cmp    rbx,r15
    0x229e382: je     229e3a7
    0x229e384: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e390: mov    rdi,QWORD PTR [rbx]
    0x229e393: test   rdi,rdi
    0x229e396: je     229e39e
    0x229e398: mov    rax,QWORD PTR [rdi]
    0x229e39b: call   QWORD PTR [rax+0x8]
    0x229e39e: add    rbx,0x8
    0x229e3a2: cmp    r15,rbx
    0x229e3a5: jne    229e390
    0x229e3a7: mov    rax,QWORD PTR [r14]
    0x229e3aa: mov    QWORD PTR [r14+0x8],rax
    0x229e3ae: pop    rbx
    0x229e3af: pop    r14
    0x229e3b1: pop    r15
    0x229e3b3: ret
    */
    xp2::unimplemented(0x229e370);
}

// XP2 pending 0x22ada20
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ada20: mov    esi,esi
    0x22ada22: jmp    1e9daf0 <std::__1::vector<GameCore::Definition::BarbarianTribeForce*, std::__1::allocator<GameCore::Definition::BarbarianTribeForce*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ada20);
}

// XP2 pending 0x22ada40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::size() const {
    /* XP2 assembly
    0x22ada40: mov    rax,QWORD PTR [rdi+0x8]
    0x22ada44: sub    rax,QWORD PTR [rdi]
    0x22ada47: shr    rax,0x3
    0x22ada4b: ret
    */
    xp2::unimplemented(0x22ada40);
}

// XP2 pending 0x22ada50
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::push_back(GameCore::Definition::BarbarianTribeForce * value) {
    /* XP2 assembly
    0x22ada50: push   rax
    0x22ada51: mov    QWORD PTR [rsp],rsi
    0x22ada55: mov    rax,QWORD PTR [rdi+0x8]
    0x22ada59: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ada5d: jae    22ada6d
    0x22ada5f: mov    rcx,QWORD PTR [rsp]
    0x22ada63: mov    QWORD PTR [rax],rcx
    0x22ada66: add    QWORD PTR [rdi+0x8],0x8
    0x22ada6b: pop    rax
    0x22ada6c: ret
    0x22ada6d: mov    rsi,rsp
    0x22ada70: call   1ec4380 <void std::__1::vector<GameCore::Definition::BarbarianTribeForce*, std::__1::allocator<GameCore::Definition::BarbarianTribeForce*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribeForce*>(GameCore::Definition::BarbarianTribeForce*&&)@plt>
    0x22ada75: pop    rax
    0x22ada76: ret
    */
    xp2::unimplemented(0x22ada50);
}

// XP2 pending 0x231adf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::begin() {
    /* XP2 assembly
    0x231adf0: mov    rax,QWORD PTR [rdi]
    0x231adf3: ret
    */
    xp2::unimplemented(0x231adf0);
}

// XP2 pending 0x231ae00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">>::end() {
    /* XP2 assembly
    0x231ae00: mov    rax,QWORD PTR [rdi+0x8]
    0x231ae04: ret
    */
    xp2::unimplemented(0x231ae00);
}

// XP2 pending 0x22464e0
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::DefinitionCollection() {
    /* XP2 assembly
    0x22464e0: xorps  xmm0,xmm0
    0x22464e3: movups XMMWORD PTR [rdi],xmm0
    0x22464e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22464ee: ret
    */
    xp2::unimplemented(0x22464e0);
}

// XP2 pending 0x2249e50
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249e50: push   rbx
    0x2249e51: mov    rbx,rdi
    0x2249e54: call   1f3d640 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::clear()@plt>
    0x2249e59: mov    rdi,rbx
    0x2249e5c: pop    rbx
    0x2249e5d: jmp    1eb8600 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe_ExtraUnit*, std::__1::allocator<GameCore::Definition::BarbarianTribe_ExtraUnit*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249e50);
}

// XP2 pending 0x229e1b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::clear() {
    /* XP2 assembly
    0x229e1b0: push   r15
    0x229e1b2: push   r14
    0x229e1b4: push   rbx
    0x229e1b5: mov    r14,rdi
    0x229e1b8: mov    rbx,QWORD PTR [r14]
    0x229e1bb: mov    r15,QWORD PTR [r14+0x8]
    0x229e1bf: cmp    rbx,r15
    0x229e1c2: je     229e1e7
    0x229e1c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e1d0: mov    rdi,QWORD PTR [rbx]
    0x229e1d3: test   rdi,rdi
    0x229e1d6: je     229e1de
    0x229e1d8: mov    rax,QWORD PTR [rdi]
    0x229e1db: call   QWORD PTR [rax+0x8]
    0x229e1de: add    rbx,0x8
    0x229e1e2: cmp    r15,rbx
    0x229e1e5: jne    229e1d0
    0x229e1e7: mov    rax,QWORD PTR [r14]
    0x229e1ea: mov    QWORD PTR [r14+0x8],rax
    0x229e1ee: pop    rbx
    0x229e1ef: pop    r14
    0x229e1f1: pop    r15
    0x229e1f3: ret
    */
    xp2::unimplemented(0x229e1b0);
}

// XP2 pending 0x22ac8f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ac8f0: mov    esi,esi
    0x22ac8f2: jmp    1f289b0 <std::__1::vector<GameCore::Definition::BarbarianTribe_ExtraUnit*, std::__1::allocator<GameCore::Definition::BarbarianTribe_ExtraUnit*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ac8f0);
}

// XP2 pending 0x22ac910
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::size() const {
    /* XP2 assembly
    0x22ac910: mov    rax,QWORD PTR [rdi+0x8]
    0x22ac914: sub    rax,QWORD PTR [rdi]
    0x22ac917: shr    rax,0x3
    0x22ac91b: ret
    */
    xp2::unimplemented(0x22ac910);
}

// XP2 pending 0x22ac920
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::push_back(GameCore::Definition::BarbarianTribe_ExtraUnit * value) {
    /* XP2 assembly
    0x22ac920: push   rax
    0x22ac921: mov    QWORD PTR [rsp],rsi
    0x22ac925: mov    rax,QWORD PTR [rdi+0x8]
    0x22ac929: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ac92d: jae    22ac93d
    0x22ac92f: mov    rcx,QWORD PTR [rsp]
    0x22ac933: mov    QWORD PTR [rax],rcx
    0x22ac936: add    QWORD PTR [rdi+0x8],0x8
    0x22ac93b: pop    rax
    0x22ac93c: ret
    0x22ac93d: mov    rsi,rsp
    0x22ac940: call   1ef2060 <void std::__1::vector<GameCore::Definition::BarbarianTribe_ExtraUnit*, std::__1::allocator<GameCore::Definition::BarbarianTribe_ExtraUnit*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribe_ExtraUnit*>(GameCore::Definition::BarbarianTribe_ExtraUnit*&&)@plt>
    0x22ac945: pop    rax
    0x22ac946: ret
    */
    xp2::unimplemented(0x22ac920);
}

// XP2 pending 0x231ad40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::begin() {
    /* XP2 assembly
    0x231ad40: mov    rax,QWORD PTR [rdi]
    0x231ad43: ret
    */
    xp2::unimplemented(0x231ad40);
}

// XP2 pending 0x231ad50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::end() {
    /* XP2 assembly
    0x231ad50: mov    rax,QWORD PTR [rdi+0x8]
    0x231ad54: ret
    */
    xp2::unimplemented(0x231ad50);
}

// XP2 pending 0x2829890
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::begin() const {
    /* XP2 assembly
    0x2829890: mov    rax,QWORD PTR [rdi]
    0x2829893: ret
    */
    xp2::unimplemented(0x2829890);
}

// XP2 pending 0x28298a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">>::end() const {
    /* XP2 assembly
    0x28298a0: mov    rax,QWORD PTR [rdi+0x8]
    0x28298a4: ret
    */
    xp2::unimplemented(0x28298a0);
}

// XP2 pending 0x22464f0
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::DefinitionCollection() {
    /* XP2 assembly
    0x22464f0: xorps  xmm0,xmm0
    0x22464f3: movups XMMWORD PTR [rdi],xmm0
    0x22464f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22464fe: ret
    */
    xp2::unimplemented(0x22464f0);
}

// XP2 pending 0x2249e30
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249e30: push   rbx
    0x2249e31: mov    rbx,rdi
    0x2249e34: call   1f17b00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::clear()@plt>
    0x2249e39: mov    rdi,rbx
    0x2249e3c: pop    rbx
    0x2249e3d: jmp    1f7bdc0 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe_MapCondition*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapCondition*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249e30);
}

// XP2 pending 0x2283c00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::begin() {
    /* XP2 assembly
    0x2283c00: mov    rax,QWORD PTR [rdi]
    0x2283c03: ret
    */
    xp2::unimplemented(0x2283c00);
}

// XP2 pending 0x2283c10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::end() {
    /* XP2 assembly
    0x2283c10: mov    rax,QWORD PTR [rdi+0x8]
    0x2283c14: ret
    */
    xp2::unimplemented(0x2283c10);
}

// XP2 pending 0x229e220
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::clear() {
    /* XP2 assembly
    0x229e220: push   r15
    0x229e222: push   r14
    0x229e224: push   rbx
    0x229e225: mov    r14,rdi
    0x229e228: mov    rbx,QWORD PTR [r14]
    0x229e22b: mov    r15,QWORD PTR [r14+0x8]
    0x229e22f: cmp    rbx,r15
    0x229e232: je     229e257
    0x229e234: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e240: mov    rdi,QWORD PTR [rbx]
    0x229e243: test   rdi,rdi
    0x229e246: je     229e24e
    0x229e248: mov    rax,QWORD PTR [rdi]
    0x229e24b: call   QWORD PTR [rax+0x8]
    0x229e24e: add    rbx,0x8
    0x229e252: cmp    r15,rbx
    0x229e255: jne    229e240
    0x229e257: mov    rax,QWORD PTR [r14]
    0x229e25a: mov    QWORD PTR [r14+0x8],rax
    0x229e25e: pop    rbx
    0x229e25f: pop    r14
    0x229e261: pop    r15
    0x229e263: ret
    */
    xp2::unimplemented(0x229e220);
}

// XP2 pending 0x22acbf0
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22acbf0: mov    esi,esi
    0x22acbf2: jmp    1f6e4e0 <std::__1::vector<GameCore::Definition::BarbarianTribe_MapCondition*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapCondition*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22acbf0);
}

// XP2 pending 0x22acc10
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::size() const {
    /* XP2 assembly
    0x22acc10: mov    rax,QWORD PTR [rdi+0x8]
    0x22acc14: sub    rax,QWORD PTR [rdi]
    0x22acc17: shr    rax,0x3
    0x22acc1b: ret
    */
    xp2::unimplemented(0x22acc10);
}

// XP2 pending 0x22acc20
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::push_back(GameCore::Definition::BarbarianTribe_MapCondition * value) {
    /* XP2 assembly
    0x22acc20: push   rax
    0x22acc21: mov    QWORD PTR [rsp],rsi
    0x22acc25: mov    rax,QWORD PTR [rdi+0x8]
    0x22acc29: cmp    rax,QWORD PTR [rdi+0x10]
    0x22acc2d: jae    22acc3d
    0x22acc2f: mov    rcx,QWORD PTR [rsp]
    0x22acc33: mov    QWORD PTR [rax],rcx
    0x22acc36: add    QWORD PTR [rdi+0x8],0x8
    0x22acc3b: pop    rax
    0x22acc3c: ret
    0x22acc3d: mov    rsi,rsp
    0x22acc40: call   1fb4040 <void std::__1::vector<GameCore::Definition::BarbarianTribe_MapCondition*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapCondition*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribe_MapCondition*>(GameCore::Definition::BarbarianTribe_MapCondition*&&)@plt>
    0x22acc45: pop    rax
    0x22acc46: ret
    */
    xp2::unimplemented(0x22acc20);
}

// XP2 pending 0x263cff0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::begin() const {
    /* XP2 assembly
    0x263cff0: mov    rax,QWORD PTR [rdi]
    0x263cff3: ret
    */
    xp2::unimplemented(0x263cff0);
}

// XP2 pending 0x263d000
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">>::end() const {
    /* XP2 assembly
    0x263d000: mov    rax,QWORD PTR [rdi+0x8]
    0x263d004: ret
    */
    xp2::unimplemented(0x263d000);
}

// XP2 pending 0x2246510
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246510: xorps  xmm0,xmm0
    0x2246513: movups XMMWORD PTR [rdi],xmm0
    0x2246516: mov    QWORD PTR [rdi+0x10],0x0
    0x224651e: ret
    */
    xp2::unimplemented(0x2246510);
}

// XP2 pending 0x2249df0
DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249df0: push   rbx
    0x2249df1: mov    rbx,rdi
    0x2249df4: call   1e6eb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::clear()@plt>
    0x2249df9: mov    rdi,rbx
    0x2249dfc: pop    rbx
    0x2249dfd: jmp    1f910e0 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe_UnitCondition*, std::__1::allocator<GameCore::Definition::BarbarianTribe_UnitCondition*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249df0);
}

// XP2 pending 0x229e300
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::clear() {
    /* XP2 assembly
    0x229e300: push   r15
    0x229e302: push   r14
    0x229e304: push   rbx
    0x229e305: mov    r14,rdi
    0x229e308: mov    rbx,QWORD PTR [r14]
    0x229e30b: mov    r15,QWORD PTR [r14+0x8]
    0x229e30f: cmp    rbx,r15
    0x229e312: je     229e337
    0x229e314: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e320: mov    rdi,QWORD PTR [rbx]
    0x229e323: test   rdi,rdi
    0x229e326: je     229e32e
    0x229e328: mov    rax,QWORD PTR [rdi]
    0x229e32b: call   QWORD PTR [rax+0x8]
    0x229e32e: add    rbx,0x8
    0x229e332: cmp    r15,rbx
    0x229e335: jne    229e320
    0x229e337: mov    rax,QWORD PTR [r14]
    0x229e33a: mov    QWORD PTR [r14+0x8],rax
    0x229e33e: pop    rbx
    0x229e33f: pop    r14
    0x229e341: pop    r15
    0x229e343: ret
    */
    xp2::unimplemented(0x229e300);
}

// XP2 pending 0x22ad720
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ad720: mov    esi,esi
    0x22ad722: jmp    1e16240 <std::__1::vector<GameCore::Definition::BarbarianTribe_UnitCondition*, std::__1::allocator<GameCore::Definition::BarbarianTribe_UnitCondition*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ad720);
}

// XP2 pending 0x22ad740
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::size() const {
    /* XP2 assembly
    0x22ad740: mov    rax,QWORD PTR [rdi+0x8]
    0x22ad744: sub    rax,QWORD PTR [rdi]
    0x22ad747: shr    rax,0x3
    0x22ad74b: ret
    */
    xp2::unimplemented(0x22ad740);
}

// XP2 pending 0x22ad750
void DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::push_back(GameCore::Definition::BarbarianTribe_UnitCondition * value) {
    /* XP2 assembly
    0x22ad750: push   rax
    0x22ad751: mov    QWORD PTR [rsp],rsi
    0x22ad755: mov    rax,QWORD PTR [rdi+0x8]
    0x22ad759: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ad75d: jae    22ad76d
    0x22ad75f: mov    rcx,QWORD PTR [rsp]
    0x22ad763: mov    QWORD PTR [rax],rcx
    0x22ad766: add    QWORD PTR [rdi+0x8],0x8
    0x22ad76b: pop    rax
    0x22ad76c: ret
    0x22ad76d: mov    rsi,rsp
    0x22ad770: call   1f29ad0 <void std::__1::vector<GameCore::Definition::BarbarianTribe_UnitCondition*, std::__1::allocator<GameCore::Definition::BarbarianTribe_UnitCondition*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribe_UnitCondition*>(GameCore::Definition::BarbarianTribe_UnitCondition*&&)@plt>
    0x22ad775: pop    rax
    0x22ad776: ret
    */
    xp2::unimplemented(0x22ad750);
}

// XP2 pending 0x231adc0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::begin() {
    /* XP2 assembly
    0x231adc0: mov    rax,QWORD PTR [rdi]
    0x231adc3: ret
    */
    xp2::unimplemented(0x231adc0);
}

// XP2 pending 0x231add0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::end() {
    /* XP2 assembly
    0x231add0: mov    rax,QWORD PTR [rdi+0x8]
    0x231add4: ret
    */
    xp2::unimplemented(0x231add0);
}

// XP2 pending 0x263d510
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::begin() const {
    /* XP2 assembly
    0x263d510: mov    rax,QWORD PTR [rdi]
    0x263d513: ret
    */
    xp2::unimplemented(0x263d510);
}

// XP2 pending 0x263d520
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">>::end() const {
    /* XP2 assembly
    0x263d520: mov    rax,QWORD PTR [rdi+0x8]
    0x263d524: ret
    */
    xp2::unimplemented(0x263d520);
}

// XP2 pending 0x2246540
DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246540: xorps  xmm0,xmm0
    0x2246543: movups XMMWORD PTR [rdi],xmm0
    0x2246546: mov    QWORD PTR [rdi+0x10],0x0
    0x224654e: ret
    */
    xp2::unimplemented(0x2246540);
}

// XP2 pending 0x2249d90
DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249d90: push   rbx
    0x2249d91: mov    rbx,rdi
    0x2249d94: call   1e196e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::clear()@plt>
    0x2249d99: mov    rdi,rbx
    0x2249d9c: pop    rbx
    0x2249d9d: jmp    1e47dd0 <std::__1::__vector_base<GameCore::Definition::BehaviorTree*, std::__1::allocator<GameCore::Definition::BehaviorTree*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249d90);
}

// XP2 pending 0x2283d10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::begin() {
    /* XP2 assembly
    0x2283d10: mov    rax,QWORD PTR [rdi]
    0x2283d13: ret
    */
    xp2::unimplemented(0x2283d10);
}

// XP2 pending 0x2283d20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::end() {
    /* XP2 assembly
    0x2283d20: mov    rax,QWORD PTR [rdi+0x8]
    0x2283d24: ret
    */
    xp2::unimplemented(0x2283d20);
}

// XP2 pending 0x229e450
void DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::clear() {
    /* XP2 assembly
    0x229e450: push   r15
    0x229e452: push   r14
    0x229e454: push   rbx
    0x229e455: mov    r14,rdi
    0x229e458: mov    rbx,QWORD PTR [r14]
    0x229e45b: mov    r15,QWORD PTR [r14+0x8]
    0x229e45f: cmp    rbx,r15
    0x229e462: je     229e487
    0x229e464: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e470: mov    rdi,QWORD PTR [rbx]
    0x229e473: test   rdi,rdi
    0x229e476: je     229e47e
    0x229e478: mov    rax,QWORD PTR [rdi]
    0x229e47b: call   QWORD PTR [rax+0x8]
    0x229e47e: add    rbx,0x8
    0x229e482: cmp    r15,rbx
    0x229e485: jne    229e470
    0x229e487: mov    rax,QWORD PTR [r14]
    0x229e48a: mov    QWORD PTR [r14+0x8],rax
    0x229e48e: pop    rbx
    0x229e48f: pop    r14
    0x229e491: pop    r15
    0x229e493: ret
    */
    xp2::unimplemented(0x229e450);
}

// XP2 pending 0x22ae550
void DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ae550: mov    esi,esi
    0x22ae552: jmp    1f038c0 <std::__1::vector<GameCore::Definition::BehaviorTree*, std::__1::allocator<GameCore::Definition::BehaviorTree*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ae550);
}

// XP2 pending 0x22ae570
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::size() const {
    /* XP2 assembly
    0x22ae570: mov    rax,QWORD PTR [rdi+0x8]
    0x22ae574: sub    rax,QWORD PTR [rdi]
    0x22ae577: shr    rax,0x3
    0x22ae57b: ret
    */
    xp2::unimplemented(0x22ae570);
}

// XP2 pending 0x22ae580
void DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::push_back(GameCore::Definition::BehaviorTree * value) {
    /* XP2 assembly
    0x22ae580: push   rax
    0x22ae581: mov    QWORD PTR [rsp],rsi
    0x22ae585: mov    rax,QWORD PTR [rdi+0x8]
    0x22ae589: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ae58d: jae    22ae59d
    0x22ae58f: mov    rcx,QWORD PTR [rsp]
    0x22ae593: mov    QWORD PTR [rax],rcx
    0x22ae596: add    QWORD PTR [rdi+0x8],0x8
    0x22ae59b: pop    rax
    0x22ae59c: ret
    0x22ae59d: mov    rsi,rsp
    0x22ae5a0: call   1e16ee0 <void std::__1::vector<GameCore::Definition::BehaviorTree*, std::__1::allocator<GameCore::Definition::BehaviorTree*> >::__emplace_back_slow_path<GameCore::Definition::BehaviorTree*>(GameCore::Definition::BehaviorTree*&&)@plt>
    0x22ae5a5: pop    rax
    0x22ae5a6: ret
    */
    xp2::unimplemented(0x22ae580);
}

// XP2 pending 0x2323720
const GameCore::Definition::BehaviorTree * DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323720: push   rbp
    0x2323721: push   r15
    0x2323723: push   r14
    0x2323725: push   rbx
    0x2323726: push   rax
    0x2323727: mov    r14d,esi
    0x232372a: mov    rbp,QWORD PTR [rdi]
    0x232372d: mov    r15,QWORD PTR [rdi+0x8]
    0x2323731: cmp    rbp,r15
    0x2323734: je     232375a
    0x2323736: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323740: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323744: mov    rdi,rbx
    0x2323747: call   1ec2600 <GameCore::Definition::BehaviorTree::GetDatabaseRowId() const@plt>
    0x232374c: cmp    eax,r14d
    0x232374f: je     232375c
    0x2323751: add    rbp,0x8
    0x2323755: cmp    r15,rbp
    0x2323758: jne    2323740
    0x232375a: xor    ebx,ebx
    0x232375c: mov    rax,rbx
    0x232375f: add    rsp,0x8
    0x2323763: pop    rbx
    0x2323764: pop    r14
    0x2323766: pop    r15
    0x2323768: pop    rbp
    0x2323769: ret
    */
    xp2::unimplemented(0x2323720);
}

// XP2 pending 0x26e2270
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::GetCount() const {
    /* XP2 assembly
    0x26e2270: jmp    1e278d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::size() const@plt>
    */
    xp2::unimplemented(0x26e2270);
}

// XP2 pending 0x26e2280
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::begin() const {
    /* XP2 assembly
    0x26e2280: mov    rax,QWORD PTR [rdi]
    0x26e2283: ret
    */
    xp2::unimplemented(0x26e2280);
}

// XP2 pending 0x26e2290
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">>::end() const {
    /* XP2 assembly
    0x26e2290: mov    rax,QWORD PTR [rdi+0x8]
    0x26e2294: ret
    */
    xp2::unimplemented(0x26e2290);
}

// XP2 pending 0x2246570
DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246570: xorps  xmm0,xmm0
    0x2246573: movups XMMWORD PTR [rdi],xmm0
    0x2246576: mov    QWORD PTR [rdi+0x10],0x0
    0x224657e: ret
    */
    xp2::unimplemented(0x2246570);
}

// XP2 pending 0x2249d30
DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249d30: push   rbx
    0x2249d31: mov    rbx,rdi
    0x2249d34: call   1e75a50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::clear()@plt>
    0x2249d39: mov    rdi,rbx
    0x2249d3c: pop    rbx
    0x2249d3d: jmp    1f2f430 <std::__1::__vector_base<GameCore::Definition::BonusMinorStartingUnit*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249d30);
}

// XP2 pending 0x2284120
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::begin() {
    /* XP2 assembly
    0x2284120: mov    rax,QWORD PTR [rdi]
    0x2284123: ret
    */
    xp2::unimplemented(0x2284120);
}

// XP2 pending 0x2284130
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::end() {
    /* XP2 assembly
    0x2284130: mov    rax,QWORD PTR [rdi+0x8]
    0x2284134: ret
    */
    xp2::unimplemented(0x2284130);
}

// XP2 pending 0x2290c70
const GameCore::Definition::BonusMinorStartingUnit * DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2290c70: push   rbp
    0x2290c71: push   r15
    0x2290c73: push   r14
    0x2290c75: push   rbx
    0x2290c76: push   rax
    0x2290c77: mov    r14d,esi
    0x2290c7a: mov    rbp,QWORD PTR [rdi]
    0x2290c7d: mov    r15,QWORD PTR [rdi+0x8]
    0x2290c81: cmp    rbp,r15
    0x2290c84: je     2290caa
    0x2290c86: cs nop WORD PTR [rax+rax*1+0x0]
    0x2290c90: mov    rbx,QWORD PTR [rbp+0x0]
    0x2290c94: mov    rdi,rbx
    0x2290c97: call   1e38740 <GameCore::Definition::BonusMinorStartingUnit::GetDatabaseRowId() const@plt>
    0x2290c9c: cmp    eax,r14d
    0x2290c9f: je     2290cac
    0x2290ca1: add    rbp,0x8
    0x2290ca5: cmp    r15,rbp
    0x2290ca8: jne    2290c90
    0x2290caa: xor    ebx,ebx
    0x2290cac: mov    rax,rbx
    0x2290caf: add    rsp,0x8
    0x2290cb3: pop    rbx
    0x2290cb4: pop    r14
    0x2290cb6: pop    r15
    0x2290cb8: pop    rbp
    0x2290cb9: ret
    */
    xp2::unimplemented(0x2290c70);
}

// XP2 pending 0x229e5a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::clear() {
    /* XP2 assembly
    0x229e5a0: push   r15
    0x229e5a2: push   r14
    0x229e5a4: push   rbx
    0x229e5a5: mov    r14,rdi
    0x229e5a8: mov    rbx,QWORD PTR [r14]
    0x229e5ab: mov    r15,QWORD PTR [r14+0x8]
    0x229e5af: cmp    rbx,r15
    0x229e5b2: je     229e5d7
    0x229e5b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e5c0: mov    rdi,QWORD PTR [rbx]
    0x229e5c3: test   rdi,rdi
    0x229e5c6: je     229e5ce
    0x229e5c8: mov    rax,QWORD PTR [rdi]
    0x229e5cb: call   QWORD PTR [rax+0x8]
    0x229e5ce: add    rbx,0x8
    0x229e5d2: cmp    r15,rbx
    0x229e5d5: jne    229e5c0
    0x229e5d7: mov    rax,QWORD PTR [r14]
    0x229e5da: mov    QWORD PTR [r14+0x8],rax
    0x229e5de: pop    rbx
    0x229e5df: pop    r14
    0x229e5e1: pop    r15
    0x229e5e3: ret
    */
    xp2::unimplemented(0x229e5a0);
}

// XP2 pending 0x22af890
void DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22af890: mov    esi,esi
    0x22af892: jmp    1f423f0 <std::__1::vector<GameCore::Definition::BonusMinorStartingUnit*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22af890);
}

// XP2 pending 0x22af8b0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::size() const {
    /* XP2 assembly
    0x22af8b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22af8b4: sub    rax,QWORD PTR [rdi]
    0x22af8b7: shr    rax,0x3
    0x22af8bb: ret
    */
    xp2::unimplemented(0x22af8b0);
}

// XP2 pending 0x22af8c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::push_back(GameCore::Definition::BonusMinorStartingUnit * value) {
    /* XP2 assembly
    0x22af8c0: push   rax
    0x22af8c1: mov    QWORD PTR [rsp],rsi
    0x22af8c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22af8c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22af8cd: jae    22af8dd
    0x22af8cf: mov    rcx,QWORD PTR [rsp]
    0x22af8d3: mov    QWORD PTR [rax],rcx
    0x22af8d6: add    QWORD PTR [rdi+0x8],0x8
    0x22af8db: pop    rax
    0x22af8dc: ret
    0x22af8dd: mov    rsi,rsp
    0x22af8e0: call   1e76cf0 <void std::__1::vector<GameCore::Definition::BonusMinorStartingUnit*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit*> >::__emplace_back_slow_path<GameCore::Definition::BonusMinorStartingUnit*>(GameCore::Definition::BonusMinorStartingUnit*&&)@plt>
    0x22af8e5: pop    rax
    0x22af8e6: ret
    */
    xp2::unimplemented(0x22af8c0);
}

// XP2 pending 0x2246580
DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246580: xorps  xmm0,xmm0
    0x2246583: movups XMMWORD PTR [rdi],xmm0
    0x2246586: mov    QWORD PTR [rdi+0x10],0x0
    0x224658e: ret
    */
    xp2::unimplemented(0x2246580);
}

// XP2 pending 0x2249d10
DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249d10: push   rbx
    0x2249d11: mov    rbx,rdi
    0x2249d14: call   1f070a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::clear()@plt>
    0x2249d19: mov    rdi,rbx
    0x2249d1c: pop    rbx
    0x2249d1d: jmp    1ec31c0 <std::__1::__vector_base<GameCore::Definition::Boost*, std::__1::allocator<GameCore::Definition::Boost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249d10);
}

// XP2 pending 0x2284240
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::begin() {
    /* XP2 assembly
    0x2284240: mov    rax,QWORD PTR [rdi]
    0x2284243: ret
    */
    xp2::unimplemented(0x2284240);
}

// XP2 pending 0x2284250
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::end() {
    /* XP2 assembly
    0x2284250: mov    rax,QWORD PTR [rdi+0x8]
    0x2284254: ret
    */
    xp2::unimplemented(0x2284250);
}

// XP2 pending 0x2287d60
const GameCore::Definition::Boost * DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2287d60: push   rbp
    0x2287d61: push   r15
    0x2287d63: push   r14
    0x2287d65: push   rbx
    0x2287d66: push   rax
    0x2287d67: mov    r14d,esi
    0x2287d6a: mov    rbp,QWORD PTR [rdi]
    0x2287d6d: mov    r15,QWORD PTR [rdi+0x8]
    0x2287d71: cmp    rbp,r15
    0x2287d74: je     2287d9a
    0x2287d76: cs nop WORD PTR [rax+rax*1+0x0]
    0x2287d80: mov    rbx,QWORD PTR [rbp+0x0]
    0x2287d84: mov    rdi,rbx
    0x2287d87: call   1dfe790 <GameCore::Definition::Boost::GetDatabaseRowId() const@plt>
    0x2287d8c: cmp    eax,r14d
    0x2287d8f: je     2287d9c
    0x2287d91: add    rbp,0x8
    0x2287d95: cmp    r15,rbp
    0x2287d98: jne    2287d80
    0x2287d9a: xor    ebx,ebx
    0x2287d9c: mov    rax,rbx
    0x2287d9f: add    rsp,0x8
    0x2287da3: pop    rbx
    0x2287da4: pop    r14
    0x2287da6: pop    r15
    0x2287da8: pop    rbp
    0x2287da9: ret
    */
    xp2::unimplemented(0x2287d60);
}

// XP2 pending 0x229e610
void DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::clear() {
    /* XP2 assembly
    0x229e610: push   r15
    0x229e612: push   r14
    0x229e614: push   rbx
    0x229e615: mov    r14,rdi
    0x229e618: mov    rbx,QWORD PTR [r14]
    0x229e61b: mov    r15,QWORD PTR [r14+0x8]
    0x229e61f: cmp    rbx,r15
    0x229e622: je     229e647
    0x229e624: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e630: mov    rdi,QWORD PTR [rbx]
    0x229e633: test   rdi,rdi
    0x229e636: je     229e63e
    0x229e638: mov    rax,QWORD PTR [rdi]
    0x229e63b: call   QWORD PTR [rax+0x8]
    0x229e63e: add    rbx,0x8
    0x229e642: cmp    r15,rbx
    0x229e645: jne    229e630
    0x229e647: mov    rax,QWORD PTR [r14]
    0x229e64a: mov    QWORD PTR [r14+0x8],rax
    0x229e64e: pop    rbx
    0x229e64f: pop    r14
    0x229e651: pop    r15
    0x229e653: ret
    */
    xp2::unimplemented(0x229e610);
}

// XP2 pending 0x22afb90
void DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22afb90: mov    esi,esi
    0x22afb92: jmp    1f1c020 <std::__1::vector<GameCore::Definition::Boost*, std::__1::allocator<GameCore::Definition::Boost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22afb90);
}

// XP2 pending 0x22afbc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::push_back(GameCore::Definition::Boost * value) {
    /* XP2 assembly
    0x22afbc0: push   rax
    0x22afbc1: mov    QWORD PTR [rsp],rsi
    0x22afbc5: mov    rax,QWORD PTR [rdi+0x8]
    0x22afbc9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22afbcd: jae    22afbdd
    0x22afbcf: mov    rcx,QWORD PTR [rsp]
    0x22afbd3: mov    QWORD PTR [rax],rcx
    0x22afbd6: add    QWORD PTR [rdi+0x8],0x8
    0x22afbdb: pop    rax
    0x22afbdc: ret
    0x22afbdd: mov    rsi,rsp
    0x22afbe0: call   1f573e0 <void std::__1::vector<GameCore::Definition::Boost*, std::__1::allocator<GameCore::Definition::Boost*> >::__emplace_back_slow_path<GameCore::Definition::Boost*>(GameCore::Definition::Boost*&&)@plt>
    0x22afbe5: pop    rax
    0x22afbe6: ret
    */
    xp2::unimplemented(0x22afbc0);
}

// XP2 pending 0x2849980
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::begin() const {
    /* XP2 assembly
    0x2849980: mov    rax,QWORD PTR [rdi]
    0x2849983: ret
    */
    xp2::unimplemented(0x2849980);
}

// XP2 pending 0x2849990
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">>::end() const {
    /* XP2 assembly
    0x2849990: mov    rax,QWORD PTR [rdi+0x8]
    0x2849994: ret
    */
    xp2::unimplemented(0x2849990);
}

// XP2 pending 0x2113650
const GameCore::Definition::BoostHandler * DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2113650: push   rbp
    0x2113651: push   r15
    0x2113653: push   r14
    0x2113655: push   rbx
    0x2113656: push   rax
    0x2113657: mov    r14d,esi
    0x211365a: mov    rbp,QWORD PTR [rdi]
    0x211365d: mov    r15,QWORD PTR [rdi+0x8]
    0x2113661: cmp    rbp,r15
    0x2113664: je     211368a
    0x2113666: cs nop WORD PTR [rax+rax*1+0x0]
    0x2113670: mov    rbx,QWORD PTR [rbp+0x0]
    0x2113674: mov    rdi,rbx
    0x2113677: call   1ee4db0 <GameCore::Definition::BoostHandler::GetDatabaseRowId() const@plt>
    0x211367c: cmp    eax,r14d
    0x211367f: je     211368c
    0x2113681: add    rbp,0x8
    0x2113685: cmp    r15,rbp
    0x2113688: jne    2113670
    0x211368a: xor    ebx,ebx
    0x211368c: mov    rax,rbx
    0x211368f: add    rsp,0x8
    0x2113693: pop    rbx
    0x2113694: pop    r14
    0x2113696: pop    r15
    0x2113698: pop    rbp
    0x2113699: ret
    */
    xp2::unimplemented(0x2113650);
}

// XP2 pending 0x2246590
DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246590: xorps  xmm0,xmm0
    0x2246593: movups XMMWORD PTR [rdi],xmm0
    0x2246596: mov    QWORD PTR [rdi+0x10],0x0
    0x224659e: ret
    */
    xp2::unimplemented(0x2246590);
}

// XP2 pending 0x2249cf0
DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249cf0: push   rbx
    0x2249cf1: mov    rbx,rdi
    0x2249cf4: call   1e23590 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::clear()@plt>
    0x2249cf9: mov    rdi,rbx
    0x2249cfc: pop    rbx
    0x2249cfd: jmp    1ea70a0 <std::__1::__vector_base<GameCore::Definition::BoostHandler*, std::__1::allocator<GameCore::Definition::BoostHandler*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249cf0);
}

// XP2 pending 0x2284570
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::begin() {
    /* XP2 assembly
    0x2284570: mov    rax,QWORD PTR [rdi]
    0x2284573: ret
    */
    xp2::unimplemented(0x2284570);
}

// XP2 pending 0x2284580
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::end() {
    /* XP2 assembly
    0x2284580: mov    rax,QWORD PTR [rdi+0x8]
    0x2284584: ret
    */
    xp2::unimplemented(0x2284580);
}

// XP2 pending 0x229e680
void DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::clear() {
    /* XP2 assembly
    0x229e680: push   r15
    0x229e682: push   r14
    0x229e684: push   rbx
    0x229e685: mov    r14,rdi
    0x229e688: mov    rbx,QWORD PTR [r14]
    0x229e68b: mov    r15,QWORD PTR [r14+0x8]
    0x229e68f: cmp    rbx,r15
    0x229e692: je     229e6b7
    0x229e694: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e6a0: mov    rdi,QWORD PTR [rbx]
    0x229e6a3: test   rdi,rdi
    0x229e6a6: je     229e6ae
    0x229e6a8: mov    rax,QWORD PTR [rdi]
    0x229e6ab: call   QWORD PTR [rax+0x8]
    0x229e6ae: add    rbx,0x8
    0x229e6b2: cmp    r15,rbx
    0x229e6b5: jne    229e6a0
    0x229e6b7: mov    rax,QWORD PTR [r14]
    0x229e6ba: mov    QWORD PTR [r14+0x8],rax
    0x229e6be: pop    rbx
    0x229e6bf: pop    r14
    0x229e6c1: pop    r15
    0x229e6c3: ret
    */
    xp2::unimplemented(0x229e680);
}

// XP2 pending 0x22afe90
void DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22afe90: mov    esi,esi
    0x22afe92: jmp    1f8e6a0 <std::__1::vector<GameCore::Definition::BoostHandler*, std::__1::allocator<GameCore::Definition::BoostHandler*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22afe90);
}

// XP2 pending 0x22afeb0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::size() const {
    /* XP2 assembly
    0x22afeb0: mov    rax,QWORD PTR [rdi+0x8]
    0x22afeb4: sub    rax,QWORD PTR [rdi]
    0x22afeb7: shr    rax,0x3
    0x22afebb: ret
    */
    xp2::unimplemented(0x22afeb0);
}

// XP2 pending 0x22afec0
void DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">>::push_back(GameCore::Definition::BoostHandler * value) {
    /* XP2 assembly
    0x22afec0: push   rax
    0x22afec1: mov    QWORD PTR [rsp],rsi
    0x22afec5: mov    rax,QWORD PTR [rdi+0x8]
    0x22afec9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22afecd: jae    22afedd
    0x22afecf: mov    rcx,QWORD PTR [rsp]
    0x22afed3: mov    QWORD PTR [rax],rcx
    0x22afed6: add    QWORD PTR [rdi+0x8],0x8
    0x22afedb: pop    rax
    0x22afedc: ret
    0x22afedd: mov    rsi,rsp
    0x22afee0: call   1f02aa0 <void std::__1::vector<GameCore::Definition::BoostHandler*, std::__1::allocator<GameCore::Definition::BoostHandler*> >::__emplace_back_slow_path<GameCore::Definition::BoostHandler*>(GameCore::Definition::BoostHandler*&&)@plt>
    0x22afee5: pop    rax
    0x22afee6: ret
    */
    xp2::unimplemented(0x22afec0);
}

// XP2 pending 0x2246680
DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246680: xorps  xmm0,xmm0
    0x2246683: movups XMMWORD PTR [rdi],xmm0
    0x2246686: mov    QWORD PTR [rdi+0x10],0x0
    0x224668e: ret
    */
    xp2::unimplemented(0x2246680);
}

// XP2 pending 0x2249b10
DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249b10: push   rbx
    0x2249b11: mov    rbx,rdi
    0x2249b14: call   1e353b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::clear()@plt>
    0x2249b19: mov    rdi,rbx
    0x2249b1c: pop    rbx
    0x2249b1d: jmp    1e591a0 <std::__1::__vector_base<GameCore::Definition::BuildingPrereq*, std::__1::allocator<GameCore::Definition::BuildingPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249b10);
}

// XP2 pending 0x2287480
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::begin() {
    /* XP2 assembly
    0x2287480: mov    rax,QWORD PTR [rdi]
    0x2287483: ret
    */
    xp2::unimplemented(0x2287480);
}

// XP2 pending 0x2287490
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::end() {
    /* XP2 assembly
    0x2287490: mov    rax,QWORD PTR [rdi+0x8]
    0x2287494: ret
    */
    xp2::unimplemented(0x2287490);
}

// XP2 pending 0x229ed10
void DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::clear() {
    /* XP2 assembly
    0x229ed10: push   r15
    0x229ed12: push   r14
    0x229ed14: push   rbx
    0x229ed15: mov    r14,rdi
    0x229ed18: mov    rbx,QWORD PTR [r14]
    0x229ed1b: mov    r15,QWORD PTR [r14+0x8]
    0x229ed1f: cmp    rbx,r15
    0x229ed22: je     229ed47
    0x229ed24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ed30: mov    rdi,QWORD PTR [rbx]
    0x229ed33: test   rdi,rdi
    0x229ed36: je     229ed3e
    0x229ed38: mov    rax,QWORD PTR [rdi]
    0x229ed3b: call   QWORD PTR [rax+0x8]
    0x229ed3e: add    rbx,0x8
    0x229ed42: cmp    r15,rbx
    0x229ed45: jne    229ed30
    0x229ed47: mov    rax,QWORD PTR [r14]
    0x229ed4a: mov    QWORD PTR [r14+0x8],rax
    0x229ed4e: pop    rbx
    0x229ed4f: pop    r14
    0x229ed51: pop    r15
    0x229ed53: ret
    */
    xp2::unimplemented(0x229ed10);
}

// XP2 pending 0x22b4540
void DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b4540: mov    esi,esi
    0x22b4542: jmp    1efd570 <std::__1::vector<GameCore::Definition::BuildingPrereq*, std::__1::allocator<GameCore::Definition::BuildingPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b4540);
}

// XP2 pending 0x22b4560
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::size() const {
    /* XP2 assembly
    0x22b4560: mov    rax,QWORD PTR [rdi+0x8]
    0x22b4564: sub    rax,QWORD PTR [rdi]
    0x22b4567: shr    rax,0x3
    0x22b456b: ret
    */
    xp2::unimplemented(0x22b4560);
}

// XP2 pending 0x22b4570
void DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">>::push_back(GameCore::Definition::BuildingPrereq * value) {
    /* XP2 assembly
    0x22b4570: push   rax
    0x22b4571: mov    QWORD PTR [rsp],rsi
    0x22b4575: mov    rax,QWORD PTR [rdi+0x8]
    0x22b4579: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b457d: jae    22b458d
    0x22b457f: mov    rcx,QWORD PTR [rsp]
    0x22b4583: mov    QWORD PTR [rax],rcx
    0x22b4586: add    QWORD PTR [rdi+0x8],0x8
    0x22b458b: pop    rax
    0x22b458c: ret
    0x22b458d: mov    rsi,rsp
    0x22b4590: call   1e3e0b0 <void std::__1::vector<GameCore::Definition::BuildingPrereq*, std::__1::allocator<GameCore::Definition::BuildingPrereq*> >::__emplace_back_slow_path<GameCore::Definition::BuildingPrereq*>(GameCore::Definition::BuildingPrereq*&&)@plt>
    0x22b4595: pop    rax
    0x22b4596: ret
    */
    xp2::unimplemented(0x22b4570);
}

// XP2 pending 0x2246690
DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246690: xorps  xmm0,xmm0
    0x2246693: movups XMMWORD PTR [rdi],xmm0
    0x2246696: mov    QWORD PTR [rdi+0x10],0x0
    0x224669e: ret
    */
    xp2::unimplemented(0x2246690);
}

// XP2 pending 0x2249af0
DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249af0: push   rbx
    0x2249af1: mov    rbx,rdi
    0x2249af4: call   1f49ed0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::clear()@plt>
    0x2249af9: mov    rdi,rbx
    0x2249afc: pop    rbx
    0x2249afd: jmp    1fa10b0 <std::__1::__vector_base<GameCore::Definition::BuildingReplace*, std::__1::allocator<GameCore::Definition::BuildingReplace*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249af0);
}

// XP2 pending 0x22858b0
const GameCore::Definition::BuildingReplace * DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22858b0: push   rbp
    0x22858b1: push   r15
    0x22858b3: push   r14
    0x22858b5: push   rbx
    0x22858b6: push   rax
    0x22858b7: mov    r14d,esi
    0x22858ba: mov    rbp,QWORD PTR [rdi]
    0x22858bd: mov    r15,QWORD PTR [rdi+0x8]
    0x22858c1: cmp    rbp,r15
    0x22858c4: je     22858ea
    0x22858c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22858d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22858d4: mov    rdi,rbx
    0x22858d7: call   1f06420 <GameCore::Definition::BuildingReplace::GetDatabaseRowId() const@plt>
    0x22858dc: cmp    eax,r14d
    0x22858df: je     22858ec
    0x22858e1: add    rbp,0x8
    0x22858e5: cmp    r15,rbp
    0x22858e8: jne    22858d0
    0x22858ea: xor    ebx,ebx
    0x22858ec: mov    rax,rbx
    0x22858ef: add    rsp,0x8
    0x22858f3: pop    rbx
    0x22858f4: pop    r14
    0x22858f6: pop    r15
    0x22858f8: pop    rbp
    0x22858f9: ret
    */
    xp2::unimplemented(0x22858b0);
}

// XP2 pending 0x2287510
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::begin() {
    /* XP2 assembly
    0x2287510: mov    rax,QWORD PTR [rdi]
    0x2287513: ret
    */
    xp2::unimplemented(0x2287510);
}

// XP2 pending 0x2287520
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::end() {
    /* XP2 assembly
    0x2287520: mov    rax,QWORD PTR [rdi+0x8]
    0x2287524: ret
    */
    xp2::unimplemented(0x2287520);
}

// XP2 pending 0x229ed80
void DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::clear() {
    /* XP2 assembly
    0x229ed80: push   r15
    0x229ed82: push   r14
    0x229ed84: push   rbx
    0x229ed85: mov    r14,rdi
    0x229ed88: mov    rbx,QWORD PTR [r14]
    0x229ed8b: mov    r15,QWORD PTR [r14+0x8]
    0x229ed8f: cmp    rbx,r15
    0x229ed92: je     229edb7
    0x229ed94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229eda0: mov    rdi,QWORD PTR [rbx]
    0x229eda3: test   rdi,rdi
    0x229eda6: je     229edae
    0x229eda8: mov    rax,QWORD PTR [rdi]
    0x229edab: call   QWORD PTR [rax+0x8]
    0x229edae: add    rbx,0x8
    0x229edb2: cmp    r15,rbx
    0x229edb5: jne    229eda0
    0x229edb7: mov    rax,QWORD PTR [r14]
    0x229edba: mov    QWORD PTR [r14+0x8],rax
    0x229edbe: pop    rbx
    0x229edbf: pop    r14
    0x229edc1: pop    r15
    0x229edc3: ret
    */
    xp2::unimplemented(0x229ed80);
}

// XP2 pending 0x22b4840
void DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b4840: mov    esi,esi
    0x22b4842: jmp    1f132e0 <std::__1::vector<GameCore::Definition::BuildingReplace*, std::__1::allocator<GameCore::Definition::BuildingReplace*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b4840);
}

// XP2 pending 0x22b4860
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::size() const {
    /* XP2 assembly
    0x22b4860: mov    rax,QWORD PTR [rdi+0x8]
    0x22b4864: sub    rax,QWORD PTR [rdi]
    0x22b4867: shr    rax,0x3
    0x22b486b: ret
    */
    xp2::unimplemented(0x22b4860);
}

// XP2 pending 0x22b4870
void DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::push_back(GameCore::Definition::BuildingReplace * value) {
    /* XP2 assembly
    0x22b4870: push   rax
    0x22b4871: mov    QWORD PTR [rsp],rsi
    0x22b4875: mov    rax,QWORD PTR [rdi+0x8]
    0x22b4879: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b487d: jae    22b488d
    0x22b487f: mov    rcx,QWORD PTR [rsp]
    0x22b4883: mov    QWORD PTR [rax],rcx
    0x22b4886: add    QWORD PTR [rdi+0x8],0x8
    0x22b488b: pop    rax
    0x22b488c: ret
    0x22b488d: mov    rsi,rsp
    0x22b4890: call   1e7c1c0 <void std::__1::vector<GameCore::Definition::BuildingReplace*, std::__1::allocator<GameCore::Definition::BuildingReplace*> >::__emplace_back_slow_path<GameCore::Definition::BuildingReplace*>(GameCore::Definition::BuildingReplace*&&)@plt>
    0x22b4895: pop    rax
    0x22b4896: ret
    */
    xp2::unimplemented(0x22b4870);
}

// XP2 pending 0x29393e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::begin() const {
    /* XP2 assembly
    0x29393e0: mov    rax,QWORD PTR [rdi]
    0x29393e3: ret
    */
    xp2::unimplemented(0x29393e0);
}

// XP2 pending 0x29393f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::end() const {
    /* XP2 assembly
    0x29393f0: mov    rax,QWORD PTR [rdi+0x8]
    0x29393f4: ret
    */
    xp2::unimplemented(0x29393f0);
}

// XP2 pending 0x22465c0
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::DefinitionCollection() {
    /* XP2 assembly
    0x22465c0: xorps  xmm0,xmm0
    0x22465c3: movups XMMWORD PTR [rdi],xmm0
    0x22465c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22465ce: ret
    */
    xp2::unimplemented(0x22465c0);
}

// XP2 pending 0x2249c90
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249c90: push   rbx
    0x2249c91: mov    rbx,rdi
    0x2249c94: call   1e2efa0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::clear()@plt>
    0x2249c99: mov    rdi,rbx
    0x2249c9c: pop    rbx
    0x2249c9d: jmp    1e3fe80 <std::__1::__vector_base<GameCore::Definition::Building_BuildChargeProduction*, std::__1::allocator<GameCore::Definition::Building_BuildChargeProduction*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249c90);
}

// XP2 pending 0x229e7d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::clear() {
    /* XP2 assembly
    0x229e7d0: push   r15
    0x229e7d2: push   r14
    0x229e7d4: push   rbx
    0x229e7d5: mov    r14,rdi
    0x229e7d8: mov    rbx,QWORD PTR [r14]
    0x229e7db: mov    r15,QWORD PTR [r14+0x8]
    0x229e7df: cmp    rbx,r15
    0x229e7e2: je     229e807
    0x229e7e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e7f0: mov    rdi,QWORD PTR [rbx]
    0x229e7f3: test   rdi,rdi
    0x229e7f6: je     229e7fe
    0x229e7f8: mov    rax,QWORD PTR [rdi]
    0x229e7fb: call   QWORD PTR [rax+0x8]
    0x229e7fe: add    rbx,0x8
    0x229e802: cmp    r15,rbx
    0x229e805: jne    229e7f0
    0x229e807: mov    rax,QWORD PTR [r14]
    0x229e80a: mov    QWORD PTR [r14+0x8],rax
    0x229e80e: pop    rbx
    0x229e80f: pop    r14
    0x229e811: pop    r15
    0x229e813: ret
    */
    xp2::unimplemented(0x229e7d0);
}

// XP2 pending 0x22b11c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b11c0: mov    esi,esi
    0x22b11c2: jmp    1f8d130 <std::__1::vector<GameCore::Definition::Building_BuildChargeProduction*, std::__1::allocator<GameCore::Definition::Building_BuildChargeProduction*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b11c0);
}

// XP2 pending 0x22b11e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::size() const {
    /* XP2 assembly
    0x22b11e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b11e4: sub    rax,QWORD PTR [rdi]
    0x22b11e7: shr    rax,0x3
    0x22b11eb: ret
    */
    xp2::unimplemented(0x22b11e0);
}

// XP2 pending 0x22b11f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::push_back(GameCore::Definition::Building_BuildChargeProduction * value) {
    /* XP2 assembly
    0x22b11f0: push   rax
    0x22b11f1: mov    QWORD PTR [rsp],rsi
    0x22b11f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22b11f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b11fd: jae    22b120d
    0x22b11ff: mov    rcx,QWORD PTR [rsp]
    0x22b1203: mov    QWORD PTR [rax],rcx
    0x22b1206: add    QWORD PTR [rdi+0x8],0x8
    0x22b120b: pop    rax
    0x22b120c: ret
    0x22b120d: mov    rsi,rsp
    0x22b1210: call   1fa5940 <void std::__1::vector<GameCore::Definition::Building_BuildChargeProduction*, std::__1::allocator<GameCore::Definition::Building_BuildChargeProduction*> >::__emplace_back_slow_path<GameCore::Definition::Building_BuildChargeProduction*>(GameCore::Definition::Building_BuildChargeProduction*&&)@plt>
    0x22b1215: pop    rax
    0x22b1216: ret
    */
    xp2::unimplemented(0x22b11f0);
}

// XP2 pending 0x231afd0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::begin() {
    /* XP2 assembly
    0x231afd0: mov    rax,QWORD PTR [rdi]
    0x231afd3: ret
    */
    xp2::unimplemented(0x231afd0);
}

// XP2 pending 0x231afe0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::end() {
    /* XP2 assembly
    0x231afe0: mov    rax,QWORD PTR [rdi+0x8]
    0x231afe4: ret
    */
    xp2::unimplemented(0x231afe0);
}

// XP2 pending 0x2d7ef00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::begin() const {
    /* XP2 assembly
    0x2d7ef00: mov    rax,QWORD PTR [rdi]
    0x2d7ef03: ret
    */
    xp2::unimplemented(0x2d7ef00);
}

// XP2 pending 0x2d7ef10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">>::end() const {
    /* XP2 assembly
    0x2d7ef10: mov    rax,QWORD PTR [rdi+0x8]
    0x2d7ef14: ret
    */
    xp2::unimplemented(0x2d7ef10);
}

// XP2 pending 0x22465d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22465d0: xorps  xmm0,xmm0
    0x22465d3: movups XMMWORD PTR [rdi],xmm0
    0x22465d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22465de: ret
    */
    xp2::unimplemented(0x22465d0);
}

// XP2 pending 0x2249c70
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249c70: push   rbx
    0x2249c71: mov    rbx,rdi
    0x2249c74: call   1ebbb70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::clear()@plt>
    0x2249c79: mov    rdi,rbx
    0x2249c7c: pop    rbx
    0x2249c7d: jmp    1ebb2c0 <std::__1::__vector_base<GameCore::Definition::Building_CitizenYieldChange*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249c70);
}

// XP2 pending 0x2284670
const GameCore::Definition::Building_CitizenYieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2284670: push   rbp
    0x2284671: push   r15
    0x2284673: push   r14
    0x2284675: push   rbx
    0x2284676: push   rax
    0x2284677: mov    r14d,esi
    0x228467a: mov    rbp,QWORD PTR [rdi]
    0x228467d: mov    r15,QWORD PTR [rdi+0x8]
    0x2284681: cmp    rbp,r15
    0x2284684: je     22846aa
    0x2284686: cs nop WORD PTR [rax+rax*1+0x0]
    0x2284690: mov    rbx,QWORD PTR [rbp+0x0]
    0x2284694: mov    rdi,rbx
    0x2284697: call   1eb1340 <GameCore::Definition::Building_CitizenYieldChange::GetDatabaseRowId() const@plt>
    0x228469c: cmp    eax,r14d
    0x228469f: je     22846ac
    0x22846a1: add    rbp,0x8
    0x22846a5: cmp    r15,rbp
    0x22846a8: jne    2284690
    0x22846aa: xor    ebx,ebx
    0x22846ac: mov    rax,rbx
    0x22846af: add    rsp,0x8
    0x22846b3: pop    rbx
    0x22846b4: pop    r14
    0x22846b6: pop    r15
    0x22846b8: pop    rbp
    0x22846b9: ret
    */
    xp2::unimplemented(0x2284670);
}

// XP2 pending 0x2287590
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::begin() {
    /* XP2 assembly
    0x2287590: mov    rax,QWORD PTR [rdi]
    0x2287593: ret
    */
    xp2::unimplemented(0x2287590);
}

// XP2 pending 0x22875a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::end() {
    /* XP2 assembly
    0x22875a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22875a4: ret
    */
    xp2::unimplemented(0x22875a0);
}

// XP2 pending 0x229e840
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::clear() {
    /* XP2 assembly
    0x229e840: push   r15
    0x229e842: push   r14
    0x229e844: push   rbx
    0x229e845: mov    r14,rdi
    0x229e848: mov    rbx,QWORD PTR [r14]
    0x229e84b: mov    r15,QWORD PTR [r14+0x8]
    0x229e84f: cmp    rbx,r15
    0x229e852: je     229e877
    0x229e854: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e860: mov    rdi,QWORD PTR [rbx]
    0x229e863: test   rdi,rdi
    0x229e866: je     229e86e
    0x229e868: mov    rax,QWORD PTR [rdi]
    0x229e86b: call   QWORD PTR [rax+0x8]
    0x229e86e: add    rbx,0x8
    0x229e872: cmp    r15,rbx
    0x229e875: jne    229e860
    0x229e877: mov    rax,QWORD PTR [r14]
    0x229e87a: mov    QWORD PTR [r14+0x8],rax
    0x229e87e: pop    rbx
    0x229e87f: pop    r14
    0x229e881: pop    r15
    0x229e883: ret
    */
    xp2::unimplemented(0x229e840);
}

// XP2 pending 0x22b14c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b14c0: mov    esi,esi
    0x22b14c2: jmp    1ef4ac0 <std::__1::vector<GameCore::Definition::Building_CitizenYieldChange*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b14c0);
}

// XP2 pending 0x22b14e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::size() const {
    /* XP2 assembly
    0x22b14e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b14e4: sub    rax,QWORD PTR [rdi]
    0x22b14e7: shr    rax,0x3
    0x22b14eb: ret
    */
    xp2::unimplemented(0x22b14e0);
}

// XP2 pending 0x22b14f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::push_back(GameCore::Definition::Building_CitizenYieldChange * value) {
    /* XP2 assembly
    0x22b14f0: push   rax
    0x22b14f1: mov    QWORD PTR [rsp],rsi
    0x22b14f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22b14f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b14fd: jae    22b150d
    0x22b14ff: mov    rcx,QWORD PTR [rsp]
    0x22b1503: mov    QWORD PTR [rax],rcx
    0x22b1506: add    QWORD PTR [rdi+0x8],0x8
    0x22b150b: pop    rax
    0x22b150c: ret
    0x22b150d: mov    rsi,rsp
    0x22b1510: call   1f59980 <void std::__1::vector<GameCore::Definition::Building_CitizenYieldChange*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Building_CitizenYieldChange*>(GameCore::Definition::Building_CitizenYieldChange*&&)@plt>
    0x22b1515: pop    rax
    0x22b1516: ret
    */
    xp2::unimplemented(0x22b14f0);
}

// XP2 pending 0x22465e0
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::DefinitionCollection() {
    /* XP2 assembly
    0x22465e0: xorps  xmm0,xmm0
    0x22465e3: movups XMMWORD PTR [rdi],xmm0
    0x22465e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22465ee: ret
    */
    xp2::unimplemented(0x22465e0);
}

// XP2 pending 0x2249c50
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249c50: push   rbx
    0x2249c51: mov    rbx,rdi
    0x2249c54: call   1e11660 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::clear()@plt>
    0x2249c59: mov    rdi,rbx
    0x2249c5c: pop    rbx
    0x2249c5d: jmp    1eb5f80 <std::__1::__vector_base<GameCore::Definition::Building_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249c50);
}

// XP2 pending 0x2284d40
const GameCore::Definition::Building_GreatPersonPoint * DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2284d40: push   rbp
    0x2284d41: push   r15
    0x2284d43: push   r14
    0x2284d45: push   rbx
    0x2284d46: push   rax
    0x2284d47: mov    r14d,esi
    0x2284d4a: mov    rbp,QWORD PTR [rdi]
    0x2284d4d: mov    r15,QWORD PTR [rdi+0x8]
    0x2284d51: cmp    rbp,r15
    0x2284d54: je     2284d7a
    0x2284d56: cs nop WORD PTR [rax+rax*1+0x0]
    0x2284d60: mov    rbx,QWORD PTR [rbp+0x0]
    0x2284d64: mov    rdi,rbx
    0x2284d67: call   1e153b0 <GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x2284d6c: cmp    eax,r14d
    0x2284d6f: je     2284d7c
    0x2284d71: add    rbp,0x8
    0x2284d75: cmp    r15,rbp
    0x2284d78: jne    2284d60
    0x2284d7a: xor    ebx,ebx
    0x2284d7c: mov    rax,rbx
    0x2284d7f: add    rsp,0x8
    0x2284d83: pop    rbx
    0x2284d84: pop    r14
    0x2284d86: pop    r15
    0x2284d88: pop    rbp
    0x2284d89: ret
    */
    xp2::unimplemented(0x2284d40);
}

// XP2 pending 0x22875e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::begin() {
    /* XP2 assembly
    0x22875e0: mov    rax,QWORD PTR [rdi]
    0x22875e3: ret
    */
    xp2::unimplemented(0x22875e0);
}

// XP2 pending 0x22875f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::end() {
    /* XP2 assembly
    0x22875f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22875f4: ret
    */
    xp2::unimplemented(0x22875f0);
}

// XP2 pending 0x229e8b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::clear() {
    /* XP2 assembly
    0x229e8b0: push   r15
    0x229e8b2: push   r14
    0x229e8b4: push   rbx
    0x229e8b5: mov    r14,rdi
    0x229e8b8: mov    rbx,QWORD PTR [r14]
    0x229e8bb: mov    r15,QWORD PTR [r14+0x8]
    0x229e8bf: cmp    rbx,r15
    0x229e8c2: je     229e8e7
    0x229e8c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e8d0: mov    rdi,QWORD PTR [rbx]
    0x229e8d3: test   rdi,rdi
    0x229e8d6: je     229e8de
    0x229e8d8: mov    rax,QWORD PTR [rdi]
    0x229e8db: call   QWORD PTR [rax+0x8]
    0x229e8de: add    rbx,0x8
    0x229e8e2: cmp    r15,rbx
    0x229e8e5: jne    229e8d0
    0x229e8e7: mov    rax,QWORD PTR [r14]
    0x229e8ea: mov    QWORD PTR [r14+0x8],rax
    0x229e8ee: pop    rbx
    0x229e8ef: pop    r14
    0x229e8f1: pop    r15
    0x229e8f3: ret
    */
    xp2::unimplemented(0x229e8b0);
}

// XP2 pending 0x22b17c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b17c0: mov    esi,esi
    0x22b17c2: jmp    1e29640 <std::__1::vector<GameCore::Definition::Building_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b17c0);
}

// XP2 pending 0x22b17e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::size() const {
    /* XP2 assembly
    0x22b17e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b17e4: sub    rax,QWORD PTR [rdi]
    0x22b17e7: shr    rax,0x3
    0x22b17eb: ret
    */
    xp2::unimplemented(0x22b17e0);
}

// XP2 pending 0x22b17f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::push_back(GameCore::Definition::Building_GreatPersonPoint * value) {
    /* XP2 assembly
    0x22b17f0: push   rax
    0x22b17f1: mov    QWORD PTR [rsp],rsi
    0x22b17f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22b17f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b17fd: jae    22b180d
    0x22b17ff: mov    rcx,QWORD PTR [rsp]
    0x22b1803: mov    QWORD PTR [rax],rcx
    0x22b1806: add    QWORD PTR [rdi+0x8],0x8
    0x22b180b: pop    rax
    0x22b180c: ret
    0x22b180d: mov    rsi,rsp
    0x22b1810: call   1f73ea0 <void std::__1::vector<GameCore::Definition::Building_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint*> >::__emplace_back_slow_path<GameCore::Definition::Building_GreatPersonPoint*>(GameCore::Definition::Building_GreatPersonPoint*&&)@plt>
    0x22b1815: pop    rax
    0x22b1816: ret
    */
    xp2::unimplemented(0x22b17f0);
}

// XP2 pending 0x2b14680
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::begin() const {
    /* XP2 assembly
    0x2b14680: mov    rax,QWORD PTR [rdi]
    0x2b14683: ret
    */
    xp2::unimplemented(0x2b14680);
}

// XP2 pending 0x2b14690
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::end() const {
    /* XP2 assembly
    0x2b14690: mov    rax,QWORD PTR [rdi+0x8]
    0x2b14694: ret
    */
    xp2::unimplemented(0x2b14690);
}

// XP2 pending 0x22465f0
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::DefinitionCollection() {
    /* XP2 assembly
    0x22465f0: xorps  xmm0,xmm0
    0x22465f3: movups XMMWORD PTR [rdi],xmm0
    0x22465f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22465fe: ret
    */
    xp2::unimplemented(0x22465f0);
}

// XP2 pending 0x2249c30
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249c30: push   rbx
    0x2249c31: mov    rbx,rdi
    0x2249c34: call   1f5e360 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::clear()@plt>
    0x2249c39: mov    rdi,rbx
    0x2249c3c: pop    rbx
    0x2249c3d: jmp    1ee78c0 <std::__1::__vector_base<GameCore::Definition::Building_GreatWork*, std::__1::allocator<GameCore::Definition::Building_GreatWork*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249c30);
}

// XP2 pending 0x22850c0
const GameCore::Definition::Building_GreatWork * DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22850c0: push   rbp
    0x22850c1: push   r15
    0x22850c3: push   r14
    0x22850c5: push   rbx
    0x22850c6: push   rax
    0x22850c7: mov    r14d,esi
    0x22850ca: mov    rbp,QWORD PTR [rdi]
    0x22850cd: mov    r15,QWORD PTR [rdi+0x8]
    0x22850d1: cmp    rbp,r15
    0x22850d4: je     22850fa
    0x22850d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22850e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22850e4: mov    rdi,rbx
    0x22850e7: call   1e5de10 <GameCore::Definition::Building_GreatWork::GetDatabaseRowId() const@plt>
    0x22850ec: cmp    eax,r14d
    0x22850ef: je     22850fc
    0x22850f1: add    rbp,0x8
    0x22850f5: cmp    r15,rbp
    0x22850f8: jne    22850e0
    0x22850fa: xor    ebx,ebx
    0x22850fc: mov    rax,rbx
    0x22850ff: add    rsp,0x8
    0x2285103: pop    rbx
    0x2285104: pop    r14
    0x2285106: pop    r15
    0x2285108: pop    rbp
    0x2285109: ret
    */
    xp2::unimplemented(0x22850c0);
}

// XP2 pending 0x22876c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::begin() {
    /* XP2 assembly
    0x22876c0: mov    rax,QWORD PTR [rdi]
    0x22876c3: ret
    */
    xp2::unimplemented(0x22876c0);
}

// XP2 pending 0x22876d0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::end() {
    /* XP2 assembly
    0x22876d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22876d4: ret
    */
    xp2::unimplemented(0x22876d0);
}

// XP2 pending 0x229e920
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::clear() {
    /* XP2 assembly
    0x229e920: push   r15
    0x229e922: push   r14
    0x229e924: push   rbx
    0x229e925: mov    r14,rdi
    0x229e928: mov    rbx,QWORD PTR [r14]
    0x229e92b: mov    r15,QWORD PTR [r14+0x8]
    0x229e92f: cmp    rbx,r15
    0x229e932: je     229e957
    0x229e934: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e940: mov    rdi,QWORD PTR [rbx]
    0x229e943: test   rdi,rdi
    0x229e946: je     229e94e
    0x229e948: mov    rax,QWORD PTR [rdi]
    0x229e94b: call   QWORD PTR [rax+0x8]
    0x229e94e: add    rbx,0x8
    0x229e952: cmp    r15,rbx
    0x229e955: jne    229e940
    0x229e957: mov    rax,QWORD PTR [r14]
    0x229e95a: mov    QWORD PTR [r14+0x8],rax
    0x229e95e: pop    rbx
    0x229e95f: pop    r14
    0x229e961: pop    r15
    0x229e963: ret
    */
    xp2::unimplemented(0x229e920);
}

// XP2 pending 0x22b1ac0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b1ac0: mov    esi,esi
    0x22b1ac2: jmp    1f90f10 <std::__1::vector<GameCore::Definition::Building_GreatWork*, std::__1::allocator<GameCore::Definition::Building_GreatWork*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b1ac0);
}

// XP2 pending 0x22b1ae0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::size() const {
    /* XP2 assembly
    0x22b1ae0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b1ae4: sub    rax,QWORD PTR [rdi]
    0x22b1ae7: shr    rax,0x3
    0x22b1aeb: ret
    */
    xp2::unimplemented(0x22b1ae0);
}

// XP2 pending 0x22b1af0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::push_back(GameCore::Definition::Building_GreatWork * value) {
    /* XP2 assembly
    0x22b1af0: push   rax
    0x22b1af1: mov    QWORD PTR [rsp],rsi
    0x22b1af5: mov    rax,QWORD PTR [rdi+0x8]
    0x22b1af9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b1afd: jae    22b1b0d
    0x22b1aff: mov    rcx,QWORD PTR [rsp]
    0x22b1b03: mov    QWORD PTR [rax],rcx
    0x22b1b06: add    QWORD PTR [rdi+0x8],0x8
    0x22b1b0b: pop    rax
    0x22b1b0c: ret
    0x22b1b0d: mov    rsi,rsp
    0x22b1b10: call   1f17490 <void std::__1::vector<GameCore::Definition::Building_GreatWork*, std::__1::allocator<GameCore::Definition::Building_GreatWork*> >::__emplace_back_slow_path<GameCore::Definition::Building_GreatWork*>(GameCore::Definition::Building_GreatWork*&&)@plt>
    0x22b1b15: pop    rax
    0x22b1b16: ret
    */
    xp2::unimplemented(0x22b1af0);
}

// XP2 pending 0x2246600
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246600: xorps  xmm0,xmm0
    0x2246603: movups XMMWORD PTR [rdi],xmm0
    0x2246606: mov    QWORD PTR [rdi+0x10],0x0
    0x224660e: ret
    */
    xp2::unimplemented(0x2246600);
}

// XP2 pending 0x2249c10
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249c10: push   rbx
    0x2249c11: mov    rbx,rdi
    0x2249c14: call   1f0d480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::clear()@plt>
    0x2249c19: mov    rdi,rbx
    0x2249c1c: pop    rbx
    0x2249c1d: jmp    1efca20 <std::__1::__vector_base<GameCore::Definition::Building_ResourceCost*, std::__1::allocator<GameCore::Definition::Building_ResourceCost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249c10);
}

// XP2 pending 0x2287a60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::begin() {
    /* XP2 assembly
    0x2287a60: mov    rax,QWORD PTR [rdi]
    0x2287a63: ret
    */
    xp2::unimplemented(0x2287a60);
}

// XP2 pending 0x2287a70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::end() {
    /* XP2 assembly
    0x2287a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2287a74: ret
    */
    xp2::unimplemented(0x2287a70);
}

// XP2 pending 0x229e990
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::clear() {
    /* XP2 assembly
    0x229e990: push   r15
    0x229e992: push   r14
    0x229e994: push   rbx
    0x229e995: mov    r14,rdi
    0x229e998: mov    rbx,QWORD PTR [r14]
    0x229e99b: mov    r15,QWORD PTR [r14+0x8]
    0x229e99f: cmp    rbx,r15
    0x229e9a2: je     229e9c7
    0x229e9a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e9b0: mov    rdi,QWORD PTR [rbx]
    0x229e9b3: test   rdi,rdi
    0x229e9b6: je     229e9be
    0x229e9b8: mov    rax,QWORD PTR [rdi]
    0x229e9bb: call   QWORD PTR [rax+0x8]
    0x229e9be: add    rbx,0x8
    0x229e9c2: cmp    r15,rbx
    0x229e9c5: jne    229e9b0
    0x229e9c7: mov    rax,QWORD PTR [r14]
    0x229e9ca: mov    QWORD PTR [r14+0x8],rax
    0x229e9ce: pop    rbx
    0x229e9cf: pop    r14
    0x229e9d1: pop    r15
    0x229e9d3: ret
    */
    xp2::unimplemented(0x229e990);
}

// XP2 pending 0x22b1dc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b1dc0: mov    esi,esi
    0x22b1dc2: jmp    1f8ee50 <std::__1::vector<GameCore::Definition::Building_ResourceCost*, std::__1::allocator<GameCore::Definition::Building_ResourceCost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b1dc0);
}

// XP2 pending 0x22b1de0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::size() const {
    /* XP2 assembly
    0x22b1de0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b1de4: sub    rax,QWORD PTR [rdi]
    0x22b1de7: shr    rax,0x3
    0x22b1deb: ret
    */
    xp2::unimplemented(0x22b1de0);
}

// XP2 pending 0x22b1df0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::push_back(GameCore::Definition::Building_ResourceCost * value) {
    /* XP2 assembly
    0x22b1df0: push   rax
    0x22b1df1: mov    QWORD PTR [rsp],rsi
    0x22b1df5: mov    rax,QWORD PTR [rdi+0x8]
    0x22b1df9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b1dfd: jae    22b1e0d
    0x22b1dff: mov    rcx,QWORD PTR [rsp]
    0x22b1e03: mov    QWORD PTR [rax],rcx
    0x22b1e06: add    QWORD PTR [rdi+0x8],0x8
    0x22b1e0b: pop    rax
    0x22b1e0c: ret
    0x22b1e0d: mov    rsi,rsp
    0x22b1e10: call   1e402e0 <void std::__1::vector<GameCore::Definition::Building_ResourceCost*, std::__1::allocator<GameCore::Definition::Building_ResourceCost*> >::__emplace_back_slow_path<GameCore::Definition::Building_ResourceCost*>(GameCore::Definition::Building_ResourceCost*&&)@plt>
    0x22b1e15: pop    rax
    0x22b1e16: ret
    */
    xp2::unimplemented(0x22b1df0);
}

// XP2 pending 0x2705cb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::begin() const {
    /* XP2 assembly
    0x2705cb0: mov    rax,QWORD PTR [rdi]
    0x2705cb3: ret
    */
    xp2::unimplemented(0x2705cb0);
}

// XP2 pending 0x2705cc0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">>::end() const {
    /* XP2 assembly
    0x2705cc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2705cc4: ret
    */
    xp2::unimplemented(0x2705cc0);
}

// XP2 pending 0x2246630
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246630: xorps  xmm0,xmm0
    0x2246633: movups XMMWORD PTR [rdi],xmm0
    0x2246636: mov    QWORD PTR [rdi+0x10],0x0
    0x224663e: ret
    */
    xp2::unimplemented(0x2246630);
}

// XP2 pending 0x2249bb0
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249bb0: push   rbx
    0x2249bb1: mov    rbx,rdi
    0x2249bb4: call   1e1b2f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::clear()@plt>
    0x2249bb9: mov    rdi,rbx
    0x2249bbc: pop    rbx
    0x2249bbd: jmp    1eec890 <std::__1::__vector_base<GameCore::Definition::Building_YieldChange*, std::__1::allocator<GameCore::Definition::Building_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249bb0);
}

// XP2 pending 0x22869a0
const GameCore::Definition::Building_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22869a0: push   rbp
    0x22869a1: push   r15
    0x22869a3: push   r14
    0x22869a5: push   rbx
    0x22869a6: push   rax
    0x22869a7: mov    r14d,esi
    0x22869aa: mov    rbp,QWORD PTR [rdi]
    0x22869ad: mov    r15,QWORD PTR [rdi+0x8]
    0x22869b1: cmp    rbp,r15
    0x22869b4: je     22869da
    0x22869b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22869c0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22869c4: mov    rdi,rbx
    0x22869c7: call   1ed7fa0 <GameCore::Definition::Building_YieldChange::GetDatabaseRowId() const@plt>
    0x22869cc: cmp    eax,r14d
    0x22869cf: je     22869dc
    0x22869d1: add    rbp,0x8
    0x22869d5: cmp    r15,rbp
    0x22869d8: jne    22869c0
    0x22869da: xor    ebx,ebx
    0x22869dc: mov    rax,rbx
    0x22869df: add    rsp,0x8
    0x22869e3: pop    rbx
    0x22869e4: pop    r14
    0x22869e6: pop    r15
    0x22869e8: pop    rbp
    0x22869e9: ret
    */
    xp2::unimplemented(0x22869a0);
}

// XP2 pending 0x2287be0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::begin() {
    /* XP2 assembly
    0x2287be0: mov    rax,QWORD PTR [rdi]
    0x2287be3: ret
    */
    xp2::unimplemented(0x2287be0);
}

// XP2 pending 0x2287bf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::end() {
    /* XP2 assembly
    0x2287bf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2287bf4: ret
    */
    xp2::unimplemented(0x2287bf0);
}

// XP2 pending 0x229eae0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::clear() {
    /* XP2 assembly
    0x229eae0: push   r15
    0x229eae2: push   r14
    0x229eae4: push   rbx
    0x229eae5: mov    r14,rdi
    0x229eae8: mov    rbx,QWORD PTR [r14]
    0x229eaeb: mov    r15,QWORD PTR [r14+0x8]
    0x229eaef: cmp    rbx,r15
    0x229eaf2: je     229eb17
    0x229eaf4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229eb00: mov    rdi,QWORD PTR [rbx]
    0x229eb03: test   rdi,rdi
    0x229eb06: je     229eb0e
    0x229eb08: mov    rax,QWORD PTR [rdi]
    0x229eb0b: call   QWORD PTR [rax+0x8]
    0x229eb0e: add    rbx,0x8
    0x229eb12: cmp    r15,rbx
    0x229eb15: jne    229eb00
    0x229eb17: mov    rax,QWORD PTR [r14]
    0x229eb1a: mov    QWORD PTR [r14+0x8],rax
    0x229eb1e: pop    rbx
    0x229eb1f: pop    r14
    0x229eb21: pop    r15
    0x229eb23: ret
    */
    xp2::unimplemented(0x229eae0);
}

// XP2 pending 0x22b3110
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b3110: mov    esi,esi
    0x22b3112: jmp    1f75a10 <std::__1::vector<GameCore::Definition::Building_YieldChange*, std::__1::allocator<GameCore::Definition::Building_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b3110);
}

// XP2 pending 0x22b3130
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::size() const {
    /* XP2 assembly
    0x22b3130: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3134: sub    rax,QWORD PTR [rdi]
    0x22b3137: shr    rax,0x3
    0x22b313b: ret
    */
    xp2::unimplemented(0x22b3130);
}

// XP2 pending 0x22b3140
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::push_back(GameCore::Definition::Building_YieldChange * value) {
    /* XP2 assembly
    0x22b3140: push   rax
    0x22b3141: mov    QWORD PTR [rsp],rsi
    0x22b3145: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3149: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b314d: jae    22b315d
    0x22b314f: mov    rcx,QWORD PTR [rsp]
    0x22b3153: mov    QWORD PTR [rax],rcx
    0x22b3156: add    QWORD PTR [rdi+0x8],0x8
    0x22b315b: pop    rax
    0x22b315c: ret
    0x22b315d: mov    rsi,rsp
    0x22b3160: call   1eb3760 <void std::__1::vector<GameCore::Definition::Building_YieldChange*, std::__1::allocator<GameCore::Definition::Building_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldChange*>(GameCore::Definition::Building_YieldChange*&&)@plt>
    0x22b3165: pop    rax
    0x22b3166: ret
    */
    xp2::unimplemented(0x22b3140);
}

// XP2 pending 0x2246640
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246640: xorps  xmm0,xmm0
    0x2246643: movups XMMWORD PTR [rdi],xmm0
    0x2246646: mov    QWORD PTR [rdi+0x10],0x0
    0x224664e: ret
    */
    xp2::unimplemented(0x2246640);
}

// XP2 pending 0x2249b90
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249b90: push   rbx
    0x2249b91: mov    rbx,rdi
    0x2249b94: call   1e9ac50 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::clear()@plt>
    0x2249b99: mov    rdi,rbx
    0x2249b9c: pop    rbx
    0x2249b9d: jmp    1e7a820 <std::__1::__vector_base<GameCore::Definition::Building_YieldChangeBonusWithPower*, std::__1::allocator<GameCore::Definition::Building_YieldChangeBonusWithPower*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249b90);
}

// XP2 pending 0x2287c30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::begin() {
    /* XP2 assembly
    0x2287c30: mov    rax,QWORD PTR [rdi]
    0x2287c33: ret
    */
    xp2::unimplemented(0x2287c30);
}

// XP2 pending 0x2287c40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::end() {
    /* XP2 assembly
    0x2287c40: mov    rax,QWORD PTR [rdi+0x8]
    0x2287c44: ret
    */
    xp2::unimplemented(0x2287c40);
}

// XP2 pending 0x229eb50
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::clear() {
    /* XP2 assembly
    0x229eb50: push   r15
    0x229eb52: push   r14
    0x229eb54: push   rbx
    0x229eb55: mov    r14,rdi
    0x229eb58: mov    rbx,QWORD PTR [r14]
    0x229eb5b: mov    r15,QWORD PTR [r14+0x8]
    0x229eb5f: cmp    rbx,r15
    0x229eb62: je     229eb87
    0x229eb64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229eb70: mov    rdi,QWORD PTR [rbx]
    0x229eb73: test   rdi,rdi
    0x229eb76: je     229eb7e
    0x229eb78: mov    rax,QWORD PTR [rdi]
    0x229eb7b: call   QWORD PTR [rax+0x8]
    0x229eb7e: add    rbx,0x8
    0x229eb82: cmp    r15,rbx
    0x229eb85: jne    229eb70
    0x229eb87: mov    rax,QWORD PTR [r14]
    0x229eb8a: mov    QWORD PTR [r14+0x8],rax
    0x229eb8e: pop    rbx
    0x229eb8f: pop    r14
    0x229eb91: pop    r15
    0x229eb93: ret
    */
    xp2::unimplemented(0x229eb50);
}

// XP2 pending 0x22b3410
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b3410: mov    esi,esi
    0x22b3412: jmp    1f13880 <std::__1::vector<GameCore::Definition::Building_YieldChangeBonusWithPower*, std::__1::allocator<GameCore::Definition::Building_YieldChangeBonusWithPower*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b3410);
}

// XP2 pending 0x22b3430
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::size() const {
    /* XP2 assembly
    0x22b3430: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3434: sub    rax,QWORD PTR [rdi]
    0x22b3437: shr    rax,0x3
    0x22b343b: ret
    */
    xp2::unimplemented(0x22b3430);
}

// XP2 pending 0x22b3440
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::push_back(GameCore::Definition::Building_YieldChangeBonusWithPower * value) {
    /* XP2 assembly
    0x22b3440: push   rax
    0x22b3441: mov    QWORD PTR [rsp],rsi
    0x22b3445: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3449: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b344d: jae    22b345d
    0x22b344f: mov    rcx,QWORD PTR [rsp]
    0x22b3453: mov    QWORD PTR [rax],rcx
    0x22b3456: add    QWORD PTR [rdi+0x8],0x8
    0x22b345b: pop    rax
    0x22b345c: ret
    0x22b345d: mov    rsi,rsp
    0x22b3460: call   1f13d70 <void std::__1::vector<GameCore::Definition::Building_YieldChangeBonusWithPower*, std::__1::allocator<GameCore::Definition::Building_YieldChangeBonusWithPower*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldChangeBonusWithPower*>(GameCore::Definition::Building_YieldChangeBonusWithPower*&&)@plt>
    0x22b3465: pop    rax
    0x22b3466: ret
    */
    xp2::unimplemented(0x22b3440);
}

// XP2 pending 0x289c2f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::begin() const {
    /* XP2 assembly
    0x289c2f0: mov    rax,QWORD PTR [rdi]
    0x289c2f3: ret
    */
    xp2::unimplemented(0x289c2f0);
}

// XP2 pending 0x289c300
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">>::end() const {
    /* XP2 assembly
    0x289c300: mov    rax,QWORD PTR [rdi+0x8]
    0x289c304: ret
    */
    xp2::unimplemented(0x289c300);
}

// XP2 pending 0x2246650
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246650: xorps  xmm0,xmm0
    0x2246653: movups XMMWORD PTR [rdi],xmm0
    0x2246656: mov    QWORD PTR [rdi+0x10],0x0
    0x224665e: ret
    */
    xp2::unimplemented(0x2246650);
}

// XP2 pending 0x2249b70
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249b70: push   rbx
    0x2249b71: mov    rbx,rdi
    0x2249b74: call   1f60540 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::clear()@plt>
    0x2249b79: mov    rdi,rbx
    0x2249b7c: pop    rbx
    0x2249b7d: jmp    1f36180 <std::__1::__vector_base<GameCore::Definition::Building_YieldDistrictCopy*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249b70);
}

// XP2 pending 0x2286d20
const GameCore::Definition::Building_YieldDistrictCopy * DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2286d20: push   rbp
    0x2286d21: push   r15
    0x2286d23: push   r14
    0x2286d25: push   rbx
    0x2286d26: push   rax
    0x2286d27: mov    r14d,esi
    0x2286d2a: mov    rbp,QWORD PTR [rdi]
    0x2286d2d: mov    r15,QWORD PTR [rdi+0x8]
    0x2286d31: cmp    rbp,r15
    0x2286d34: je     2286d5a
    0x2286d36: cs nop WORD PTR [rax+rax*1+0x0]
    0x2286d40: mov    rbx,QWORD PTR [rbp+0x0]
    0x2286d44: mov    rdi,rbx
    0x2286d47: call   1e29ad0 <GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const@plt>
    0x2286d4c: cmp    eax,r14d
    0x2286d4f: je     2286d5c
    0x2286d51: add    rbp,0x8
    0x2286d55: cmp    r15,rbp
    0x2286d58: jne    2286d40
    0x2286d5a: xor    ebx,ebx
    0x2286d5c: mov    rax,rbx
    0x2286d5f: add    rsp,0x8
    0x2286d63: pop    rbx
    0x2286d64: pop    r14
    0x2286d66: pop    r15
    0x2286d68: pop    rbp
    0x2286d69: ret
    */
    xp2::unimplemented(0x2286d20);
}

// XP2 pending 0x2287c90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::begin() {
    /* XP2 assembly
    0x2287c90: mov    rax,QWORD PTR [rdi]
    0x2287c93: ret
    */
    xp2::unimplemented(0x2287c90);
}

// XP2 pending 0x2287ca0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::end() {
    /* XP2 assembly
    0x2287ca0: mov    rax,QWORD PTR [rdi+0x8]
    0x2287ca4: ret
    */
    xp2::unimplemented(0x2287ca0);
}

// XP2 pending 0x229ebc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::clear() {
    /* XP2 assembly
    0x229ebc0: push   r15
    0x229ebc2: push   r14
    0x229ebc4: push   rbx
    0x229ebc5: mov    r14,rdi
    0x229ebc8: mov    rbx,QWORD PTR [r14]
    0x229ebcb: mov    r15,QWORD PTR [r14+0x8]
    0x229ebcf: cmp    rbx,r15
    0x229ebd2: je     229ebf7
    0x229ebd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ebe0: mov    rdi,QWORD PTR [rbx]
    0x229ebe3: test   rdi,rdi
    0x229ebe6: je     229ebee
    0x229ebe8: mov    rax,QWORD PTR [rdi]
    0x229ebeb: call   QWORD PTR [rax+0x8]
    0x229ebee: add    rbx,0x8
    0x229ebf2: cmp    r15,rbx
    0x229ebf5: jne    229ebe0
    0x229ebf7: mov    rax,QWORD PTR [r14]
    0x229ebfa: mov    QWORD PTR [r14+0x8],rax
    0x229ebfe: pop    rbx
    0x229ebff: pop    r14
    0x229ec01: pop    r15
    0x229ec03: ret
    */
    xp2::unimplemented(0x229ebc0);
}

// XP2 pending 0x22b3710
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b3710: mov    esi,esi
    0x22b3712: jmp    1e9c140 <std::__1::vector<GameCore::Definition::Building_YieldDistrictCopy*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b3710);
}

// XP2 pending 0x22b3730
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::size() const {
    /* XP2 assembly
    0x22b3730: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3734: sub    rax,QWORD PTR [rdi]
    0x22b3737: shr    rax,0x3
    0x22b373b: ret
    */
    xp2::unimplemented(0x22b3730);
}

// XP2 pending 0x22b3740
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::push_back(GameCore::Definition::Building_YieldDistrictCopy * value) {
    /* XP2 assembly
    0x22b3740: push   rax
    0x22b3741: mov    QWORD PTR [rsp],rsi
    0x22b3745: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3749: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b374d: jae    22b375d
    0x22b374f: mov    rcx,QWORD PTR [rsp]
    0x22b3753: mov    QWORD PTR [rax],rcx
    0x22b3756: add    QWORD PTR [rdi+0x8],0x8
    0x22b375b: pop    rax
    0x22b375c: ret
    0x22b375d: mov    rsi,rsp
    0x22b3760: call   1fb8730 <void std::__1::vector<GameCore::Definition::Building_YieldDistrictCopy*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldDistrictCopy*>(GameCore::Definition::Building_YieldDistrictCopy*&&)@plt>
    0x22b3765: pop    rax
    0x22b3766: ret
    */
    xp2::unimplemented(0x22b3740);
}

// XP2 pending 0x2246660
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246660: xorps  xmm0,xmm0
    0x2246663: movups XMMWORD PTR [rdi],xmm0
    0x2246666: mov    QWORD PTR [rdi+0x10],0x0
    0x224666e: ret
    */
    xp2::unimplemented(0x2246660);
}

// XP2 pending 0x2249b50
DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249b50: push   rbx
    0x2249b51: mov    rbx,rdi
    0x2249b54: call   1eb2d40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::clear()@plt>
    0x2249b59: mov    rdi,rbx
    0x2249b5c: pop    rbx
    0x2249b5d: jmp    1f392e0 <std::__1::__vector_base<GameCore::Definition::Building_YieldPerEra*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249b50);
}

// XP2 pending 0x22870a0
const GameCore::Definition::Building_YieldPerEra * DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22870a0: push   rbp
    0x22870a1: push   r15
    0x22870a3: push   r14
    0x22870a5: push   rbx
    0x22870a6: push   rax
    0x22870a7: mov    r14d,esi
    0x22870aa: mov    rbp,QWORD PTR [rdi]
    0x22870ad: mov    r15,QWORD PTR [rdi+0x8]
    0x22870b1: cmp    rbp,r15
    0x22870b4: je     22870da
    0x22870b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22870c0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22870c4: mov    rdi,rbx
    0x22870c7: call   1e516a0 <GameCore::Definition::Building_YieldPerEra::GetDatabaseRowId() const@plt>
    0x22870cc: cmp    eax,r14d
    0x22870cf: je     22870dc
    0x22870d1: add    rbp,0x8
    0x22870d5: cmp    r15,rbp
    0x22870d8: jne    22870c0
    0x22870da: xor    ebx,ebx
    0x22870dc: mov    rax,rbx
    0x22870df: add    rsp,0x8
    0x22870e3: pop    rbx
    0x22870e4: pop    r14
    0x22870e6: pop    r15
    0x22870e8: pop    rbp
    0x22870e9: ret
    */
    xp2::unimplemented(0x22870a0);
}

// XP2 pending 0x229ec30
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::clear() {
    /* XP2 assembly
    0x229ec30: push   r15
    0x229ec32: push   r14
    0x229ec34: push   rbx
    0x229ec35: mov    r14,rdi
    0x229ec38: mov    rbx,QWORD PTR [r14]
    0x229ec3b: mov    r15,QWORD PTR [r14+0x8]
    0x229ec3f: cmp    rbx,r15
    0x229ec42: je     229ec67
    0x229ec44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ec50: mov    rdi,QWORD PTR [rbx]
    0x229ec53: test   rdi,rdi
    0x229ec56: je     229ec5e
    0x229ec58: mov    rax,QWORD PTR [rdi]
    0x229ec5b: call   QWORD PTR [rax+0x8]
    0x229ec5e: add    rbx,0x8
    0x229ec62: cmp    r15,rbx
    0x229ec65: jne    229ec50
    0x229ec67: mov    rax,QWORD PTR [r14]
    0x229ec6a: mov    QWORD PTR [r14+0x8],rax
    0x229ec6e: pop    rbx
    0x229ec6f: pop    r14
    0x229ec71: pop    r15
    0x229ec73: ret
    */
    xp2::unimplemented(0x229ec30);
}

// XP2 pending 0x22b3a10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b3a10: mov    esi,esi
    0x22b3a12: jmp    1e75ff0 <std::__1::vector<GameCore::Definition::Building_YieldPerEra*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b3a10);
}

// XP2 pending 0x22b3a30
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::size() const {
    /* XP2 assembly
    0x22b3a30: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3a34: sub    rax,QWORD PTR [rdi]
    0x22b3a37: shr    rax,0x3
    0x22b3a3b: ret
    */
    xp2::unimplemented(0x22b3a30);
}

// XP2 pending 0x22b3a40
void DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::push_back(GameCore::Definition::Building_YieldPerEra * value) {
    /* XP2 assembly
    0x22b3a40: push   rax
    0x22b3a41: mov    QWORD PTR [rsp],rsi
    0x22b3a45: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3a49: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b3a4d: jae    22b3a5d
    0x22b3a4f: mov    rcx,QWORD PTR [rsp]
    0x22b3a53: mov    QWORD PTR [rax],rcx
    0x22b3a56: add    QWORD PTR [rdi+0x8],0x8
    0x22b3a5b: pop    rax
    0x22b3a5c: ret
    0x22b3a5d: mov    rsi,rsp
    0x22b3a60: call   1e3a6d0 <void std::__1::vector<GameCore::Definition::Building_YieldPerEra*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldPerEra*>(GameCore::Definition::Building_YieldPerEra*&&)@plt>
    0x22b3a65: pop    rax
    0x22b3a66: ret
    */
    xp2::unimplemented(0x22b3a40);
}

// XP2 pending 0x231b0f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::begin() {
    /* XP2 assembly
    0x231b0f0: mov    rax,QWORD PTR [rdi]
    0x231b0f3: ret
    */
    xp2::unimplemented(0x231b0f0);
}

// XP2 pending 0x231b100
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::end() {
    /* XP2 assembly
    0x231b100: mov    rax,QWORD PTR [rdi+0x8]
    0x231b104: ret
    */
    xp2::unimplemented(0x231b100);
}

// XP2 pending 0x289c380
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::begin() const {
    /* XP2 assembly
    0x289c380: mov    rax,QWORD PTR [rdi]
    0x289c383: ret
    */
    xp2::unimplemented(0x289c380);
}

// XP2 pending 0x289c390
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::end() const {
    /* XP2 assembly
    0x289c390: mov    rax,QWORD PTR [rdi+0x8]
    0x289c394: ret
    */
    xp2::unimplemented(0x289c390);
}

// XP2 pending 0x22466c0
DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::DefinitionCollection() {
    /* XP2 assembly
    0x22466c0: xorps  xmm0,xmm0
    0x22466c3: movups XMMWORD PTR [rdi],xmm0
    0x22466c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22466ce: ret
    */
    xp2::unimplemented(0x22466c0);
}

// XP2 pending 0x2249a90
DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249a90: push   rbx
    0x2249a91: mov    rbx,rdi
    0x2249a94: call   1e62850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::clear()@plt>
    0x2249a99: mov    rdi,rbx
    0x2249a9c: pop    rbx
    0x2249a9d: jmp    1e00120 <std::__1::__vector_base<GameCore::Definition::CityName*, std::__1::allocator<GameCore::Definition::CityName*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249a90);
}

// XP2 pending 0x2289a90
const GameCore::Definition::CityName * DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2289a90: push   rbp
    0x2289a91: push   r15
    0x2289a93: push   r14
    0x2289a95: push   rbx
    0x2289a96: push   rax
    0x2289a97: mov    r14d,esi
    0x2289a9a: mov    rbp,QWORD PTR [rdi]
    0x2289a9d: mov    r15,QWORD PTR [rdi+0x8]
    0x2289aa1: cmp    rbp,r15
    0x2289aa4: je     2289aca
    0x2289aa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2289ab0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2289ab4: mov    rdi,rbx
    0x2289ab7: call   1f53c00 <GameCore::Definition::CityName::GetDatabaseRowId() const@plt>
    0x2289abc: cmp    eax,r14d
    0x2289abf: je     2289acc
    0x2289ac1: add    rbp,0x8
    0x2289ac5: cmp    r15,rbp
    0x2289ac8: jne    2289ab0
    0x2289aca: xor    ebx,ebx
    0x2289acc: mov    rax,rbx
    0x2289acf: add    rsp,0x8
    0x2289ad3: pop    rbx
    0x2289ad4: pop    r14
    0x2289ad6: pop    r15
    0x2289ad8: pop    rbp
    0x2289ad9: ret
    */
    xp2::unimplemented(0x2289a90);
}

// XP2 pending 0x229eed0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::clear() {
    /* XP2 assembly
    0x229eed0: push   r15
    0x229eed2: push   r14
    0x229eed4: push   rbx
    0x229eed5: mov    r14,rdi
    0x229eed8: mov    rbx,QWORD PTR [r14]
    0x229eedb: mov    r15,QWORD PTR [r14+0x8]
    0x229eedf: cmp    rbx,r15
    0x229eee2: je     229ef07
    0x229eee4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229eef0: mov    rdi,QWORD PTR [rbx]
    0x229eef3: test   rdi,rdi
    0x229eef6: je     229eefe
    0x229eef8: mov    rax,QWORD PTR [rdi]
    0x229eefb: call   QWORD PTR [rax+0x8]
    0x229eefe: add    rbx,0x8
    0x229ef02: cmp    r15,rbx
    0x229ef05: jne    229eef0
    0x229ef07: mov    rax,QWORD PTR [r14]
    0x229ef0a: mov    QWORD PTR [r14+0x8],rax
    0x229ef0e: pop    rbx
    0x229ef0f: pop    r14
    0x229ef11: pop    r15
    0x229ef13: ret
    */
    xp2::unimplemented(0x229eed0);
}

// XP2 pending 0x22b5b90
void DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b5b90: mov    esi,esi
    0x22b5b92: jmp    1e80850 <std::__1::vector<GameCore::Definition::CityName*, std::__1::allocator<GameCore::Definition::CityName*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b5b90);
}

// XP2 pending 0x22b5bb0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::size() const {
    /* XP2 assembly
    0x22b5bb0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b5bb4: sub    rax,QWORD PTR [rdi]
    0x22b5bb7: shr    rax,0x3
    0x22b5bbb: ret
    */
    xp2::unimplemented(0x22b5bb0);
}

// XP2 pending 0x22b5bc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::push_back(GameCore::Definition::CityName * value) {
    /* XP2 assembly
    0x22b5bc0: push   rax
    0x22b5bc1: mov    QWORD PTR [rsp],rsi
    0x22b5bc5: mov    rax,QWORD PTR [rdi+0x8]
    0x22b5bc9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b5bcd: jae    22b5bdd
    0x22b5bcf: mov    rcx,QWORD PTR [rsp]
    0x22b5bd3: mov    QWORD PTR [rax],rcx
    0x22b5bd6: add    QWORD PTR [rdi+0x8],0x8
    0x22b5bdb: pop    rax
    0x22b5bdc: ret
    0x22b5bdd: mov    rsi,rsp
    0x22b5be0: call   1fadf90 <void std::__1::vector<GameCore::Definition::CityName*, std::__1::allocator<GameCore::Definition::CityName*> >::__emplace_back_slow_path<GameCore::Definition::CityName*>(GameCore::Definition::CityName*&&)@plt>
    0x22b5be5: pop    rax
    0x22b5be6: ret
    */
    xp2::unimplemented(0x22b5bc0);
}

// XP2 pending 0x231b240
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::begin() {
    /* XP2 assembly
    0x231b240: mov    rax,QWORD PTR [rdi]
    0x231b243: ret
    */
    xp2::unimplemented(0x231b240);
}

// XP2 pending 0x231b250
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">>::end() {
    /* XP2 assembly
    0x231b250: mov    rax,QWORD PTR [rdi+0x8]
    0x231b254: ret
    */
    xp2::unimplemented(0x231b250);
}

// XP2 pending 0x22466f0
DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x22466f0: xorps  xmm0,xmm0
    0x22466f3: movups XMMWORD PTR [rdi],xmm0
    0x22466f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22466fe: ret
    */
    xp2::unimplemented(0x22466f0);
}

// XP2 pending 0x2249a30
DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249a30: push   rbx
    0x2249a31: mov    rbx,rdi
    0x2249a34: call   1e9d740 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::clear()@plt>
    0x2249a39: mov    rdi,rbx
    0x2249a3c: pop    rbx
    0x2249a3d: jmp    1dff470 <std::__1::__vector_base<GameCore::Definition::CivicPrereq*, std::__1::allocator<GameCore::Definition::CivicPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249a30);
}

// XP2 pending 0x2288ed0
const GameCore::Definition::CivicPrereq * DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2288ed0: push   rbp
    0x2288ed1: push   r15
    0x2288ed3: push   r14
    0x2288ed5: push   rbx
    0x2288ed6: push   rax
    0x2288ed7: mov    r14d,esi
    0x2288eda: mov    rbp,QWORD PTR [rdi]
    0x2288edd: mov    r15,QWORD PTR [rdi+0x8]
    0x2288ee1: cmp    rbp,r15
    0x2288ee4: je     2288f0a
    0x2288ee6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2288ef0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2288ef4: mov    rdi,rbx
    0x2288ef7: call   1ea0670 <GameCore::Definition::CivicPrereq::GetDatabaseRowId() const@plt>
    0x2288efc: cmp    eax,r14d
    0x2288eff: je     2288f0c
    0x2288f01: add    rbp,0x8
    0x2288f05: cmp    r15,rbp
    0x2288f08: jne    2288ef0
    0x2288f0a: xor    ebx,ebx
    0x2288f0c: mov    rax,rbx
    0x2288f0f: add    rsp,0x8
    0x2288f13: pop    rbx
    0x2288f14: pop    r14
    0x2288f16: pop    r15
    0x2288f18: pop    rbp
    0x2288f19: ret
    */
    xp2::unimplemented(0x2288ed0);
}

// XP2 pending 0x2289600
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::begin() {
    /* XP2 assembly
    0x2289600: mov    rax,QWORD PTR [rdi]
    0x2289603: ret
    */
    xp2::unimplemented(0x2289600);
}

// XP2 pending 0x2289610
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::end() {
    /* XP2 assembly
    0x2289610: mov    rax,QWORD PTR [rdi+0x8]
    0x2289614: ret
    */
    xp2::unimplemented(0x2289610);
}

// XP2 pending 0x229f020
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::clear() {
    /* XP2 assembly
    0x229f020: push   r15
    0x229f022: push   r14
    0x229f024: push   rbx
    0x229f025: mov    r14,rdi
    0x229f028: mov    rbx,QWORD PTR [r14]
    0x229f02b: mov    r15,QWORD PTR [r14+0x8]
    0x229f02f: cmp    rbx,r15
    0x229f032: je     229f057
    0x229f034: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f040: mov    rdi,QWORD PTR [rbx]
    0x229f043: test   rdi,rdi
    0x229f046: je     229f04e
    0x229f048: mov    rax,QWORD PTR [rdi]
    0x229f04b: call   QWORD PTR [rax+0x8]
    0x229f04e: add    rbx,0x8
    0x229f052: cmp    r15,rbx
    0x229f055: jne    229f040
    0x229f057: mov    rax,QWORD PTR [r14]
    0x229f05a: mov    QWORD PTR [r14+0x8],rax
    0x229f05e: pop    rbx
    0x229f05f: pop    r14
    0x229f061: pop    r15
    0x229f063: ret
    */
    xp2::unimplemented(0x229f020);
}

// XP2 pending 0x22b6ed0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b6ed0: mov    esi,esi
    0x22b6ed2: jmp    1f50520 <std::__1::vector<GameCore::Definition::CivicPrereq*, std::__1::allocator<GameCore::Definition::CivicPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b6ed0);
}

// XP2 pending 0x22b6ef0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::size() const {
    /* XP2 assembly
    0x22b6ef0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b6ef4: sub    rax,QWORD PTR [rdi]
    0x22b6ef7: shr    rax,0x3
    0x22b6efb: ret
    */
    xp2::unimplemented(0x22b6ef0);
}

// XP2 pending 0x22b6f00
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::push_back(GameCore::Definition::CivicPrereq * value) {
    /* XP2 assembly
    0x22b6f00: push   rax
    0x22b6f01: mov    QWORD PTR [rsp],rsi
    0x22b6f05: mov    rax,QWORD PTR [rdi+0x8]
    0x22b6f09: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b6f0d: jae    22b6f1d
    0x22b6f0f: mov    rcx,QWORD PTR [rsp]
    0x22b6f13: mov    QWORD PTR [rax],rcx
    0x22b6f16: add    QWORD PTR [rdi+0x8],0x8
    0x22b6f1b: pop    rax
    0x22b6f1c: ret
    0x22b6f1d: mov    rsi,rsp
    0x22b6f20: call   1e2a140 <void std::__1::vector<GameCore::Definition::CivicPrereq*, std::__1::allocator<GameCore::Definition::CivicPrereq*> >::__emplace_back_slow_path<GameCore::Definition::CivicPrereq*>(GameCore::Definition::CivicPrereq*&&)@plt>
    0x22b6f25: pop    rax
    0x22b6f26: ret
    */
    xp2::unimplemented(0x22b6f00);
}

// XP2 pending 0x2246700
DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246700: xorps  xmm0,xmm0
    0x2246703: movups XMMWORD PTR [rdi],xmm0
    0x2246706: mov    QWORD PTR [rdi+0x10],0x0
    0x224670e: ret
    */
    xp2::unimplemented(0x2246700);
}

// XP2 pending 0x2249a10
DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249a10: push   rbx
    0x2249a11: mov    rbx,rdi
    0x2249a14: call   1e0d090 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::clear()@plt>
    0x2249a19: mov    rdi,rbx
    0x2249a1c: pop    rbx
    0x2249a1d: jmp    1ea7a90 <std::__1::__vector_base<GameCore::Definition::CivicRandomCost*, std::__1::allocator<GameCore::Definition::CivicRandomCost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249a10);
}

// XP2 pending 0x2289680
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::begin() {
    /* XP2 assembly
    0x2289680: mov    rax,QWORD PTR [rdi]
    0x2289683: ret
    */
    xp2::unimplemented(0x2289680);
}

// XP2 pending 0x2289690
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::end() {
    /* XP2 assembly
    0x2289690: mov    rax,QWORD PTR [rdi+0x8]
    0x2289694: ret
    */
    xp2::unimplemented(0x2289690);
}

// XP2 pending 0x229f090
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::clear() {
    /* XP2 assembly
    0x229f090: push   r15
    0x229f092: push   r14
    0x229f094: push   rbx
    0x229f095: mov    r14,rdi
    0x229f098: mov    rbx,QWORD PTR [r14]
    0x229f09b: mov    r15,QWORD PTR [r14+0x8]
    0x229f09f: cmp    rbx,r15
    0x229f0a2: je     229f0c7
    0x229f0a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f0b0: mov    rdi,QWORD PTR [rbx]
    0x229f0b3: test   rdi,rdi
    0x229f0b6: je     229f0be
    0x229f0b8: mov    rax,QWORD PTR [rdi]
    0x229f0bb: call   QWORD PTR [rax+0x8]
    0x229f0be: add    rbx,0x8
    0x229f0c2: cmp    r15,rbx
    0x229f0c5: jne    229f0b0
    0x229f0c7: mov    rax,QWORD PTR [r14]
    0x229f0ca: mov    QWORD PTR [r14+0x8],rax
    0x229f0ce: pop    rbx
    0x229f0cf: pop    r14
    0x229f0d1: pop    r15
    0x229f0d3: ret
    */
    xp2::unimplemented(0x229f090);
}

// XP2 pending 0x22b71d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b71d0: mov    esi,esi
    0x22b71d2: jmp    1e34bd0 <std::__1::vector<GameCore::Definition::CivicRandomCost*, std::__1::allocator<GameCore::Definition::CivicRandomCost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b71d0);
}

// XP2 pending 0x22b71f0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::size() const {
    /* XP2 assembly
    0x22b71f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b71f4: sub    rax,QWORD PTR [rdi]
    0x22b71f7: shr    rax,0x3
    0x22b71fb: ret
    */
    xp2::unimplemented(0x22b71f0);
}

// XP2 pending 0x22b7200
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::push_back(GameCore::Definition::CivicRandomCost * value) {
    /* XP2 assembly
    0x22b7200: push   rax
    0x22b7201: mov    QWORD PTR [rsp],rsi
    0x22b7205: mov    rax,QWORD PTR [rdi+0x8]
    0x22b7209: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b720d: jae    22b721d
    0x22b720f: mov    rcx,QWORD PTR [rsp]
    0x22b7213: mov    QWORD PTR [rax],rcx
    0x22b7216: add    QWORD PTR [rdi+0x8],0x8
    0x22b721b: pop    rax
    0x22b721c: ret
    0x22b721d: mov    rsi,rsp
    0x22b7220: call   1e6f6a0 <void std::__1::vector<GameCore::Definition::CivicRandomCost*, std::__1::allocator<GameCore::Definition::CivicRandomCost*> >::__emplace_back_slow_path<GameCore::Definition::CivicRandomCost*>(GameCore::Definition::CivicRandomCost*&&)@plt>
    0x22b7225: pop    rax
    0x22b7226: ret
    */
    xp2::unimplemented(0x22b7200);
}

// XP2 pending 0x297aca0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::begin() const {
    /* XP2 assembly
    0x297aca0: mov    rax,QWORD PTR [rdi]
    0x297aca3: ret
    */
    xp2::unimplemented(0x297aca0);
}

// XP2 pending 0x297acb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">>::end() const {
    /* XP2 assembly
    0x297acb0: mov    rax,QWORD PTR [rdi+0x8]
    0x297acb4: ret
    */
    xp2::unimplemented(0x297acb0);
}

// XP2 pending 0x2246720
DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246720: xorps  xmm0,xmm0
    0x2246723: movups XMMWORD PTR [rdi],xmm0
    0x2246726: mov    QWORD PTR [rdi+0x10],0x0
    0x224672e: ret
    */
    xp2::unimplemented(0x2246720);
}

// XP2 pending 0x22499d0
DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22499d0: push   rbx
    0x22499d1: mov    rbx,rdi
    0x22499d4: call   1edb5e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::clear()@plt>
    0x22499d9: mov    rdi,rbx
    0x22499dc: pop    rbx
    0x22499dd: jmp    1f8daf0 <std::__1::__vector_base<GameCore::Definition::CivilizationCitizenName*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22499d0);
}

// XP2 pending 0x2289710
const GameCore::Definition::CivilizationCitizenName * DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2289710: push   rbp
    0x2289711: push   r15
    0x2289713: push   r14
    0x2289715: push   rbx
    0x2289716: push   rax
    0x2289717: mov    r14d,esi
    0x228971a: mov    rbp,QWORD PTR [rdi]
    0x228971d: mov    r15,QWORD PTR [rdi+0x8]
    0x2289721: cmp    rbp,r15
    0x2289724: je     228974a
    0x2289726: cs nop WORD PTR [rax+rax*1+0x0]
    0x2289730: mov    rbx,QWORD PTR [rbp+0x0]
    0x2289734: mov    rdi,rbx
    0x2289737: call   1e1ecb0 <GameCore::Definition::CivilizationCitizenName::GetDatabaseRowId() const@plt>
    0x228973c: cmp    eax,r14d
    0x228973f: je     228974c
    0x2289741: add    rbp,0x8
    0x2289745: cmp    r15,rbp
    0x2289748: jne    2289730
    0x228974a: xor    ebx,ebx
    0x228974c: mov    rax,rbx
    0x228974f: add    rsp,0x8
    0x2289753: pop    rbx
    0x2289754: pop    r14
    0x2289756: pop    r15
    0x2289758: pop    rbp
    0x2289759: ret
    */
    xp2::unimplemented(0x2289710);
}

// XP2 pending 0x229f170
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::clear() {
    /* XP2 assembly
    0x229f170: push   r15
    0x229f172: push   r14
    0x229f174: push   rbx
    0x229f175: mov    r14,rdi
    0x229f178: mov    rbx,QWORD PTR [r14]
    0x229f17b: mov    r15,QWORD PTR [r14+0x8]
    0x229f17f: cmp    rbx,r15
    0x229f182: je     229f1a7
    0x229f184: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f190: mov    rdi,QWORD PTR [rbx]
    0x229f193: test   rdi,rdi
    0x229f196: je     229f19e
    0x229f198: mov    rax,QWORD PTR [rdi]
    0x229f19b: call   QWORD PTR [rax+0x8]
    0x229f19e: add    rbx,0x8
    0x229f1a2: cmp    r15,rbx
    0x229f1a5: jne    229f190
    0x229f1a7: mov    rax,QWORD PTR [r14]
    0x229f1aa: mov    QWORD PTR [r14+0x8],rax
    0x229f1ae: pop    rbx
    0x229f1af: pop    r14
    0x229f1b1: pop    r15
    0x229f1b3: ret
    */
    xp2::unimplemented(0x229f170);
}

// XP2 pending 0x22b7cf0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b7cf0: mov    esi,esi
    0x22b7cf2: jmp    1eba4c0 <std::__1::vector<GameCore::Definition::CivilizationCitizenName*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b7cf0);
}

// XP2 pending 0x22b7d10
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::size() const {
    /* XP2 assembly
    0x22b7d10: mov    rax,QWORD PTR [rdi+0x8]
    0x22b7d14: sub    rax,QWORD PTR [rdi]
    0x22b7d17: shr    rax,0x3
    0x22b7d1b: ret
    */
    xp2::unimplemented(0x22b7d10);
}

// XP2 pending 0x22b7d20
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::push_back(GameCore::Definition::CivilizationCitizenName * value) {
    /* XP2 assembly
    0x22b7d20: push   rax
    0x22b7d21: mov    QWORD PTR [rsp],rsi
    0x22b7d25: mov    rax,QWORD PTR [rdi+0x8]
    0x22b7d29: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b7d2d: jae    22b7d3d
    0x22b7d2f: mov    rcx,QWORD PTR [rsp]
    0x22b7d33: mov    QWORD PTR [rax],rcx
    0x22b7d36: add    QWORD PTR [rdi+0x8],0x8
    0x22b7d3b: pop    rax
    0x22b7d3c: ret
    0x22b7d3d: mov    rsi,rsp
    0x22b7d40: call   1e72ef0 <void std::__1::vector<GameCore::Definition::CivilizationCitizenName*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName*> >::__emplace_back_slow_path<GameCore::Definition::CivilizationCitizenName*>(GameCore::Definition::CivilizationCitizenName*&&)@plt>
    0x22b7d45: pop    rax
    0x22b7d46: ret
    */
    xp2::unimplemented(0x22b7d20);
}

// XP2 pending 0x231b370
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::begin() {
    /* XP2 assembly
    0x231b370: mov    rax,QWORD PTR [rdi]
    0x231b373: ret
    */
    xp2::unimplemented(0x231b370);
}

// XP2 pending 0x231b380
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::end() {
    /* XP2 assembly
    0x231b380: mov    rax,QWORD PTR [rdi+0x8]
    0x231b384: ret
    */
    xp2::unimplemented(0x231b380);
}

// XP2 pending 0x2246730
DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246730: xorps  xmm0,xmm0
    0x2246733: movups XMMWORD PTR [rdi],xmm0
    0x2246736: mov    QWORD PTR [rdi+0x10],0x0
    0x224673e: ret
    */
    xp2::unimplemented(0x2246730);
}

// XP2 pending 0x22499b0
DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22499b0: push   rbx
    0x22499b1: mov    rbx,rdi
    0x22499b4: call   1e19450 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::clear()@plt>
    0x22499b9: mov    rdi,rbx
    0x22499bc: pop    rbx
    0x22499bd: jmp    1e23110 <std::__1::__vector_base<GameCore::Definition::CivilizationLeader*, std::__1::allocator<GameCore::Definition::CivilizationLeader*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22499b0);
}

// XP2 pending 0x229f1e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::clear() {
    /* XP2 assembly
    0x229f1e0: push   r15
    0x229f1e2: push   r14
    0x229f1e4: push   rbx
    0x229f1e5: mov    r14,rdi
    0x229f1e8: mov    rbx,QWORD PTR [r14]
    0x229f1eb: mov    r15,QWORD PTR [r14+0x8]
    0x229f1ef: cmp    rbx,r15
    0x229f1f2: je     229f217
    0x229f1f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f200: mov    rdi,QWORD PTR [rbx]
    0x229f203: test   rdi,rdi
    0x229f206: je     229f20e
    0x229f208: mov    rax,QWORD PTR [rdi]
    0x229f20b: call   QWORD PTR [rax+0x8]
    0x229f20e: add    rbx,0x8
    0x229f212: cmp    r15,rbx
    0x229f215: jne    229f200
    0x229f217: mov    rax,QWORD PTR [r14]
    0x229f21a: mov    QWORD PTR [r14+0x8],rax
    0x229f21e: pop    rbx
    0x229f21f: pop    r14
    0x229f221: pop    r15
    0x229f223: ret
    */
    xp2::unimplemented(0x229f1e0);
}

// XP2 pending 0x22b7ff0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b7ff0: mov    esi,esi
    0x22b7ff2: jmp    1ee5ad0 <std::__1::vector<GameCore::Definition::CivilizationLeader*, std::__1::allocator<GameCore::Definition::CivilizationLeader*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b7ff0);
}

// XP2 pending 0x22b8010
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::size() const {
    /* XP2 assembly
    0x22b8010: mov    rax,QWORD PTR [rdi+0x8]
    0x22b8014: sub    rax,QWORD PTR [rdi]
    0x22b8017: shr    rax,0x3
    0x22b801b: ret
    */
    xp2::unimplemented(0x22b8010);
}

// XP2 pending 0x22b8020
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::push_back(GameCore::Definition::CivilizationLeader * value) {
    /* XP2 assembly
    0x22b8020: push   rax
    0x22b8021: mov    QWORD PTR [rsp],rsi
    0x22b8025: mov    rax,QWORD PTR [rdi+0x8]
    0x22b8029: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b802d: jae    22b803d
    0x22b802f: mov    rcx,QWORD PTR [rsp]
    0x22b8033: mov    QWORD PTR [rax],rcx
    0x22b8036: add    QWORD PTR [rdi+0x8],0x8
    0x22b803b: pop    rax
    0x22b803c: ret
    0x22b803d: mov    rsi,rsp
    0x22b8040: call   1ea0b50 <void std::__1::vector<GameCore::Definition::CivilizationLeader*, std::__1::allocator<GameCore::Definition::CivilizationLeader*> >::__emplace_back_slow_path<GameCore::Definition::CivilizationLeader*>(GameCore::Definition::CivilizationLeader*&&)@plt>
    0x22b8045: pop    rax
    0x22b8046: ret
    */
    xp2::unimplemented(0x22b8020);
}

// XP2 pending 0x231b3a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::begin() {
    /* XP2 assembly
    0x231b3a0: mov    rax,QWORD PTR [rdi]
    0x231b3a3: ret
    */
    xp2::unimplemented(0x231b3a0);
}

// XP2 pending 0x231b3b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">>::end() {
    /* XP2 assembly
    0x231b3b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b3b4: ret
    */
    xp2::unimplemented(0x231b3b0);
}

// XP2 pending 0x2246750
DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246750: xorps  xmm0,xmm0
    0x2246753: movups XMMWORD PTR [rdi],xmm0
    0x2246756: mov    QWORD PTR [rdi+0x10],0x0
    0x224675e: ret
    */
    xp2::unimplemented(0x2246750);
}

// XP2 pending 0x2249970
DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249970: push   rbx
    0x2249971: mov    rbx,rdi
    0x2249974: call   1e489a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::clear()@plt>
    0x2249979: mov    rdi,rbx
    0x224997c: pop    rbx
    0x224997d: jmp    1e8df20 <std::__1::__vector_base<GameCore::Definition::CivilizationTrait*, std::__1::allocator<GameCore::Definition::CivilizationTrait*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249970);
}

// XP2 pending 0x229f2c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::clear() {
    /* XP2 assembly
    0x229f2c0: push   r15
    0x229f2c2: push   r14
    0x229f2c4: push   rbx
    0x229f2c5: mov    r14,rdi
    0x229f2c8: mov    rbx,QWORD PTR [r14]
    0x229f2cb: mov    r15,QWORD PTR [r14+0x8]
    0x229f2cf: cmp    rbx,r15
    0x229f2d2: je     229f2f7
    0x229f2d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f2e0: mov    rdi,QWORD PTR [rbx]
    0x229f2e3: test   rdi,rdi
    0x229f2e6: je     229f2ee
    0x229f2e8: mov    rax,QWORD PTR [rdi]
    0x229f2eb: call   QWORD PTR [rax+0x8]
    0x229f2ee: add    rbx,0x8
    0x229f2f2: cmp    r15,rbx
    0x229f2f5: jne    229f2e0
    0x229f2f7: mov    rax,QWORD PTR [r14]
    0x229f2fa: mov    QWORD PTR [r14+0x8],rax
    0x229f2fe: pop    rbx
    0x229f2ff: pop    r14
    0x229f301: pop    r15
    0x229f303: ret
    */
    xp2::unimplemented(0x229f2c0);
}

// XP2 pending 0x22b8b10
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b8b10: mov    esi,esi
    0x22b8b12: jmp    1faf390 <std::__1::vector<GameCore::Definition::CivilizationTrait*, std::__1::allocator<GameCore::Definition::CivilizationTrait*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b8b10);
}

// XP2 pending 0x22b8b30
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::size() const {
    /* XP2 assembly
    0x22b8b30: mov    rax,QWORD PTR [rdi+0x8]
    0x22b8b34: sub    rax,QWORD PTR [rdi]
    0x22b8b37: shr    rax,0x3
    0x22b8b3b: ret
    */
    xp2::unimplemented(0x22b8b30);
}

// XP2 pending 0x22b8b40
void DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::push_back(GameCore::Definition::CivilizationTrait * value) {
    /* XP2 assembly
    0x22b8b40: push   rax
    0x22b8b41: mov    QWORD PTR [rsp],rsi
    0x22b8b45: mov    rax,QWORD PTR [rdi+0x8]
    0x22b8b49: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b8b4d: jae    22b8b5d
    0x22b8b4f: mov    rcx,QWORD PTR [rsp]
    0x22b8b53: mov    QWORD PTR [rax],rcx
    0x22b8b56: add    QWORD PTR [rdi+0x8],0x8
    0x22b8b5b: pop    rax
    0x22b8b5c: ret
    0x22b8b5d: mov    rsi,rsp
    0x22b8b60: call   1f62d40 <void std::__1::vector<GameCore::Definition::CivilizationTrait*, std::__1::allocator<GameCore::Definition::CivilizationTrait*> >::__emplace_back_slow_path<GameCore::Definition::CivilizationTrait*>(GameCore::Definition::CivilizationTrait*&&)@plt>
    0x22b8b65: pop    rax
    0x22b8b66: ret
    */
    xp2::unimplemented(0x22b8b40);
}

// XP2 pending 0x231b410
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::begin() {
    /* XP2 assembly
    0x231b410: mov    rax,QWORD PTR [rdi]
    0x231b413: ret
    */
    xp2::unimplemented(0x231b410);
}

// XP2 pending 0x231b420
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::end() {
    /* XP2 assembly
    0x231b420: mov    rax,QWORD PTR [rdi+0x8]
    0x231b424: ret
    */
    xp2::unimplemented(0x231b420);
}

// XP2 pending 0x263d590
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::begin() const {
    /* XP2 assembly
    0x263d590: mov    rax,QWORD PTR [rdi]
    0x263d593: ret
    */
    xp2::unimplemented(0x263d590);
}

// XP2 pending 0x263d5a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">>::end() const {
    /* XP2 assembly
    0x263d5a0: mov    rax,QWORD PTR [rdi+0x8]
    0x263d5a4: ret
    */
    xp2::unimplemented(0x263d5a0);
}

// XP2 pending 0x2246770
DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246770: xorps  xmm0,xmm0
    0x2246773: movups XMMWORD PTR [rdi],xmm0
    0x2246776: mov    QWORD PTR [rdi+0x10],0x0
    0x224677e: ret
    */
    xp2::unimplemented(0x2246770);
}

// XP2 pending 0x2249930
DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249930: push   rbx
    0x2249931: mov    rbx,rdi
    0x2249934: call   1f94180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::clear()@plt>
    0x2249939: mov    rdi,rbx
    0x224993c: pop    rbx
    0x224993d: jmp    1e8f010 <std::__1::__vector_base<GameCore::Definition::CommemorationModifiers*, std::__1::allocator<GameCore::Definition::CommemorationModifiers*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249930);
}

// XP2 pending 0x228b390
const GameCore::Definition::CommemorationModifiers * DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228b390: push   rbp
    0x228b391: push   r15
    0x228b393: push   r14
    0x228b395: push   rbx
    0x228b396: push   rax
    0x228b397: mov    r14d,esi
    0x228b39a: mov    rbp,QWORD PTR [rdi]
    0x228b39d: mov    r15,QWORD PTR [rdi+0x8]
    0x228b3a1: cmp    rbp,r15
    0x228b3a4: je     228b3ca
    0x228b3a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228b3b0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228b3b4: mov    rdi,rbx
    0x228b3b7: call   1e184f0 <GameCore::Definition::CommemorationModifiers::GetDatabaseRowId() const@plt>
    0x228b3bc: cmp    eax,r14d
    0x228b3bf: je     228b3cc
    0x228b3c1: add    rbp,0x8
    0x228b3c5: cmp    r15,rbp
    0x228b3c8: jne    228b3b0
    0x228b3ca: xor    ebx,ebx
    0x228b3cc: mov    rax,rbx
    0x228b3cf: add    rsp,0x8
    0x228b3d3: pop    rbx
    0x228b3d4: pop    r14
    0x228b3d6: pop    r15
    0x228b3d8: pop    rbp
    0x228b3d9: ret
    */
    xp2::unimplemented(0x228b390);
}

// XP2 pending 0x229f3a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::clear() {
    /* XP2 assembly
    0x229f3a0: push   r15
    0x229f3a2: push   r14
    0x229f3a4: push   rbx
    0x229f3a5: mov    r14,rdi
    0x229f3a8: mov    rbx,QWORD PTR [r14]
    0x229f3ab: mov    r15,QWORD PTR [r14+0x8]
    0x229f3af: cmp    rbx,r15
    0x229f3b2: je     229f3d7
    0x229f3b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f3c0: mov    rdi,QWORD PTR [rbx]
    0x229f3c3: test   rdi,rdi
    0x229f3c6: je     229f3ce
    0x229f3c8: mov    rax,QWORD PTR [rdi]
    0x229f3cb: call   QWORD PTR [rax+0x8]
    0x229f3ce: add    rbx,0x8
    0x229f3d2: cmp    r15,rbx
    0x229f3d5: jne    229f3c0
    0x229f3d7: mov    rax,QWORD PTR [r14]
    0x229f3da: mov    QWORD PTR [r14+0x8],rax
    0x229f3de: pop    rbx
    0x229f3df: pop    r14
    0x229f3e1: pop    r15
    0x229f3e3: ret
    */
    xp2::unimplemented(0x229f3a0);
}

// XP2 pending 0x22b9640
void DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b9640: mov    esi,esi
    0x22b9642: jmp    1f792e0 <std::__1::vector<GameCore::Definition::CommemorationModifiers*, std::__1::allocator<GameCore::Definition::CommemorationModifiers*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22b9640);
}

// XP2 pending 0x22b9660
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::size() const {
    /* XP2 assembly
    0x22b9660: mov    rax,QWORD PTR [rdi+0x8]
    0x22b9664: sub    rax,QWORD PTR [rdi]
    0x22b9667: shr    rax,0x3
    0x22b966b: ret
    */
    xp2::unimplemented(0x22b9660);
}

// XP2 pending 0x22b9670
void DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::push_back(GameCore::Definition::CommemorationModifiers * value) {
    /* XP2 assembly
    0x22b9670: push   rax
    0x22b9671: mov    QWORD PTR [rsp],rsi
    0x22b9675: mov    rax,QWORD PTR [rdi+0x8]
    0x22b9679: cmp    rax,QWORD PTR [rdi+0x10]
    0x22b967d: jae    22b968d
    0x22b967f: mov    rcx,QWORD PTR [rsp]
    0x22b9683: mov    QWORD PTR [rax],rcx
    0x22b9686: add    QWORD PTR [rdi+0x8],0x8
    0x22b968b: pop    rax
    0x22b968c: ret
    0x22b968d: mov    rsi,rsp
    0x22b9690: call   1e901f0 <void std::__1::vector<GameCore::Definition::CommemorationModifiers*, std::__1::allocator<GameCore::Definition::CommemorationModifiers*> >::__emplace_back_slow_path<GameCore::Definition::CommemorationModifiers*>(GameCore::Definition::CommemorationModifiers*&&)@plt>
    0x22b9695: pop    rax
    0x22b9696: ret
    */
    xp2::unimplemented(0x22b9670);
}

// XP2 pending 0x231b4a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::begin() {
    /* XP2 assembly
    0x231b4a0: mov    rax,QWORD PTR [rdi]
    0x231b4a3: ret
    */
    xp2::unimplemented(0x231b4a0);
}

// XP2 pending 0x231b4b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::end() {
    /* XP2 assembly
    0x231b4b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b4b4: ret
    */
    xp2::unimplemented(0x231b4b0);
}

// XP2 pending 0x2246790
DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246790: xorps  xmm0,xmm0
    0x2246793: movups XMMWORD PTR [rdi],xmm0
    0x2246796: mov    QWORD PTR [rdi+0x10],0x0
    0x224679e: ret
    */
    xp2::unimplemented(0x2246790);
}

// XP2 pending 0x22498f0
DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22498f0: push   rbx
    0x22498f1: mov    rbx,rdi
    0x22498f4: call   1ebe3b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::clear()@plt>
    0x22498f9: mov    rdi,rbx
    0x22498fc: pop    rbx
    0x22498fd: jmp    1ee2780 <std::__1::__vector_base<GameCore::Definition::ComplimentModifiers*, std::__1::allocator<GameCore::Definition::ComplimentModifiers*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22498f0);
}

// XP2 pending 0x228b710
const GameCore::Definition::ComplimentModifiers * DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228b710: push   rbp
    0x228b711: push   r15
    0x228b713: push   r14
    0x228b715: push   rbx
    0x228b716: push   rax
    0x228b717: mov    r14d,esi
    0x228b71a: mov    rbp,QWORD PTR [rdi]
    0x228b71d: mov    r15,QWORD PTR [rdi+0x8]
    0x228b721: cmp    rbp,r15
    0x228b724: je     228b74a
    0x228b726: cs nop WORD PTR [rax+rax*1+0x0]
    0x228b730: mov    rbx,QWORD PTR [rbp+0x0]
    0x228b734: mov    rdi,rbx
    0x228b737: call   1ed9c00 <GameCore::Definition::ComplimentModifiers::GetDatabaseRowId() const@plt>
    0x228b73c: cmp    eax,r14d
    0x228b73f: je     228b74c
    0x228b741: add    rbp,0x8
    0x228b745: cmp    r15,rbp
    0x228b748: jne    228b730
    0x228b74a: xor    ebx,ebx
    0x228b74c: mov    rax,rbx
    0x228b74f: add    rsp,0x8
    0x228b753: pop    rbx
    0x228b754: pop    r14
    0x228b756: pop    r15
    0x228b758: pop    rbp
    0x228b759: ret
    */
    xp2::unimplemented(0x228b710);
}

// XP2 pending 0x229f480
void DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::clear() {
    /* XP2 assembly
    0x229f480: push   r15
    0x229f482: push   r14
    0x229f484: push   rbx
    0x229f485: mov    r14,rdi
    0x229f488: mov    rbx,QWORD PTR [r14]
    0x229f48b: mov    r15,QWORD PTR [r14+0x8]
    0x229f48f: cmp    rbx,r15
    0x229f492: je     229f4b7
    0x229f494: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f4a0: mov    rdi,QWORD PTR [rbx]
    0x229f4a3: test   rdi,rdi
    0x229f4a6: je     229f4ae
    0x229f4a8: mov    rax,QWORD PTR [rdi]
    0x229f4ab: call   QWORD PTR [rax+0x8]
    0x229f4ae: add    rbx,0x8
    0x229f4b2: cmp    r15,rbx
    0x229f4b5: jne    229f4a0
    0x229f4b7: mov    rax,QWORD PTR [r14]
    0x229f4ba: mov    QWORD PTR [r14+0x8],rax
    0x229f4be: pop    rbx
    0x229f4bf: pop    r14
    0x229f4c1: pop    r15
    0x229f4c3: ret
    */
    xp2::unimplemented(0x229f480);
}

// XP2 pending 0x22ba160
void DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ba160: mov    esi,esi
    0x22ba162: jmp    1f2aa40 <std::__1::vector<GameCore::Definition::ComplimentModifiers*, std::__1::allocator<GameCore::Definition::ComplimentModifiers*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ba160);
}

// XP2 pending 0x22ba180
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::size() const {
    /* XP2 assembly
    0x22ba180: mov    rax,QWORD PTR [rdi+0x8]
    0x22ba184: sub    rax,QWORD PTR [rdi]
    0x22ba187: shr    rax,0x3
    0x22ba18b: ret
    */
    xp2::unimplemented(0x22ba180);
}

// XP2 pending 0x22ba190
void DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::push_back(GameCore::Definition::ComplimentModifiers * value) {
    /* XP2 assembly
    0x22ba190: push   rax
    0x22ba191: mov    QWORD PTR [rsp],rsi
    0x22ba195: mov    rax,QWORD PTR [rdi+0x8]
    0x22ba199: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ba19d: jae    22ba1ad
    0x22ba19f: mov    rcx,QWORD PTR [rsp]
    0x22ba1a3: mov    QWORD PTR [rax],rcx
    0x22ba1a6: add    QWORD PTR [rdi+0x8],0x8
    0x22ba1ab: pop    rax
    0x22ba1ac: ret
    0x22ba1ad: mov    rsi,rsp
    0x22ba1b0: call   1eed790 <void std::__1::vector<GameCore::Definition::ComplimentModifiers*, std::__1::allocator<GameCore::Definition::ComplimentModifiers*> >::__emplace_back_slow_path<GameCore::Definition::ComplimentModifiers*>(GameCore::Definition::ComplimentModifiers*&&)@plt>
    0x22ba1b5: pop    rax
    0x22ba1b6: ret
    */
    xp2::unimplemented(0x22ba190);
}

// XP2 pending 0x231b510
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::begin() {
    /* XP2 assembly
    0x231b510: mov    rax,QWORD PTR [rdi]
    0x231b513: ret
    */
    xp2::unimplemented(0x231b510);
}

// XP2 pending 0x231b520
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::end() {
    /* XP2 assembly
    0x231b520: mov    rax,QWORD PTR [rdi+0x8]
    0x231b524: ret
    */
    xp2::unimplemented(0x231b520);
}

// XP2 pending 0x22467a0
DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22467a0: xorps  xmm0,xmm0
    0x22467a3: movups XMMWORD PTR [rdi],xmm0
    0x22467a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22467ae: ret
    */
    xp2::unimplemented(0x22467a0);
}

// XP2 pending 0x22498d0
DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22498d0: push   rbx
    0x22498d1: mov    rbx,rdi
    0x22498d4: call   1e1a3c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::clear()@plt>
    0x22498d9: mov    rdi,rbx
    0x22498dc: pop    rbx
    0x22498dd: jmp    1ed4e90 <std::__1::__vector_base<GameCore::Definition::CongressAiChange*, std::__1::allocator<GameCore::Definition::CongressAiChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22498d0);
}

// XP2 pending 0x228baf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::begin() {
    /* XP2 assembly
    0x228baf0: mov    rax,QWORD PTR [rdi]
    0x228baf3: ret
    */
    xp2::unimplemented(0x228baf0);
}

// XP2 pending 0x228bb00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::end() {
    /* XP2 assembly
    0x228bb00: mov    rax,QWORD PTR [rdi+0x8]
    0x228bb04: ret
    */
    xp2::unimplemented(0x228bb00);
}

// XP2 pending 0x228cdf0
const GameCore::Definition::CongressAiChange * DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228cdf0: push   rbp
    0x228cdf1: push   r15
    0x228cdf3: push   r14
    0x228cdf5: push   rbx
    0x228cdf6: push   rax
    0x228cdf7: mov    r14d,esi
    0x228cdfa: mov    rbp,QWORD PTR [rdi]
    0x228cdfd: mov    r15,QWORD PTR [rdi+0x8]
    0x228ce01: cmp    rbp,r15
    0x228ce04: je     228ce2a
    0x228ce06: cs nop WORD PTR [rax+rax*1+0x0]
    0x228ce10: mov    rbx,QWORD PTR [rbp+0x0]
    0x228ce14: mov    rdi,rbx
    0x228ce17: call   1e35280 <GameCore::Definition::CongressAiChange::GetDatabaseRowId() const@plt>
    0x228ce1c: cmp    eax,r14d
    0x228ce1f: je     228ce2c
    0x228ce21: add    rbp,0x8
    0x228ce25: cmp    r15,rbp
    0x228ce28: jne    228ce10
    0x228ce2a: xor    ebx,ebx
    0x228ce2c: mov    rax,rbx
    0x228ce2f: add    rsp,0x8
    0x228ce33: pop    rbx
    0x228ce34: pop    r14
    0x228ce36: pop    r15
    0x228ce38: pop    rbp
    0x228ce39: ret
    */
    xp2::unimplemented(0x228cdf0);
}

// XP2 pending 0x229f4f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::clear() {
    /* XP2 assembly
    0x229f4f0: push   r15
    0x229f4f2: push   r14
    0x229f4f4: push   rbx
    0x229f4f5: mov    r14,rdi
    0x229f4f8: mov    rbx,QWORD PTR [r14]
    0x229f4fb: mov    r15,QWORD PTR [r14+0x8]
    0x229f4ff: cmp    rbx,r15
    0x229f502: je     229f527
    0x229f504: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f510: mov    rdi,QWORD PTR [rbx]
    0x229f513: test   rdi,rdi
    0x229f516: je     229f51e
    0x229f518: mov    rax,QWORD PTR [rdi]
    0x229f51b: call   QWORD PTR [rax+0x8]
    0x229f51e: add    rbx,0x8
    0x229f522: cmp    r15,rbx
    0x229f525: jne    229f510
    0x229f527: mov    rax,QWORD PTR [r14]
    0x229f52a: mov    QWORD PTR [r14+0x8],rax
    0x229f52e: pop    rbx
    0x229f52f: pop    r14
    0x229f531: pop    r15
    0x229f533: ret
    */
    xp2::unimplemented(0x229f4f0);
}

// XP2 pending 0x22ba460
void DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ba460: mov    esi,esi
    0x22ba462: jmp    1f62fe0 <std::__1::vector<GameCore::Definition::CongressAiChange*, std::__1::allocator<GameCore::Definition::CongressAiChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ba460);
}

// XP2 pending 0x22ba480
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::size() const {
    /* XP2 assembly
    0x22ba480: mov    rax,QWORD PTR [rdi+0x8]
    0x22ba484: sub    rax,QWORD PTR [rdi]
    0x22ba487: shr    rax,0x3
    0x22ba48b: ret
    */
    xp2::unimplemented(0x22ba480);
}

// XP2 pending 0x22ba490
void DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::push_back(GameCore::Definition::CongressAiChange * value) {
    /* XP2 assembly
    0x22ba490: push   rax
    0x22ba491: mov    QWORD PTR [rsp],rsi
    0x22ba495: mov    rax,QWORD PTR [rdi+0x8]
    0x22ba499: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ba49d: jae    22ba4ad
    0x22ba49f: mov    rcx,QWORD PTR [rsp]
    0x22ba4a3: mov    QWORD PTR [rax],rcx
    0x22ba4a6: add    QWORD PTR [rdi+0x8],0x8
    0x22ba4ab: pop    rax
    0x22ba4ac: ret
    0x22ba4ad: mov    rsi,rsp
    0x22ba4b0: call   1ebf0e0 <void std::__1::vector<GameCore::Definition::CongressAiChange*, std::__1::allocator<GameCore::Definition::CongressAiChange*> >::__emplace_back_slow_path<GameCore::Definition::CongressAiChange*>(GameCore::Definition::CongressAiChange*&&)@plt>
    0x22ba4b5: pop    rax
    0x22ba4b6: ret
    */
    xp2::unimplemented(0x22ba490);
}

// XP2 pending 0x22467c0
DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::DefinitionCollection() {
    /* XP2 assembly
    0x22467c0: xorps  xmm0,xmm0
    0x22467c3: movups XMMWORD PTR [rdi],xmm0
    0x22467c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22467ce: ret
    */
    xp2::unimplemented(0x22467c0);
}

// XP2 pending 0x2249890
DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249890: push   rbx
    0x2249891: mov    rbx,rdi
    0x2249894: call   1ee8b70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::clear()@plt>
    0x2249899: mov    rdi,rbx
    0x224989c: pop    rbx
    0x224989d: jmp    1f50eb0 <std::__1::__vector_base<GameCore::Definition::CorporationName*, std::__1::allocator<GameCore::Definition::CorporationName*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249890);
}

// XP2 pending 0x229f5d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::clear() {
    /* XP2 assembly
    0x229f5d0: push   r15
    0x229f5d2: push   r14
    0x229f5d4: push   rbx
    0x229f5d5: mov    r14,rdi
    0x229f5d8: mov    rbx,QWORD PTR [r14]
    0x229f5db: mov    r15,QWORD PTR [r14+0x8]
    0x229f5df: cmp    rbx,r15
    0x229f5e2: je     229f607
    0x229f5e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f5f0: mov    rdi,QWORD PTR [rbx]
    0x229f5f3: test   rdi,rdi
    0x229f5f6: je     229f5fe
    0x229f5f8: mov    rax,QWORD PTR [rdi]
    0x229f5fb: call   QWORD PTR [rax+0x8]
    0x229f5fe: add    rbx,0x8
    0x229f602: cmp    r15,rbx
    0x229f605: jne    229f5f0
    0x229f607: mov    rax,QWORD PTR [r14]
    0x229f60a: mov    QWORD PTR [r14+0x8],rax
    0x229f60e: pop    rbx
    0x229f60f: pop    r14
    0x229f611: pop    r15
    0x229f613: ret
    */
    xp2::unimplemented(0x229f5d0);
}

// XP2 pending 0x22baf90
void DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22baf90: mov    esi,esi
    0x22baf92: jmp    1e84cb0 <std::__1::vector<GameCore::Definition::CorporationName*, std::__1::allocator<GameCore::Definition::CorporationName*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22baf90);
}

// XP2 pending 0x22bafb0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::size() const {
    /* XP2 assembly
    0x22bafb0: mov    rax,QWORD PTR [rdi+0x8]
    0x22bafb4: sub    rax,QWORD PTR [rdi]
    0x22bafb7: shr    rax,0x3
    0x22bafbb: ret
    */
    xp2::unimplemented(0x22bafb0);
}

// XP2 pending 0x22bafc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::push_back(GameCore::Definition::CorporationName * value) {
    /* XP2 assembly
    0x22bafc0: push   rax
    0x22bafc1: mov    QWORD PTR [rsp],rsi
    0x22bafc5: mov    rax,QWORD PTR [rdi+0x8]
    0x22bafc9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22bafcd: jae    22bafdd
    0x22bafcf: mov    rcx,QWORD PTR [rsp]
    0x22bafd3: mov    QWORD PTR [rax],rcx
    0x22bafd6: add    QWORD PTR [rdi+0x8],0x8
    0x22bafdb: pop    rax
    0x22bafdc: ret
    0x22bafdd: mov    rsi,rsp
    0x22bafe0: call   1fb7140 <void std::__1::vector<GameCore::Definition::CorporationName*, std::__1::allocator<GameCore::Definition::CorporationName*> >::__emplace_back_slow_path<GameCore::Definition::CorporationName*>(GameCore::Definition::CorporationName*&&)@plt>
    0x22bafe5: pop    rax
    0x22bafe6: ret
    */
    xp2::unimplemented(0x22bafc0);
}

// XP2 pending 0x231b5b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::begin() {
    /* XP2 assembly
    0x231b5b0: mov    rax,QWORD PTR [rdi]
    0x231b5b3: ret
    */
    xp2::unimplemented(0x231b5b0);
}

// XP2 pending 0x231b5c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">>::end() {
    /* XP2 assembly
    0x231b5c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b5c4: ret
    */
    xp2::unimplemented(0x231b5c0);
}

// XP2 pending 0x2246850
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246850: xorps  xmm0,xmm0
    0x2246853: movups XMMWORD PTR [rdi],xmm0
    0x2246856: mov    QWORD PTR [rdi+0x10],0x0
    0x224685e: ret
    */
    xp2::unimplemented(0x2246850);
}

// XP2 pending 0x2249770
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249770: push   rbx
    0x2249771: mov    rbx,rdi
    0x2249774: call   1e6c280 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::clear()@plt>
    0x2249779: mov    rdi,rbx
    0x224977c: pop    rbx
    0x224977d: jmp    1e7faf0 <std::__1::__vector_base<GameCore::Definition::DiplomaticStartState*, std::__1::allocator<GameCore::Definition::DiplomaticStartState*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249770);
}

// XP2 pending 0x228aff0
const GameCore::Definition::DiplomaticStartState * DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228aff0: push   rbp
    0x228aff1: push   r15
    0x228aff3: push   r14
    0x228aff5: push   rbx
    0x228aff6: push   rax
    0x228aff7: mov    r14d,esi
    0x228affa: mov    rbp,QWORD PTR [rdi]
    0x228affd: mov    r15,QWORD PTR [rdi+0x8]
    0x228b001: cmp    rbp,r15
    0x228b004: je     228b02a
    0x228b006: cs nop WORD PTR [rax+rax*1+0x0]
    0x228b010: mov    rbx,QWORD PTR [rbp+0x0]
    0x228b014: mov    rdi,rbx
    0x228b017: call   1e82aa0 <GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const@plt>
    0x228b01c: cmp    eax,r14d
    0x228b01f: je     228b02c
    0x228b021: add    rbp,0x8
    0x228b025: cmp    r15,rbp
    0x228b028: jne    228b010
    0x228b02a: xor    ebx,ebx
    0x228b02c: mov    rax,rbx
    0x228b02f: add    rsp,0x8
    0x228b033: pop    rbx
    0x228b034: pop    r14
    0x228b036: pop    r15
    0x228b038: pop    rbp
    0x228b039: ret
    */
    xp2::unimplemented(0x228aff0);
}

// XP2 pending 0x228c100
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::begin() {
    /* XP2 assembly
    0x228c100: mov    rax,QWORD PTR [rdi]
    0x228c103: ret
    */
    xp2::unimplemented(0x228c100);
}

// XP2 pending 0x228c110
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::end() {
    /* XP2 assembly
    0x228c110: mov    rax,QWORD PTR [rdi+0x8]
    0x228c114: ret
    */
    xp2::unimplemented(0x228c110);
}

// XP2 pending 0x229f9c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::clear() {
    /* XP2 assembly
    0x229f9c0: push   r15
    0x229f9c2: push   r14
    0x229f9c4: push   rbx
    0x229f9c5: mov    r14,rdi
    0x229f9c8: mov    rbx,QWORD PTR [r14]
    0x229f9cb: mov    r15,QWORD PTR [r14+0x8]
    0x229f9cf: cmp    rbx,r15
    0x229f9d2: je     229f9f7
    0x229f9d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f9e0: mov    rdi,QWORD PTR [rbx]
    0x229f9e3: test   rdi,rdi
    0x229f9e6: je     229f9ee
    0x229f9e8: mov    rax,QWORD PTR [rdi]
    0x229f9eb: call   QWORD PTR [rax+0x8]
    0x229f9ee: add    rbx,0x8
    0x229f9f2: cmp    r15,rbx
    0x229f9f5: jne    229f9e0
    0x229f9f7: mov    rax,QWORD PTR [r14]
    0x229f9fa: mov    QWORD PTR [r14+0x8],rax
    0x229f9fe: pop    rbx
    0x229f9ff: pop    r14
    0x229fa01: pop    r15
    0x229fa03: ret
    */
    xp2::unimplemented(0x229f9c0);
}

// XP2 pending 0x22bf3c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bf3c0: mov    esi,esi
    0x22bf3c2: jmp    1e59e40 <std::__1::vector<GameCore::Definition::DiplomaticStartState*, std::__1::allocator<GameCore::Definition::DiplomaticStartState*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22bf3c0);
}

// XP2 pending 0x22bf3e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::size() const {
    /* XP2 assembly
    0x22bf3e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22bf3e4: sub    rax,QWORD PTR [rdi]
    0x22bf3e7: shr    rax,0x3
    0x22bf3eb: ret
    */
    xp2::unimplemented(0x22bf3e0);
}

// XP2 pending 0x22bf3f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::push_back(GameCore::Definition::DiplomaticStartState * value) {
    /* XP2 assembly
    0x22bf3f0: push   rax
    0x22bf3f1: mov    QWORD PTR [rsp],rsi
    0x22bf3f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22bf3f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22bf3fd: jae    22bf40d
    0x22bf3ff: mov    rcx,QWORD PTR [rsp]
    0x22bf403: mov    QWORD PTR [rax],rcx
    0x22bf406: add    QWORD PTR [rdi+0x8],0x8
    0x22bf40b: pop    rax
    0x22bf40c: ret
    0x22bf40d: mov    rsi,rsp
    0x22bf410: call   1e274c0 <void std::__1::vector<GameCore::Definition::DiplomaticStartState*, std::__1::allocator<GameCore::Definition::DiplomaticStartState*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticStartState*>(GameCore::Definition::DiplomaticStartState*&&)@plt>
    0x22bf415: pop    rax
    0x22bf416: ret
    */
    xp2::unimplemented(0x22bf3f0);
}

// XP2 pending 0x2246870
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246870: xorps  xmm0,xmm0
    0x2246873: movups XMMWORD PTR [rdi],xmm0
    0x2246876: mov    QWORD PTR [rdi+0x10],0x0
    0x224687e: ret
    */
    xp2::unimplemented(0x2246870);
}

// XP2 pending 0x2249730
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249730: push   rbx
    0x2249731: mov    rbx,rdi
    0x2249734: call   1f4a3d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::clear()@plt>
    0x2249739: mov    rdi,rbx
    0x224973c: pop    rbx
    0x224973d: jmp    1ed6660 <std::__1::__vector_base<GameCore::Definition::DiplomaticStateAction*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249730);
}

// XP2 pending 0x228c220
const GameCore::Definition::DiplomaticStateAction * DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228c220: push   rbp
    0x228c221: push   r15
    0x228c223: push   r14
    0x228c225: push   rbx
    0x228c226: push   rax
    0x228c227: mov    r14d,esi
    0x228c22a: mov    rbp,QWORD PTR [rdi]
    0x228c22d: mov    r15,QWORD PTR [rdi+0x8]
    0x228c231: cmp    rbp,r15
    0x228c234: je     228c25a
    0x228c236: cs nop WORD PTR [rax+rax*1+0x0]
    0x228c240: mov    rbx,QWORD PTR [rbp+0x0]
    0x228c244: mov    rdi,rbx
    0x228c247: call   1f9fc20 <GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const@plt>
    0x228c24c: cmp    eax,r14d
    0x228c24f: je     228c25c
    0x228c251: add    rbp,0x8
    0x228c255: cmp    r15,rbp
    0x228c258: jne    228c240
    0x228c25a: xor    ebx,ebx
    0x228c25c: mov    rax,rbx
    0x228c25f: add    rsp,0x8
    0x228c263: pop    rbx
    0x228c264: pop    r14
    0x228c266: pop    r15
    0x228c268: pop    rbp
    0x228c269: ret
    */
    xp2::unimplemented(0x228c220);
}

// XP2 pending 0x228c950
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::begin() {
    /* XP2 assembly
    0x228c950: mov    rax,QWORD PTR [rdi]
    0x228c953: ret
    */
    xp2::unimplemented(0x228c950);
}

// XP2 pending 0x228c960
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::end() {
    /* XP2 assembly
    0x228c960: mov    rax,QWORD PTR [rdi+0x8]
    0x228c964: ret
    */
    xp2::unimplemented(0x228c960);
}

// XP2 pending 0x229faa0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::clear() {
    /* XP2 assembly
    0x229faa0: push   r15
    0x229faa2: push   r14
    0x229faa4: push   rbx
    0x229faa5: mov    r14,rdi
    0x229faa8: mov    rbx,QWORD PTR [r14]
    0x229faab: mov    r15,QWORD PTR [r14+0x8]
    0x229faaf: cmp    rbx,r15
    0x229fab2: je     229fad7
    0x229fab4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fac0: mov    rdi,QWORD PTR [rbx]
    0x229fac3: test   rdi,rdi
    0x229fac6: je     229face
    0x229fac8: mov    rax,QWORD PTR [rdi]
    0x229facb: call   QWORD PTR [rax+0x8]
    0x229face: add    rbx,0x8
    0x229fad2: cmp    r15,rbx
    0x229fad5: jne    229fac0
    0x229fad7: mov    rax,QWORD PTR [r14]
    0x229fada: mov    QWORD PTR [r14+0x8],rax
    0x229fade: pop    rbx
    0x229fadf: pop    r14
    0x229fae1: pop    r15
    0x229fae3: ret
    */
    xp2::unimplemented(0x229faa0);
}

// XP2 pending 0x22bfed0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bfed0: mov    esi,esi
    0x22bfed2: jmp    1f3de90 <std::__1::vector<GameCore::Definition::DiplomaticStateAction*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22bfed0);
}

// XP2 pending 0x22bfef0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::size() const {
    /* XP2 assembly
    0x22bfef0: mov    rax,QWORD PTR [rdi+0x8]
    0x22bfef4: sub    rax,QWORD PTR [rdi]
    0x22bfef7: shr    rax,0x3
    0x22bfefb: ret
    */
    xp2::unimplemented(0x22bfef0);
}

// XP2 pending 0x22bff00
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::push_back(GameCore::Definition::DiplomaticStateAction * value) {
    /* XP2 assembly
    0x22bff00: push   rax
    0x22bff01: mov    QWORD PTR [rsp],rsi
    0x22bff05: mov    rax,QWORD PTR [rdi+0x8]
    0x22bff09: cmp    rax,QWORD PTR [rdi+0x10]
    0x22bff0d: jae    22bff1d
    0x22bff0f: mov    rcx,QWORD PTR [rsp]
    0x22bff13: mov    QWORD PTR [rax],rcx
    0x22bff16: add    QWORD PTR [rdi+0x8],0x8
    0x22bff1b: pop    rax
    0x22bff1c: ret
    0x22bff1d: mov    rsi,rsp
    0x22bff20: call   1fb6020 <void std::__1::vector<GameCore::Definition::DiplomaticStateAction*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticStateAction*>(GameCore::Definition::DiplomaticStateAction*&&)@plt>
    0x22bff25: pop    rax
    0x22bff26: ret
    */
    xp2::unimplemented(0x22bff00);
}

// XP2 pending 0x2096a70
const GameCore::Definition::DiplomaticStateTransition * DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::At(uint32_t index) const {
    /* XP2 assembly
    0x2096a70: mov    eax,esi
    0x2096a72: mov    rcx,QWORD PTR [rdi+0x8]
    0x2096a76: sub    rcx,QWORD PTR [rdi]
    0x2096a79: sar    rcx,0x3
    0x2096a7d: cmp    rcx,rax
    0x2096a80: jbe    2096a8a
    0x2096a82: mov    rcx,QWORD PTR [rdi]
    0x2096a85: mov    rax,QWORD PTR [rcx+rax*8]
    0x2096a89: ret
    0x2096a8a: xor    eax,eax
    0x2096a8c: ret
    */
    xp2::unimplemented(0x2096a70);
}

// XP2 pending 0x2246880
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246880: xorps  xmm0,xmm0
    0x2246883: movups XMMWORD PTR [rdi],xmm0
    0x2246886: mov    QWORD PTR [rdi+0x10],0x0
    0x224688e: ret
    */
    xp2::unimplemented(0x2246880);
}

// XP2 pending 0x2249710
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249710: push   rbx
    0x2249711: mov    rbx,rdi
    0x2249714: call   1e0e530 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::clear()@plt>
    0x2249719: mov    rdi,rbx
    0x224971c: pop    rbx
    0x224971d: jmp    1edffe0 <std::__1::__vector_base<GameCore::Definition::DiplomaticStateTransition*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249710);
}

// XP2 pending 0x228c5a0
const GameCore::Definition::DiplomaticStateTransition * DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228c5a0: push   rbp
    0x228c5a1: push   r15
    0x228c5a3: push   r14
    0x228c5a5: push   rbx
    0x228c5a6: push   rax
    0x228c5a7: mov    r14d,esi
    0x228c5aa: mov    rbp,QWORD PTR [rdi]
    0x228c5ad: mov    r15,QWORD PTR [rdi+0x8]
    0x228c5b1: cmp    rbp,r15
    0x228c5b4: je     228c5da
    0x228c5b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228c5c0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228c5c4: mov    rdi,rbx
    0x228c5c7: call   1dff020 <GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const@plt>
    0x228c5cc: cmp    eax,r14d
    0x228c5cf: je     228c5dc
    0x228c5d1: add    rbp,0x8
    0x228c5d5: cmp    r15,rbp
    0x228c5d8: jne    228c5c0
    0x228c5da: xor    ebx,ebx
    0x228c5dc: mov    rax,rbx
    0x228c5df: add    rsp,0x8
    0x228c5e3: pop    rbx
    0x228c5e4: pop    r14
    0x228c5e6: pop    r15
    0x228c5e8: pop    rbp
    0x228c5e9: ret
    */
    xp2::unimplemented(0x228c5a0);
}

// XP2 pending 0x228c9d0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::begin() {
    /* XP2 assembly
    0x228c9d0: mov    rax,QWORD PTR [rdi]
    0x228c9d3: ret
    */
    xp2::unimplemented(0x228c9d0);
}

// XP2 pending 0x228c9e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::end() {
    /* XP2 assembly
    0x228c9e0: mov    rax,QWORD PTR [rdi+0x8]
    0x228c9e4: ret
    */
    xp2::unimplemented(0x228c9e0);
}

// XP2 pending 0x229fb10
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::clear() {
    /* XP2 assembly
    0x229fb10: push   r15
    0x229fb12: push   r14
    0x229fb14: push   rbx
    0x229fb15: mov    r14,rdi
    0x229fb18: mov    rbx,QWORD PTR [r14]
    0x229fb1b: mov    r15,QWORD PTR [r14+0x8]
    0x229fb1f: cmp    rbx,r15
    0x229fb22: je     229fb47
    0x229fb24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fb30: mov    rdi,QWORD PTR [rbx]
    0x229fb33: test   rdi,rdi
    0x229fb36: je     229fb3e
    0x229fb38: mov    rax,QWORD PTR [rdi]
    0x229fb3b: call   QWORD PTR [rax+0x8]
    0x229fb3e: add    rbx,0x8
    0x229fb42: cmp    r15,rbx
    0x229fb45: jne    229fb30
    0x229fb47: mov    rax,QWORD PTR [r14]
    0x229fb4a: mov    QWORD PTR [r14+0x8],rax
    0x229fb4e: pop    rbx
    0x229fb4f: pop    r14
    0x229fb51: pop    r15
    0x229fb53: ret
    */
    xp2::unimplemented(0x229fb10);
}

// XP2 pending 0x22c01d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c01d0: mov    esi,esi
    0x22c01d2: jmp    1eca120 <std::__1::vector<GameCore::Definition::DiplomaticStateTransition*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c01d0);
}

// XP2 pending 0x22c01f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::push_back(GameCore::Definition::DiplomaticStateTransition * value) {
    /* XP2 assembly
    0x22c01f0: push   rax
    0x22c01f1: mov    QWORD PTR [rsp],rsi
    0x22c01f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22c01f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c01fd: jae    22c020d
    0x22c01ff: mov    rcx,QWORD PTR [rsp]
    0x22c0203: mov    QWORD PTR [rax],rcx
    0x22c0206: add    QWORD PTR [rdi+0x8],0x8
    0x22c020b: pop    rax
    0x22c020c: ret
    0x22c020d: mov    rsi,rsp
    0x22c0210: call   1e91d30 <void std::__1::vector<GameCore::Definition::DiplomaticStateTransition*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticStateTransition*>(GameCore::Definition::DiplomaticStateTransition*&&)@plt>
    0x22c0215: pop    rax
    0x22c0216: ret
    */
    xp2::unimplemented(0x22c01f0);
}

// XP2 pending 0x20971f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::begin() const {
    /* XP2 assembly
    0x20971f0: mov    rax,QWORD PTR [rdi]
    0x20971f3: ret
    */
    xp2::unimplemented(0x20971f0);
}

// XP2 pending 0x2097200
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::end() const {
    /* XP2 assembly
    0x2097200: mov    rax,QWORD PTR [rdi+0x8]
    0x2097204: ret
    */
    xp2::unimplemented(0x2097200);
}

// XP2 pending 0x22468a0
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::DefinitionCollection() {
    /* XP2 assembly
    0x22468a0: xorps  xmm0,xmm0
    0x22468a3: movups XMMWORD PTR [rdi],xmm0
    0x22468a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22468ae: ret
    */
    xp2::unimplemented(0x22468a0);
}

// XP2 pending 0x22496d0
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22496d0: push   rbx
    0x22496d1: mov    rbx,rdi
    0x22496d4: call   1f40f60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::clear()@plt>
    0x22496d9: mov    rdi,rbx
    0x22496dc: pop    rbx
    0x22496dd: jmp    1eb9ee0 <std::__1::__vector_base<GameCore::Definition::DiplomaticTriggeredTransition*, std::__1::allocator<GameCore::Definition::DiplomaticTriggeredTransition*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22496d0);
}

// XP2 pending 0x228cab0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::begin() {
    /* XP2 assembly
    0x228cab0: mov    rax,QWORD PTR [rdi]
    0x228cab3: ret
    */
    xp2::unimplemented(0x228cab0);
}

// XP2 pending 0x228cac0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::end() {
    /* XP2 assembly
    0x228cac0: mov    rax,QWORD PTR [rdi+0x8]
    0x228cac4: ret
    */
    xp2::unimplemented(0x228cac0);
}

// XP2 pending 0x229fbf0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::clear() {
    /* XP2 assembly
    0x229fbf0: push   r15
    0x229fbf2: push   r14
    0x229fbf4: push   rbx
    0x229fbf5: mov    r14,rdi
    0x229fbf8: mov    rbx,QWORD PTR [r14]
    0x229fbfb: mov    r15,QWORD PTR [r14+0x8]
    0x229fbff: cmp    rbx,r15
    0x229fc02: je     229fc27
    0x229fc04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fc10: mov    rdi,QWORD PTR [rbx]
    0x229fc13: test   rdi,rdi
    0x229fc16: je     229fc1e
    0x229fc18: mov    rax,QWORD PTR [rdi]
    0x229fc1b: call   QWORD PTR [rax+0x8]
    0x229fc1e: add    rbx,0x8
    0x229fc22: cmp    r15,rbx
    0x229fc25: jne    229fc10
    0x229fc27: mov    rax,QWORD PTR [r14]
    0x229fc2a: mov    QWORD PTR [r14+0x8],rax
    0x229fc2e: pop    rbx
    0x229fc2f: pop    r14
    0x229fc31: pop    r15
    0x229fc33: ret
    */
    xp2::unimplemented(0x229fbf0);
}

// XP2 pending 0x22c0ce0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c0ce0: mov    esi,esi
    0x22c0ce2: jmp    1f86f30 <std::__1::vector<GameCore::Definition::DiplomaticTriggeredTransition*, std::__1::allocator<GameCore::Definition::DiplomaticTriggeredTransition*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c0ce0);
}

// XP2 pending 0x22c0d00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::size() const {
    /* XP2 assembly
    0x22c0d00: mov    rax,QWORD PTR [rdi+0x8]
    0x22c0d04: sub    rax,QWORD PTR [rdi]
    0x22c0d07: shr    rax,0x3
    0x22c0d0b: ret
    */
    xp2::unimplemented(0x22c0d00);
}

// XP2 pending 0x22c0d10
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">>::push_back(GameCore::Definition::DiplomaticTriggeredTransition * value) {
    /* XP2 assembly
    0x22c0d10: push   rax
    0x22c0d11: mov    QWORD PTR [rsp],rsi
    0x22c0d15: mov    rax,QWORD PTR [rdi+0x8]
    0x22c0d19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c0d1d: jae    22c0d2d
    0x22c0d1f: mov    rcx,QWORD PTR [rsp]
    0x22c0d23: mov    QWORD PTR [rax],rcx
    0x22c0d26: add    QWORD PTR [rdi+0x8],0x8
    0x22c0d2b: pop    rax
    0x22c0d2c: ret
    0x22c0d2d: mov    rsi,rsp
    0x22c0d30: call   1dfed20 <void std::__1::vector<GameCore::Definition::DiplomaticTriggeredTransition*, std::__1::allocator<GameCore::Definition::DiplomaticTriggeredTransition*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticTriggeredTransition*>(GameCore::Definition::DiplomaticTriggeredTransition*&&)@plt>
    0x22c0d35: pop    rax
    0x22c0d36: ret
    */
    xp2::unimplemented(0x22c0d10);
}

// XP2 pending 0x22468b0
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::DefinitionCollection() {
    /* XP2 assembly
    0x22468b0: xorps  xmm0,xmm0
    0x22468b3: movups XMMWORD PTR [rdi],xmm0
    0x22468b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22468be: ret
    */
    xp2::unimplemented(0x22468b0);
}

// XP2 pending 0x22496b0
DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22496b0: push   rbx
    0x22496b1: mov    rbx,rdi
    0x22496b4: call   1e2a4a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::clear()@plt>
    0x22496b9: mov    rdi,rbx
    0x22496bc: pop    rbx
    0x22496bd: jmp    1edd540 <std::__1::__vector_base<GameCore::Definition::DiplomaticTriggers_RequiredState*, std::__1::allocator<GameCore::Definition::DiplomaticTriggers_RequiredState*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22496b0);
}

// XP2 pending 0x228cbf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::begin() {
    /* XP2 assembly
    0x228cbf0: mov    rax,QWORD PTR [rdi]
    0x228cbf3: ret
    */
    xp2::unimplemented(0x228cbf0);
}

// XP2 pending 0x228cc00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::end() {
    /* XP2 assembly
    0x228cc00: mov    rax,QWORD PTR [rdi+0x8]
    0x228cc04: ret
    */
    xp2::unimplemented(0x228cc00);
}

// XP2 pending 0x229fc60
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::clear() {
    /* XP2 assembly
    0x229fc60: push   r15
    0x229fc62: push   r14
    0x229fc64: push   rbx
    0x229fc65: mov    r14,rdi
    0x229fc68: mov    rbx,QWORD PTR [r14]
    0x229fc6b: mov    r15,QWORD PTR [r14+0x8]
    0x229fc6f: cmp    rbx,r15
    0x229fc72: je     229fc97
    0x229fc74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fc80: mov    rdi,QWORD PTR [rbx]
    0x229fc83: test   rdi,rdi
    0x229fc86: je     229fc8e
    0x229fc88: mov    rax,QWORD PTR [rdi]
    0x229fc8b: call   QWORD PTR [rax+0x8]
    0x229fc8e: add    rbx,0x8
    0x229fc92: cmp    r15,rbx
    0x229fc95: jne    229fc80
    0x229fc97: mov    rax,QWORD PTR [r14]
    0x229fc9a: mov    QWORD PTR [r14+0x8],rax
    0x229fc9e: pop    rbx
    0x229fc9f: pop    r14
    0x229fca1: pop    r15
    0x229fca3: ret
    */
    xp2::unimplemented(0x229fc60);
}

// XP2 pending 0x22c0fe0
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c0fe0: mov    esi,esi
    0x22c0fe2: jmp    1f78b20 <std::__1::vector<GameCore::Definition::DiplomaticTriggers_RequiredState*, std::__1::allocator<GameCore::Definition::DiplomaticTriggers_RequiredState*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c0fe0);
}

// XP2 pending 0x22c1000
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::size() const {
    /* XP2 assembly
    0x22c1000: mov    rax,QWORD PTR [rdi+0x8]
    0x22c1004: sub    rax,QWORD PTR [rdi]
    0x22c1007: shr    rax,0x3
    0x22c100b: ret
    */
    xp2::unimplemented(0x22c1000);
}

// XP2 pending 0x22c1010
void DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">>::push_back(GameCore::Definition::DiplomaticTriggers_RequiredState * value) {
    /* XP2 assembly
    0x22c1010: push   rax
    0x22c1011: mov    QWORD PTR [rsp],rsi
    0x22c1015: mov    rax,QWORD PTR [rdi+0x8]
    0x22c1019: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c101d: jae    22c102d
    0x22c101f: mov    rcx,QWORD PTR [rsp]
    0x22c1023: mov    QWORD PTR [rax],rcx
    0x22c1026: add    QWORD PTR [rdi+0x8],0x8
    0x22c102b: pop    rax
    0x22c102c: ret
    0x22c102d: mov    rsi,rsp
    0x22c1030: call   1fb0610 <void std::__1::vector<GameCore::Definition::DiplomaticTriggers_RequiredState*, std::__1::allocator<GameCore::Definition::DiplomaticTriggers_RequiredState*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticTriggers_RequiredState*>(GameCore::Definition::DiplomaticTriggers_RequiredState*&&)@plt>
    0x22c1035: pop    rax
    0x22c1036: ret
    */
    xp2::unimplemented(0x22c1010);
}

// XP2 pending 0x2246900
DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246900: xorps  xmm0,xmm0
    0x2246903: movups XMMWORD PTR [rdi],xmm0
    0x2246906: mov    QWORD PTR [rdi+0x10],0x0
    0x224690e: ret
    */
    xp2::unimplemented(0x2246900);
}

// XP2 pending 0x2249610
DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249610: push   rbx
    0x2249611: mov    rbx,rdi
    0x2249614: call   1e5d4c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::clear()@plt>
    0x2249619: mov    rdi,rbx
    0x224961c: pop    rbx
    0x224961d: jmp    1f2c810 <std::__1::__vector_base<GameCore::Definition::District_Adjacency*, std::__1::allocator<GameCore::Definition::District_Adjacency*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249610);
}

// XP2 pending 0x228d580
const GameCore::Definition::District_Adjacency * DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228d580: push   rbp
    0x228d581: push   r15
    0x228d583: push   r14
    0x228d585: push   rbx
    0x228d586: push   rax
    0x228d587: mov    r14d,esi
    0x228d58a: mov    rbp,QWORD PTR [rdi]
    0x228d58d: mov    r15,QWORD PTR [rdi+0x8]
    0x228d591: cmp    rbp,r15
    0x228d594: je     228d5ba
    0x228d596: cs nop WORD PTR [rax+rax*1+0x0]
    0x228d5a0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228d5a4: mov    rdi,rbx
    0x228d5a7: call   1f47d00 <GameCore::Definition::District_Adjacency::GetDatabaseRowId() const@plt>
    0x228d5ac: cmp    eax,r14d
    0x228d5af: je     228d5bc
    0x228d5b1: add    rbp,0x8
    0x228d5b5: cmp    r15,rbp
    0x228d5b8: jne    228d5a0
    0x228d5ba: xor    ebx,ebx
    0x228d5bc: mov    rax,rbx
    0x228d5bf: add    rsp,0x8
    0x228d5c3: pop    rbx
    0x228d5c4: pop    r14
    0x228d5c6: pop    r15
    0x228d5c8: pop    rbp
    0x228d5c9: ret
    */
    xp2::unimplemented(0x228d580);
}

// XP2 pending 0x228fa20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::begin() {
    /* XP2 assembly
    0x228fa20: mov    rax,QWORD PTR [rdi]
    0x228fa23: ret
    */
    xp2::unimplemented(0x228fa20);
}

// XP2 pending 0x228fa30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::end() {
    /* XP2 assembly
    0x228fa30: mov    rax,QWORD PTR [rdi+0x8]
    0x228fa34: ret
    */
    xp2::unimplemented(0x228fa30);
}

// XP2 pending 0x229fe90
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::clear() {
    /* XP2 assembly
    0x229fe90: push   r15
    0x229fe92: push   r14
    0x229fe94: push   rbx
    0x229fe95: mov    r14,rdi
    0x229fe98: mov    rbx,QWORD PTR [r14]
    0x229fe9b: mov    r15,QWORD PTR [r14+0x8]
    0x229fe9f: cmp    rbx,r15
    0x229fea2: je     229fec7
    0x229fea4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229feb0: mov    rdi,QWORD PTR [rbx]
    0x229feb3: test   rdi,rdi
    0x229feb6: je     229febe
    0x229feb8: mov    rax,QWORD PTR [rdi]
    0x229febb: call   QWORD PTR [rax+0x8]
    0x229febe: add    rbx,0x8
    0x229fec2: cmp    r15,rbx
    0x229fec5: jne    229feb0
    0x229fec7: mov    rax,QWORD PTR [r14]
    0x229feca: mov    QWORD PTR [r14+0x8],rax
    0x229fece: pop    rbx
    0x229fecf: pop    r14
    0x229fed1: pop    r15
    0x229fed3: ret
    */
    xp2::unimplemented(0x229fe90);
}

// XP2 pending 0x22c3340
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c3340: mov    esi,esi
    0x22c3342: jmp    1f2cae0 <std::__1::vector<GameCore::Definition::District_Adjacency*, std::__1::allocator<GameCore::Definition::District_Adjacency*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c3340);
}

// XP2 pending 0x22c3360
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::size() const {
    /* XP2 assembly
    0x22c3360: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3364: sub    rax,QWORD PTR [rdi]
    0x22c3367: shr    rax,0x3
    0x22c336b: ret
    */
    xp2::unimplemented(0x22c3360);
}

// XP2 pending 0x22c3370
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::push_back(GameCore::Definition::District_Adjacency * value) {
    /* XP2 assembly
    0x22c3370: push   rax
    0x22c3371: mov    QWORD PTR [rsp],rsi
    0x22c3375: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3379: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c337d: jae    22c338d
    0x22c337f: mov    rcx,QWORD PTR [rsp]
    0x22c3383: mov    QWORD PTR [rax],rcx
    0x22c3386: add    QWORD PTR [rdi+0x8],0x8
    0x22c338b: pop    rax
    0x22c338c: ret
    0x22c338d: mov    rsi,rsp
    0x22c3390: call   1f2eb30 <void std::__1::vector<GameCore::Definition::District_Adjacency*, std::__1::allocator<GameCore::Definition::District_Adjacency*> >::__emplace_back_slow_path<GameCore::Definition::District_Adjacency*>(GameCore::Definition::District_Adjacency*&&)@plt>
    0x22c3395: pop    rax
    0x22c3396: ret
    */
    xp2::unimplemented(0x22c3370);
}

// XP2 pending 0x2246910
DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246910: xorps  xmm0,xmm0
    0x2246913: movups XMMWORD PTR [rdi],xmm0
    0x2246916: mov    QWORD PTR [rdi+0x10],0x0
    0x224691e: ret
    */
    xp2::unimplemented(0x2246910);
}

// XP2 pending 0x22495f0
DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22495f0: push   rbx
    0x22495f1: mov    rbx,rdi
    0x22495f4: call   1f4c650 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::clear()@plt>
    0x22495f9: mov    rdi,rbx
    0x22495fc: pop    rbx
    0x22495fd: jmp    1e446e0 <std::__1::__vector_base<GameCore::Definition::District_BuildChargeProduction*, std::__1::allocator<GameCore::Definition::District_BuildChargeProduction*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22495f0);
}

// XP2 pending 0x229ff00
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::clear() {
    /* XP2 assembly
    0x229ff00: push   r15
    0x229ff02: push   r14
    0x229ff04: push   rbx
    0x229ff05: mov    r14,rdi
    0x229ff08: mov    rbx,QWORD PTR [r14]
    0x229ff0b: mov    r15,QWORD PTR [r14+0x8]
    0x229ff0f: cmp    rbx,r15
    0x229ff12: je     229ff37
    0x229ff14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ff20: mov    rdi,QWORD PTR [rbx]
    0x229ff23: test   rdi,rdi
    0x229ff26: je     229ff2e
    0x229ff28: mov    rax,QWORD PTR [rdi]
    0x229ff2b: call   QWORD PTR [rax+0x8]
    0x229ff2e: add    rbx,0x8
    0x229ff32: cmp    r15,rbx
    0x229ff35: jne    229ff20
    0x229ff37: mov    rax,QWORD PTR [r14]
    0x229ff3a: mov    QWORD PTR [r14+0x8],rax
    0x229ff3e: pop    rbx
    0x229ff3f: pop    r14
    0x229ff41: pop    r15
    0x229ff43: ret
    */
    xp2::unimplemented(0x229ff00);
}

// XP2 pending 0x22c3640
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c3640: mov    esi,esi
    0x22c3642: jmp    1f0ba50 <std::__1::vector<GameCore::Definition::District_BuildChargeProduction*, std::__1::allocator<GameCore::Definition::District_BuildChargeProduction*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c3640);
}

// XP2 pending 0x22c3660
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::size() const {
    /* XP2 assembly
    0x22c3660: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3664: sub    rax,QWORD PTR [rdi]
    0x22c3667: shr    rax,0x3
    0x22c366b: ret
    */
    xp2::unimplemented(0x22c3660);
}

// XP2 pending 0x22c3670
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::push_back(GameCore::Definition::District_BuildChargeProduction * value) {
    /* XP2 assembly
    0x22c3670: push   rax
    0x22c3671: mov    QWORD PTR [rsp],rsi
    0x22c3675: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3679: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c367d: jae    22c368d
    0x22c367f: mov    rcx,QWORD PTR [rsp]
    0x22c3683: mov    QWORD PTR [rax],rcx
    0x22c3686: add    QWORD PTR [rdi+0x8],0x8
    0x22c368b: pop    rax
    0x22c368c: ret
    0x22c368d: mov    rsi,rsp
    0x22c3690: call   1e24090 <void std::__1::vector<GameCore::Definition::District_BuildChargeProduction*, std::__1::allocator<GameCore::Definition::District_BuildChargeProduction*> >::__emplace_back_slow_path<GameCore::Definition::District_BuildChargeProduction*>(GameCore::Definition::District_BuildChargeProduction*&&)@plt>
    0x22c3695: pop    rax
    0x22c3696: ret
    */
    xp2::unimplemented(0x22c3670);
}

// XP2 pending 0x231ba70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::begin() {
    /* XP2 assembly
    0x231ba70: mov    rax,QWORD PTR [rdi]
    0x231ba73: ret
    */
    xp2::unimplemented(0x231ba70);
}

// XP2 pending 0x231ba80
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::end() {
    /* XP2 assembly
    0x231ba80: mov    rax,QWORD PTR [rdi+0x8]
    0x231ba84: ret
    */
    xp2::unimplemented(0x231ba80);
}

// XP2 pending 0x2d93700
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::begin() const {
    /* XP2 assembly
    0x2d93700: mov    rax,QWORD PTR [rdi]
    0x2d93703: ret
    */
    xp2::unimplemented(0x2d93700);
}

// XP2 pending 0x2d93710
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">>::end() const {
    /* XP2 assembly
    0x2d93710: mov    rax,QWORD PTR [rdi+0x8]
    0x2d93714: ret
    */
    xp2::unimplemented(0x2d93710);
}

// XP2 pending 0x2246920
DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246920: xorps  xmm0,xmm0
    0x2246923: movups XMMWORD PTR [rdi],xmm0
    0x2246926: mov    QWORD PTR [rdi+0x10],0x0
    0x224692e: ret
    */
    xp2::unimplemented(0x2246920);
}

// XP2 pending 0x22495d0
DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22495d0: push   rbx
    0x22495d1: mov    rbx,rdi
    0x22495d4: call   1eeb4a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::clear()@plt>
    0x22495d9: mov    rdi,rbx
    0x22495dc: pop    rbx
    0x22495dd: jmp    1e409e0 <std::__1::__vector_base<GameCore::Definition::District_CitizenGreatPersonPoint*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22495d0);
}

// XP2 pending 0x228dcb0
const GameCore::Definition::District_CitizenGreatPersonPoint * DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228dcb0: push   rbp
    0x228dcb1: push   r15
    0x228dcb3: push   r14
    0x228dcb5: push   rbx
    0x228dcb6: push   rax
    0x228dcb7: mov    r14d,esi
    0x228dcba: mov    rbp,QWORD PTR [rdi]
    0x228dcbd: mov    r15,QWORD PTR [rdi+0x8]
    0x228dcc1: cmp    rbp,r15
    0x228dcc4: je     228dcea
    0x228dcc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228dcd0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228dcd4: mov    rdi,rbx
    0x228dcd7: call   1f55dc0 <GameCore::Definition::District_CitizenGreatPersonPoint::GetDatabaseRowId() const@plt>
    0x228dcdc: cmp    eax,r14d
    0x228dcdf: je     228dcec
    0x228dce1: add    rbp,0x8
    0x228dce5: cmp    r15,rbp
    0x228dce8: jne    228dcd0
    0x228dcea: xor    ebx,ebx
    0x228dcec: mov    rax,rbx
    0x228dcef: add    rsp,0x8
    0x228dcf3: pop    rbx
    0x228dcf4: pop    r14
    0x228dcf6: pop    r15
    0x228dcf8: pop    rbp
    0x228dcf9: ret
    */
    xp2::unimplemented(0x228dcb0);
}

// XP2 pending 0x228fac0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::begin() {
    /* XP2 assembly
    0x228fac0: mov    rax,QWORD PTR [rdi]
    0x228fac3: ret
    */
    xp2::unimplemented(0x228fac0);
}

// XP2 pending 0x228fad0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::end() {
    /* XP2 assembly
    0x228fad0: mov    rax,QWORD PTR [rdi+0x8]
    0x228fad4: ret
    */
    xp2::unimplemented(0x228fad0);
}

// XP2 pending 0x229ff70
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::clear() {
    /* XP2 assembly
    0x229ff70: push   r15
    0x229ff72: push   r14
    0x229ff74: push   rbx
    0x229ff75: mov    r14,rdi
    0x229ff78: mov    rbx,QWORD PTR [r14]
    0x229ff7b: mov    r15,QWORD PTR [r14+0x8]
    0x229ff7f: cmp    rbx,r15
    0x229ff82: je     229ffa7
    0x229ff84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ff90: mov    rdi,QWORD PTR [rbx]
    0x229ff93: test   rdi,rdi
    0x229ff96: je     229ff9e
    0x229ff98: mov    rax,QWORD PTR [rdi]
    0x229ff9b: call   QWORD PTR [rax+0x8]
    0x229ff9e: add    rbx,0x8
    0x229ffa2: cmp    r15,rbx
    0x229ffa5: jne    229ff90
    0x229ffa7: mov    rax,QWORD PTR [r14]
    0x229ffaa: mov    QWORD PTR [r14+0x8],rax
    0x229ffae: pop    rbx
    0x229ffaf: pop    r14
    0x229ffb1: pop    r15
    0x229ffb3: ret
    */
    xp2::unimplemented(0x229ff70);
}

// XP2 pending 0x22c3940
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c3940: mov    esi,esi
    0x22c3942: jmp    1ef2d50 <std::__1::vector<GameCore::Definition::District_CitizenGreatPersonPoint*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c3940);
}

// XP2 pending 0x22c3960
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::size() const {
    /* XP2 assembly
    0x22c3960: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3964: sub    rax,QWORD PTR [rdi]
    0x22c3967: shr    rax,0x3
    0x22c396b: ret
    */
    xp2::unimplemented(0x22c3960);
}

// XP2 pending 0x22c3970
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::push_back(GameCore::Definition::District_CitizenGreatPersonPoint * value) {
    /* XP2 assembly
    0x22c3970: push   rax
    0x22c3971: mov    QWORD PTR [rsp],rsi
    0x22c3975: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3979: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c397d: jae    22c398d
    0x22c397f: mov    rcx,QWORD PTR [rsp]
    0x22c3983: mov    QWORD PTR [rax],rcx
    0x22c3986: add    QWORD PTR [rdi+0x8],0x8
    0x22c398b: pop    rax
    0x22c398c: ret
    0x22c398d: mov    rsi,rsp
    0x22c3990: call   1e61de0 <void std::__1::vector<GameCore::Definition::District_CitizenGreatPersonPoint*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint*> >::__emplace_back_slow_path<GameCore::Definition::District_CitizenGreatPersonPoint*>(GameCore::Definition::District_CitizenGreatPersonPoint*&&)@plt>
    0x22c3995: pop    rax
    0x22c3996: ret
    */
    xp2::unimplemented(0x22c3970);
}

// XP2 pending 0x2b14630
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::begin() const {
    /* XP2 assembly
    0x2b14630: mov    rax,QWORD PTR [rdi]
    0x2b14633: ret
    */
    xp2::unimplemented(0x2b14630);
}

// XP2 pending 0x2b14640
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::end() const {
    /* XP2 assembly
    0x2b14640: mov    rax,QWORD PTR [rdi+0x8]
    0x2b14644: ret
    */
    xp2::unimplemented(0x2b14640);
}

// XP2 pending 0x2246930
DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246930: xorps  xmm0,xmm0
    0x2246933: movups XMMWORD PTR [rdi],xmm0
    0x2246936: mov    QWORD PTR [rdi+0x10],0x0
    0x224693e: ret
    */
    xp2::unimplemented(0x2246930);
}

// XP2 pending 0x22495b0
DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22495b0: push   rbx
    0x22495b1: mov    rbx,rdi
    0x22495b4: call   1eea210 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::clear()@plt>
    0x22495b9: mov    rdi,rbx
    0x22495bc: pop    rbx
    0x22495bd: jmp    1ebead0 <std::__1::__vector_base<GameCore::Definition::District_CitizenYieldChange*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22495b0);
}

// XP2 pending 0x228e030
const GameCore::Definition::District_CitizenYieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228e030: push   rbp
    0x228e031: push   r15
    0x228e033: push   r14
    0x228e035: push   rbx
    0x228e036: push   rax
    0x228e037: mov    r14d,esi
    0x228e03a: mov    rbp,QWORD PTR [rdi]
    0x228e03d: mov    r15,QWORD PTR [rdi+0x8]
    0x228e041: cmp    rbp,r15
    0x228e044: je     228e06a
    0x228e046: cs nop WORD PTR [rax+rax*1+0x0]
    0x228e050: mov    rbx,QWORD PTR [rbp+0x0]
    0x228e054: mov    rdi,rbx
    0x228e057: call   1f21330 <GameCore::Definition::District_CitizenYieldChange::GetDatabaseRowId() const@plt>
    0x228e05c: cmp    eax,r14d
    0x228e05f: je     228e06c
    0x228e061: add    rbp,0x8
    0x228e065: cmp    r15,rbp
    0x228e068: jne    228e050
    0x228e06a: xor    ebx,ebx
    0x228e06c: mov    rax,rbx
    0x228e06f: add    rsp,0x8
    0x228e073: pop    rbx
    0x228e074: pop    r14
    0x228e076: pop    r15
    0x228e078: pop    rbp
    0x228e079: ret
    */
    xp2::unimplemented(0x228e030);
}

// XP2 pending 0x228fb40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::begin() {
    /* XP2 assembly
    0x228fb40: mov    rax,QWORD PTR [rdi]
    0x228fb43: ret
    */
    xp2::unimplemented(0x228fb40);
}

// XP2 pending 0x228fb50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::end() {
    /* XP2 assembly
    0x228fb50: mov    rax,QWORD PTR [rdi+0x8]
    0x228fb54: ret
    */
    xp2::unimplemented(0x228fb50);
}

// XP2 pending 0x229ffe0
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::clear() {
    /* XP2 assembly
    0x229ffe0: push   r15
    0x229ffe2: push   r14
    0x229ffe4: push   rbx
    0x229ffe5: mov    r14,rdi
    0x229ffe8: mov    rbx,QWORD PTR [r14]
    0x229ffeb: mov    r15,QWORD PTR [r14+0x8]
    0x229ffef: cmp    rbx,r15
    0x229fff2: je     22a0017
    0x229fff4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0000: mov    rdi,QWORD PTR [rbx]
    0x22a0003: test   rdi,rdi
    0x22a0006: je     22a000e
    0x22a0008: mov    rax,QWORD PTR [rdi]
    0x22a000b: call   QWORD PTR [rax+0x8]
    0x22a000e: add    rbx,0x8
    0x22a0012: cmp    r15,rbx
    0x22a0015: jne    22a0000
    0x22a0017: mov    rax,QWORD PTR [r14]
    0x22a001a: mov    QWORD PTR [r14+0x8],rax
    0x22a001e: pop    rbx
    0x22a001f: pop    r14
    0x22a0021: pop    r15
    0x22a0023: ret
    */
    xp2::unimplemented(0x229ffe0);
}

// XP2 pending 0x22c3c40
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c3c40: mov    esi,esi
    0x22c3c42: jmp    1e7cd20 <std::__1::vector<GameCore::Definition::District_CitizenYieldChange*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c3c40);
}

// XP2 pending 0x22c3c60
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::size() const {
    /* XP2 assembly
    0x22c3c60: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3c64: sub    rax,QWORD PTR [rdi]
    0x22c3c67: shr    rax,0x3
    0x22c3c6b: ret
    */
    xp2::unimplemented(0x22c3c60);
}

// XP2 pending 0x22c3c70
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::push_back(GameCore::Definition::District_CitizenYieldChange * value) {
    /* XP2 assembly
    0x22c3c70: push   rax
    0x22c3c71: mov    QWORD PTR [rsp],rsi
    0x22c3c75: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3c79: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c3c7d: jae    22c3c8d
    0x22c3c7f: mov    rcx,QWORD PTR [rsp]
    0x22c3c83: mov    QWORD PTR [rax],rcx
    0x22c3c86: add    QWORD PTR [rdi+0x8],0x8
    0x22c3c8b: pop    rax
    0x22c3c8c: ret
    0x22c3c8d: mov    rsi,rsp
    0x22c3c90: call   1ee4c30 <void std::__1::vector<GameCore::Definition::District_CitizenYieldChange*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange*> >::__emplace_back_slow_path<GameCore::Definition::District_CitizenYieldChange*>(GameCore::Definition::District_CitizenYieldChange*&&)@plt>
    0x22c3c95: pop    rax
    0x22c3c96: ret
    */
    xp2::unimplemented(0x22c3c70);
}

// XP2 pending 0x2246940
DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246940: xorps  xmm0,xmm0
    0x2246943: movups XMMWORD PTR [rdi],xmm0
    0x2246946: mov    QWORD PTR [rdi+0x10],0x0
    0x224694e: ret
    */
    xp2::unimplemented(0x2246940);
}

// XP2 pending 0x2249590
DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249590: push   rbx
    0x2249591: mov    rbx,rdi
    0x2249594: call   1e73ec0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::clear()@plt>
    0x2249599: mov    rdi,rbx
    0x224959c: pop    rbx
    0x224959d: jmp    1f94780 <std::__1::__vector_base<GameCore::Definition::District_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249590);
}

// XP2 pending 0x228e730
const GameCore::Definition::District_GreatPersonPoint * DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228e730: push   rbp
    0x228e731: push   r15
    0x228e733: push   r14
    0x228e735: push   rbx
    0x228e736: push   rax
    0x228e737: mov    r14d,esi
    0x228e73a: mov    rbp,QWORD PTR [rdi]
    0x228e73d: mov    r15,QWORD PTR [rdi+0x8]
    0x228e741: cmp    rbp,r15
    0x228e744: je     228e76a
    0x228e746: cs nop WORD PTR [rax+rax*1+0x0]
    0x228e750: mov    rbx,QWORD PTR [rbp+0x0]
    0x228e754: mov    rdi,rbx
    0x228e757: call   1e15620 <GameCore::Definition::District_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x228e75c: cmp    eax,r14d
    0x228e75f: je     228e76c
    0x228e761: add    rbp,0x8
    0x228e765: cmp    r15,rbp
    0x228e768: jne    228e750
    0x228e76a: xor    ebx,ebx
    0x228e76c: mov    rax,rbx
    0x228e76f: add    rsp,0x8
    0x228e773: pop    rbx
    0x228e774: pop    r14
    0x228e776: pop    r15
    0x228e778: pop    rbp
    0x228e779: ret
    */
    xp2::unimplemented(0x228e730);
}

// XP2 pending 0x228fbc0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::begin() {
    /* XP2 assembly
    0x228fbc0: mov    rax,QWORD PTR [rdi]
    0x228fbc3: ret
    */
    xp2::unimplemented(0x228fbc0);
}

// XP2 pending 0x228fbd0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::end() {
    /* XP2 assembly
    0x228fbd0: mov    rax,QWORD PTR [rdi+0x8]
    0x228fbd4: ret
    */
    xp2::unimplemented(0x228fbd0);
}

// XP2 pending 0x22a0050
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::clear() {
    /* XP2 assembly
    0x22a0050: push   r15
    0x22a0052: push   r14
    0x22a0054: push   rbx
    0x22a0055: mov    r14,rdi
    0x22a0058: mov    rbx,QWORD PTR [r14]
    0x22a005b: mov    r15,QWORD PTR [r14+0x8]
    0x22a005f: cmp    rbx,r15
    0x22a0062: je     22a0087
    0x22a0064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0070: mov    rdi,QWORD PTR [rbx]
    0x22a0073: test   rdi,rdi
    0x22a0076: je     22a007e
    0x22a0078: mov    rax,QWORD PTR [rdi]
    0x22a007b: call   QWORD PTR [rax+0x8]
    0x22a007e: add    rbx,0x8
    0x22a0082: cmp    r15,rbx
    0x22a0085: jne    22a0070
    0x22a0087: mov    rax,QWORD PTR [r14]
    0x22a008a: mov    QWORD PTR [r14+0x8],rax
    0x22a008e: pop    rbx
    0x22a008f: pop    r14
    0x22a0091: pop    r15
    0x22a0093: ret
    */
    xp2::unimplemented(0x22a0050);
}

// XP2 pending 0x22c3f40
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c3f40: mov    esi,esi
    0x22c3f42: jmp    1e16980 <std::__1::vector<GameCore::Definition::District_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c3f40);
}

// XP2 pending 0x22c3f60
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::size() const {
    /* XP2 assembly
    0x22c3f60: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3f64: sub    rax,QWORD PTR [rdi]
    0x22c3f67: shr    rax,0x3
    0x22c3f6b: ret
    */
    xp2::unimplemented(0x22c3f60);
}

// XP2 pending 0x22c3f70
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::push_back(GameCore::Definition::District_GreatPersonPoint * value) {
    /* XP2 assembly
    0x22c3f70: push   rax
    0x22c3f71: mov    QWORD PTR [rsp],rsi
    0x22c3f75: mov    rax,QWORD PTR [rdi+0x8]
    0x22c3f79: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c3f7d: jae    22c3f8d
    0x22c3f7f: mov    rcx,QWORD PTR [rsp]
    0x22c3f83: mov    QWORD PTR [rax],rcx
    0x22c3f86: add    QWORD PTR [rdi+0x8],0x8
    0x22c3f8b: pop    rax
    0x22c3f8c: ret
    0x22c3f8d: mov    rsi,rsp
    0x22c3f90: call   1e2fa70 <void std::__1::vector<GameCore::Definition::District_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint*> >::__emplace_back_slow_path<GameCore::Definition::District_GreatPersonPoint*>(GameCore::Definition::District_GreatPersonPoint*&&)@plt>
    0x22c3f95: pop    rax
    0x22c3f96: ret
    */
    xp2::unimplemented(0x22c3f70);
}

// XP2 pending 0x2b145e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::begin() const {
    /* XP2 assembly
    0x2b145e0: mov    rax,QWORD PTR [rdi]
    0x2b145e3: ret
    */
    xp2::unimplemented(0x2b145e0);
}

// XP2 pending 0x2b145f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::end() const {
    /* XP2 assembly
    0x2b145f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2b145f4: ret
    */
    xp2::unimplemented(0x2b145f0);
}

// XP2 pending 0x2246950
DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246950: xorps  xmm0,xmm0
    0x2246953: movups XMMWORD PTR [rdi],xmm0
    0x2246956: mov    QWORD PTR [rdi+0x10],0x0
    0x224695e: ret
    */
    xp2::unimplemented(0x2246950);
}

// XP2 pending 0x2249570
DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249570: push   rbx
    0x2249571: mov    rbx,rdi
    0x2249574: call   1f4a700 <GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::clear()@plt>
    0x2249579: mov    rdi,rbx
    0x224957c: pop    rbx
    0x224957d: jmp    1f26020 <std::__1::__vector_base<GameCore::Definition::District_TradeRouteYield*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249570);
}

// XP2 pending 0x228f5c0
const GameCore::Definition::District_TradeRouteYield * DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228f5c0: push   rbp
    0x228f5c1: push   r15
    0x228f5c3: push   r14
    0x228f5c5: push   rbx
    0x228f5c6: push   rax
    0x228f5c7: mov    r14d,esi
    0x228f5ca: mov    rbp,QWORD PTR [rdi]
    0x228f5cd: mov    r15,QWORD PTR [rdi+0x8]
    0x228f5d1: cmp    rbp,r15
    0x228f5d4: je     228f5fa
    0x228f5d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228f5e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228f5e4: mov    rdi,rbx
    0x228f5e7: call   1f5d010 <GameCore::Definition::District_TradeRouteYield::GetDatabaseRowId() const@plt>
    0x228f5ec: cmp    eax,r14d
    0x228f5ef: je     228f5fc
    0x228f5f1: add    rbp,0x8
    0x228f5f5: cmp    r15,rbp
    0x228f5f8: jne    228f5e0
    0x228f5fa: xor    ebx,ebx
    0x228f5fc: mov    rax,rbx
    0x228f5ff: add    rsp,0x8
    0x228f603: pop    rbx
    0x228f604: pop    r14
    0x228f606: pop    r15
    0x228f608: pop    rbp
    0x228f609: ret
    */
    xp2::unimplemented(0x228f5c0);
}

// XP2 pending 0x228fc40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::begin() {
    /* XP2 assembly
    0x228fc40: mov    rax,QWORD PTR [rdi]
    0x228fc43: ret
    */
    xp2::unimplemented(0x228fc40);
}

// XP2 pending 0x228fc50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::end() {
    /* XP2 assembly
    0x228fc50: mov    rax,QWORD PTR [rdi+0x8]
    0x228fc54: ret
    */
    xp2::unimplemented(0x228fc50);
}

// XP2 pending 0x22a00c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::clear() {
    /* XP2 assembly
    0x22a00c0: push   r15
    0x22a00c2: push   r14
    0x22a00c4: push   rbx
    0x22a00c5: mov    r14,rdi
    0x22a00c8: mov    rbx,QWORD PTR [r14]
    0x22a00cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a00cf: cmp    rbx,r15
    0x22a00d2: je     22a00f7
    0x22a00d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a00e0: mov    rdi,QWORD PTR [rbx]
    0x22a00e3: test   rdi,rdi
    0x22a00e6: je     22a00ee
    0x22a00e8: mov    rax,QWORD PTR [rdi]
    0x22a00eb: call   QWORD PTR [rax+0x8]
    0x22a00ee: add    rbx,0x8
    0x22a00f2: cmp    r15,rbx
    0x22a00f5: jne    22a00e0
    0x22a00f7: mov    rax,QWORD PTR [r14]
    0x22a00fa: mov    QWORD PTR [r14+0x8],rax
    0x22a00fe: pop    rbx
    0x22a00ff: pop    r14
    0x22a0101: pop    r15
    0x22a0103: ret
    */
    xp2::unimplemented(0x22a00c0);
}

// XP2 pending 0x22c4240
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c4240: mov    esi,esi
    0x22c4242: jmp    1e12b30 <std::__1::vector<GameCore::Definition::District_TradeRouteYield*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c4240);
}

// XP2 pending 0x22c4260
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::size() const {
    /* XP2 assembly
    0x22c4260: mov    rax,QWORD PTR [rdi+0x8]
    0x22c4264: sub    rax,QWORD PTR [rdi]
    0x22c4267: shr    rax,0x3
    0x22c426b: ret
    */
    xp2::unimplemented(0x22c4260);
}

// XP2 pending 0x22c4270
void DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::push_back(GameCore::Definition::District_TradeRouteYield * value) {
    /* XP2 assembly
    0x22c4270: push   rax
    0x22c4271: mov    QWORD PTR [rsp],rsi
    0x22c4275: mov    rax,QWORD PTR [rdi+0x8]
    0x22c4279: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c427d: jae    22c428d
    0x22c427f: mov    rcx,QWORD PTR [rsp]
    0x22c4283: mov    QWORD PTR [rax],rcx
    0x22c4286: add    QWORD PTR [rdi+0x8],0x8
    0x22c428b: pop    rax
    0x22c428c: ret
    0x22c428d: mov    rsi,rsp
    0x22c4290: call   1f357f0 <void std::__1::vector<GameCore::Definition::District_TradeRouteYield*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield*> >::__emplace_back_slow_path<GameCore::Definition::District_TradeRouteYield*>(GameCore::Definition::District_TradeRouteYield*&&)@plt>
    0x22c4295: pop    rax
    0x22c4296: ret
    */
    xp2::unimplemented(0x22c4270);
}

// XP2 pending 0x2c0d6a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::begin() const {
    /* XP2 assembly
    0x2c0d6a0: mov    rax,QWORD PTR [rdi]
    0x2c0d6a3: ret
    */
    xp2::unimplemented(0x2c0d6a0);
}

// XP2 pending 0x2c0d6b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::end() const {
    /* XP2 assembly
    0x2c0d6b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c0d6b4: ret
    */
    xp2::unimplemented(0x2c0d6b0);
}

// XP2 pending 0x22469a0
DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::DefinitionCollection() {
    /* XP2 assembly
    0x22469a0: xorps  xmm0,xmm0
    0x22469a3: movups XMMWORD PTR [rdi],xmm0
    0x22469a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22469ae: ret
    */
    xp2::unimplemented(0x22469a0);
}

// XP2 pending 0x22494d0
DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22494d0: push   rbx
    0x22494d1: mov    rbx,rdi
    0x22494d4: call   1e1ff90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::clear()@plt>
    0x22494d9: mov    rdi,rbx
    0x22494dc: pop    rbx
    0x22494dd: jmp    1e8e400 <std::__1::__vector_base<GameCore::Definition::EmergencyBuff*, std::__1::allocator<GameCore::Definition::EmergencyBuff*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22494d0);
}

// XP2 pending 0x228fce0
const GameCore::Definition::EmergencyBuff * DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228fce0: push   rbp
    0x228fce1: push   r15
    0x228fce3: push   r14
    0x228fce5: push   rbx
    0x228fce6: push   rax
    0x228fce7: mov    r14d,esi
    0x228fcea: mov    rbp,QWORD PTR [rdi]
    0x228fced: mov    r15,QWORD PTR [rdi+0x8]
    0x228fcf1: cmp    rbp,r15
    0x228fcf4: je     228fd1a
    0x228fcf6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228fd00: mov    rbx,QWORD PTR [rbp+0x0]
    0x228fd04: mov    rdi,rbx
    0x228fd07: call   1f723e0 <GameCore::Definition::EmergencyBuff::GetDatabaseRowId() const@plt>
    0x228fd0c: cmp    eax,r14d
    0x228fd0f: je     228fd1c
    0x228fd11: add    rbp,0x8
    0x228fd15: cmp    r15,rbp
    0x228fd18: jne    228fd00
    0x228fd1a: xor    ebx,ebx
    0x228fd1c: mov    rax,rbx
    0x228fd1f: add    rsp,0x8
    0x228fd23: pop    rbx
    0x228fd24: pop    r14
    0x228fd26: pop    r15
    0x228fd28: pop    rbp
    0x228fd29: ret
    */
    xp2::unimplemented(0x228fce0);
}

// XP2 pending 0x2290c00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::begin() {
    /* XP2 assembly
    0x2290c00: mov    rax,QWORD PTR [rdi]
    0x2290c03: ret
    */
    xp2::unimplemented(0x2290c00);
}

// XP2 pending 0x2290c10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::end() {
    /* XP2 assembly
    0x2290c10: mov    rax,QWORD PTR [rdi+0x8]
    0x2290c14: ret
    */
    xp2::unimplemented(0x2290c10);
}

// XP2 pending 0x22a02f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::clear() {
    /* XP2 assembly
    0x22a02f0: push   r15
    0x22a02f2: push   r14
    0x22a02f4: push   rbx
    0x22a02f5: mov    r14,rdi
    0x22a02f8: mov    rbx,QWORD PTR [r14]
    0x22a02fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a02ff: cmp    rbx,r15
    0x22a0302: je     22a0327
    0x22a0304: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0310: mov    rdi,QWORD PTR [rbx]
    0x22a0313: test   rdi,rdi
    0x22a0316: je     22a031e
    0x22a0318: mov    rax,QWORD PTR [rdi]
    0x22a031b: call   QWORD PTR [rax+0x8]
    0x22a031e: add    rbx,0x8
    0x22a0322: cmp    r15,rbx
    0x22a0325: jne    22a0310
    0x22a0327: mov    rax,QWORD PTR [r14]
    0x22a032a: mov    QWORD PTR [r14+0x8],rax
    0x22a032e: pop    rbx
    0x22a032f: pop    r14
    0x22a0331: pop    r15
    0x22a0333: ret
    */
    xp2::unimplemented(0x22a02f0);
}

// XP2 pending 0x22c65d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c65d0: mov    esi,esi
    0x22c65d2: jmp    1eacf60 <std::__1::vector<GameCore::Definition::EmergencyBuff*, std::__1::allocator<GameCore::Definition::EmergencyBuff*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c65d0);
}

// XP2 pending 0x22c65f0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::size() const {
    /* XP2 assembly
    0x22c65f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c65f4: sub    rax,QWORD PTR [rdi]
    0x22c65f7: shr    rax,0x3
    0x22c65fb: ret
    */
    xp2::unimplemented(0x22c65f0);
}

// XP2 pending 0x22c6600
void DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::push_back(GameCore::Definition::EmergencyBuff * value) {
    /* XP2 assembly
    0x22c6600: push   rax
    0x22c6601: mov    QWORD PTR [rsp],rsi
    0x22c6605: mov    rax,QWORD PTR [rdi+0x8]
    0x22c6609: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c660d: jae    22c661d
    0x22c660f: mov    rcx,QWORD PTR [rsp]
    0x22c6613: mov    QWORD PTR [rax],rcx
    0x22c6616: add    QWORD PTR [rdi+0x8],0x8
    0x22c661b: pop    rax
    0x22c661c: ret
    0x22c661d: mov    rsi,rsp
    0x22c6620: call   1e22d60 <void std::__1::vector<GameCore::Definition::EmergencyBuff*, std::__1::allocator<GameCore::Definition::EmergencyBuff*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyBuff*>(GameCore::Definition::EmergencyBuff*&&)@plt>
    0x22c6625: pop    rax
    0x22c6626: ret
    */
    xp2::unimplemented(0x22c6600);
}

// XP2 pending 0x22469c0
DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::DefinitionCollection() {
    /* XP2 assembly
    0x22469c0: xorps  xmm0,xmm0
    0x22469c3: movups XMMWORD PTR [rdi],xmm0
    0x22469c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22469ce: ret
    */
    xp2::unimplemented(0x22469c0);
}

// XP2 pending 0x2249490
DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249490: push   rbx
    0x2249491: mov    rbx,rdi
    0x2249494: call   1e46100 <GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::clear()@plt>
    0x2249499: mov    rdi,rbx
    0x224949c: pop    rbx
    0x224949d: jmp    1f9cb70 <std::__1::__vector_base<GameCore::Definition::EmergencyReward*, std::__1::allocator<GameCore::Definition::EmergencyReward*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249490);
}

// XP2 pending 0x2290180
const GameCore::Definition::EmergencyReward * DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2290180: push   rbp
    0x2290181: push   r15
    0x2290183: push   r14
    0x2290185: push   rbx
    0x2290186: push   rax
    0x2290187: mov    r14d,esi
    0x229018a: mov    rbp,QWORD PTR [rdi]
    0x229018d: mov    r15,QWORD PTR [rdi+0x8]
    0x2290191: cmp    rbp,r15
    0x2290194: je     22901ba
    0x2290196: cs nop WORD PTR [rax+rax*1+0x0]
    0x22901a0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22901a4: mov    rdi,rbx
    0x22901a7: call   1e45310 <GameCore::Definition::EmergencyReward::GetDatabaseRowId() const@plt>
    0x22901ac: cmp    eax,r14d
    0x22901af: je     22901bc
    0x22901b1: add    rbp,0x8
    0x22901b5: cmp    r15,rbp
    0x22901b8: jne    22901a0
    0x22901ba: xor    ebx,ebx
    0x22901bc: mov    rax,rbx
    0x22901bf: add    rsp,0x8
    0x22901c3: pop    rbx
    0x22901c4: pop    r14
    0x22901c6: pop    r15
    0x22901c8: pop    rbp
    0x22901c9: ret
    */
    xp2::unimplemented(0x2290180);
}

// XP2 pending 0x22a03d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::clear() {
    /* XP2 assembly
    0x22a03d0: push   r15
    0x22a03d2: push   r14
    0x22a03d4: push   rbx
    0x22a03d5: mov    r14,rdi
    0x22a03d8: mov    rbx,QWORD PTR [r14]
    0x22a03db: mov    r15,QWORD PTR [r14+0x8]
    0x22a03df: cmp    rbx,r15
    0x22a03e2: je     22a0407
    0x22a03e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a03f0: mov    rdi,QWORD PTR [rbx]
    0x22a03f3: test   rdi,rdi
    0x22a03f6: je     22a03fe
    0x22a03f8: mov    rax,QWORD PTR [rdi]
    0x22a03fb: call   QWORD PTR [rax+0x8]
    0x22a03fe: add    rbx,0x8
    0x22a0402: cmp    r15,rbx
    0x22a0405: jne    22a03f0
    0x22a0407: mov    rax,QWORD PTR [r14]
    0x22a040a: mov    QWORD PTR [r14+0x8],rax
    0x22a040e: pop    rbx
    0x22a040f: pop    r14
    0x22a0411: pop    r15
    0x22a0413: ret
    */
    xp2::unimplemented(0x22a03d0);
}

// XP2 pending 0x22c7100
void DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c7100: mov    esi,esi
    0x22c7102: jmp    1e1fc10 <std::__1::vector<GameCore::Definition::EmergencyReward*, std::__1::allocator<GameCore::Definition::EmergencyReward*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c7100);
}

// XP2 pending 0x22c7120
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::size() const {
    /* XP2 assembly
    0x22c7120: mov    rax,QWORD PTR [rdi+0x8]
    0x22c7124: sub    rax,QWORD PTR [rdi]
    0x22c7127: shr    rax,0x3
    0x22c712b: ret
    */
    xp2::unimplemented(0x22c7120);
}

// XP2 pending 0x22c7130
void DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::push_back(GameCore::Definition::EmergencyReward * value) {
    /* XP2 assembly
    0x22c7130: push   rax
    0x22c7131: mov    QWORD PTR [rsp],rsi
    0x22c7135: mov    rax,QWORD PTR [rdi+0x8]
    0x22c7139: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c713d: jae    22c714d
    0x22c713f: mov    rcx,QWORD PTR [rsp]
    0x22c7143: mov    QWORD PTR [rax],rcx
    0x22c7146: add    QWORD PTR [rdi+0x8],0x8
    0x22c714b: pop    rax
    0x22c714c: ret
    0x22c714d: mov    rsi,rsp
    0x22c7150: call   1fb5a20 <void std::__1::vector<GameCore::Definition::EmergencyReward*, std::__1::allocator<GameCore::Definition::EmergencyReward*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyReward*>(GameCore::Definition::EmergencyReward*&&)@plt>
    0x22c7155: pop    rax
    0x22c7156: ret
    */
    xp2::unimplemented(0x22c7130);
}

// XP2 pending 0x231bc90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::begin() {
    /* XP2 assembly
    0x231bc90: mov    rax,QWORD PTR [rdi]
    0x231bc93: ret
    */
    xp2::unimplemented(0x231bc90);
}

// XP2 pending 0x231bca0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::end() {
    /* XP2 assembly
    0x231bca0: mov    rax,QWORD PTR [rdi+0x8]
    0x231bca4: ret
    */
    xp2::unimplemented(0x231bca0);
}

// XP2 pending 0x2246a20
DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246a20: xorps  xmm0,xmm0
    0x2246a23: movups XMMWORD PTR [rdi],xmm0
    0x2246a26: mov    QWORD PTR [rdi+0x10],0x0
    0x2246a2e: ret
    */
    xp2::unimplemented(0x2246a20);
}

// XP2 pending 0x22493d0
DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22493d0: push   rbx
    0x22493d1: mov    rbx,rdi
    0x22493d4: call   1ecfe10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::clear()@plt>
    0x22493d9: mov    rdi,rbx
    0x22493dc: pop    rbx
    0x22493dd: jmp    1f4c4d0 <std::__1::__vector_base<GameCore::Definition::ExcludedAdjacency*, std::__1::allocator<GameCore::Definition::ExcludedAdjacency*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22493d0);
}

// XP2 pending 0x2292800
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::begin() {
    /* XP2 assembly
    0x2292800: mov    rax,QWORD PTR [rdi]
    0x2292803: ret
    */
    xp2::unimplemented(0x2292800);
}

// XP2 pending 0x2292810
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::end() {
    /* XP2 assembly
    0x2292810: mov    rax,QWORD PTR [rdi+0x8]
    0x2292814: ret
    */
    xp2::unimplemented(0x2292810);
}

// XP2 pending 0x22a0670
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::clear() {
    /* XP2 assembly
    0x22a0670: push   r15
    0x22a0672: push   r14
    0x22a0674: push   rbx
    0x22a0675: mov    r14,rdi
    0x22a0678: mov    rbx,QWORD PTR [r14]
    0x22a067b: mov    r15,QWORD PTR [r14+0x8]
    0x22a067f: cmp    rbx,r15
    0x22a0682: je     22a06a7
    0x22a0684: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0690: mov    rdi,QWORD PTR [rbx]
    0x22a0693: test   rdi,rdi
    0x22a0696: je     22a069e
    0x22a0698: mov    rax,QWORD PTR [rdi]
    0x22a069b: call   QWORD PTR [rax+0x8]
    0x22a069e: add    rbx,0x8
    0x22a06a2: cmp    r15,rbx
    0x22a06a5: jne    22a0690
    0x22a06a7: mov    rax,QWORD PTR [r14]
    0x22a06aa: mov    QWORD PTR [r14+0x8],rax
    0x22a06ae: pop    rbx
    0x22a06af: pop    r14
    0x22a06b1: pop    r15
    0x22a06b3: ret
    */
    xp2::unimplemented(0x22a0670);
}

// XP2 pending 0x22c9cd0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c9cd0: mov    esi,esi
    0x22c9cd2: jmp    1f127d0 <std::__1::vector<GameCore::Definition::ExcludedAdjacency*, std::__1::allocator<GameCore::Definition::ExcludedAdjacency*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c9cd0);
}

// XP2 pending 0x22c9cf0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::size() const {
    /* XP2 assembly
    0x22c9cf0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c9cf4: sub    rax,QWORD PTR [rdi]
    0x22c9cf7: shr    rax,0x3
    0x22c9cfb: ret
    */
    xp2::unimplemented(0x22c9cf0);
}

// XP2 pending 0x22c9d00
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::push_back(GameCore::Definition::ExcludedAdjacency * value) {
    /* XP2 assembly
    0x22c9d00: push   rax
    0x22c9d01: mov    QWORD PTR [rsp],rsi
    0x22c9d05: mov    rax,QWORD PTR [rdi+0x8]
    0x22c9d09: cmp    rax,QWORD PTR [rdi+0x10]
    0x22c9d0d: jae    22c9d1d
    0x22c9d0f: mov    rcx,QWORD PTR [rsp]
    0x22c9d13: mov    QWORD PTR [rax],rcx
    0x22c9d16: add    QWORD PTR [rdi+0x8],0x8
    0x22c9d1b: pop    rax
    0x22c9d1c: ret
    0x22c9d1d: mov    rsi,rsp
    0x22c9d20: call   1f77460 <void std::__1::vector<GameCore::Definition::ExcludedAdjacency*, std::__1::allocator<GameCore::Definition::ExcludedAdjacency*> >::__emplace_back_slow_path<GameCore::Definition::ExcludedAdjacency*>(GameCore::Definition::ExcludedAdjacency*&&)@plt>
    0x22c9d25: pop    rax
    0x22c9d26: ret
    */
    xp2::unimplemented(0x22c9d00);
}

// XP2 pending 0x2a41470
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::begin() const {
    /* XP2 assembly
    0x2a41470: mov    rax,QWORD PTR [rdi]
    0x2a41473: ret
    */
    xp2::unimplemented(0x2a41470);
}

// XP2 pending 0x2a41480
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">>::end() const {
    /* XP2 assembly
    0x2a41480: mov    rax,QWORD PTR [rdi+0x8]
    0x2a41484: ret
    */
    xp2::unimplemented(0x2a41480);
}

// XP2 pending 0x2246a30
DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246a30: xorps  xmm0,xmm0
    0x2246a33: movups XMMWORD PTR [rdi],xmm0
    0x2246a36: mov    QWORD PTR [rdi+0x10],0x0
    0x2246a3e: ret
    */
    xp2::unimplemented(0x2246a30);
}

// XP2 pending 0x22493b0
DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22493b0: push   rbx
    0x22493b1: mov    rbx,rdi
    0x22493b4: call   1f02c00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::clear()@plt>
    0x22493b9: mov    rdi,rbx
    0x22493bc: pop    rbx
    0x22493bd: jmp    1f3b580 <std::__1::__vector_base<GameCore::Definition::ExcludedDistrict*, std::__1::allocator<GameCore::Definition::ExcludedDistrict*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22493b0);
}

// XP2 pending 0x228e3b0
const GameCore::Definition::ExcludedDistrict * DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228e3b0: push   rbp
    0x228e3b1: push   r15
    0x228e3b3: push   r14
    0x228e3b5: push   rbx
    0x228e3b6: push   rax
    0x228e3b7: mov    r14d,esi
    0x228e3ba: mov    rbp,QWORD PTR [rdi]
    0x228e3bd: mov    r15,QWORD PTR [rdi+0x8]
    0x228e3c1: cmp    rbp,r15
    0x228e3c4: je     228e3ea
    0x228e3c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228e3d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228e3d4: mov    rdi,rbx
    0x228e3d7: call   1f3a540 <GameCore::Definition::ExcludedDistrict::GetDatabaseRowId() const@plt>
    0x228e3dc: cmp    eax,r14d
    0x228e3df: je     228e3ec
    0x228e3e1: add    rbp,0x8
    0x228e3e5: cmp    r15,rbp
    0x228e3e8: jne    228e3d0
    0x228e3ea: xor    ebx,ebx
    0x228e3ec: mov    rax,rbx
    0x228e3ef: add    rsp,0x8
    0x228e3f3: pop    rbx
    0x228e3f4: pop    r14
    0x228e3f6: pop    r15
    0x228e3f8: pop    rbp
    0x228e3f9: ret
    */
    xp2::unimplemented(0x228e3b0);
}

// XP2 pending 0x2292860
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::begin() {
    /* XP2 assembly
    0x2292860: mov    rax,QWORD PTR [rdi]
    0x2292863: ret
    */
    xp2::unimplemented(0x2292860);
}

// XP2 pending 0x2292870
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::end() {
    /* XP2 assembly
    0x2292870: mov    rax,QWORD PTR [rdi+0x8]
    0x2292874: ret
    */
    xp2::unimplemented(0x2292870);
}

// XP2 pending 0x22a06e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::clear() {
    /* XP2 assembly
    0x22a06e0: push   r15
    0x22a06e2: push   r14
    0x22a06e4: push   rbx
    0x22a06e5: mov    r14,rdi
    0x22a06e8: mov    rbx,QWORD PTR [r14]
    0x22a06eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a06ef: cmp    rbx,r15
    0x22a06f2: je     22a0717
    0x22a06f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0700: mov    rdi,QWORD PTR [rbx]
    0x22a0703: test   rdi,rdi
    0x22a0706: je     22a070e
    0x22a0708: mov    rax,QWORD PTR [rdi]
    0x22a070b: call   QWORD PTR [rax+0x8]
    0x22a070e: add    rbx,0x8
    0x22a0712: cmp    r15,rbx
    0x22a0715: jne    22a0700
    0x22a0717: mov    rax,QWORD PTR [r14]
    0x22a071a: mov    QWORD PTR [r14+0x8],rax
    0x22a071e: pop    rbx
    0x22a071f: pop    r14
    0x22a0721: pop    r15
    0x22a0723: ret
    */
    xp2::unimplemented(0x22a06e0);
}

// XP2 pending 0x22c9fd0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c9fd0: mov    esi,esi
    0x22c9fd2: jmp    1e4dbd0 <std::__1::vector<GameCore::Definition::ExcludedDistrict*, std::__1::allocator<GameCore::Definition::ExcludedDistrict*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22c9fd0);
}

// XP2 pending 0x22c9ff0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::size() const {
    /* XP2 assembly
    0x22c9ff0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c9ff4: sub    rax,QWORD PTR [rdi]
    0x22c9ff7: shr    rax,0x3
    0x22c9ffb: ret
    */
    xp2::unimplemented(0x22c9ff0);
}

// XP2 pending 0x22ca000
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::push_back(GameCore::Definition::ExcludedDistrict * value) {
    /* XP2 assembly
    0x22ca000: push   rax
    0x22ca001: mov    QWORD PTR [rsp],rsi
    0x22ca005: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca009: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ca00d: jae    22ca01d
    0x22ca00f: mov    rcx,QWORD PTR [rsp]
    0x22ca013: mov    QWORD PTR [rax],rcx
    0x22ca016: add    QWORD PTR [rdi+0x8],0x8
    0x22ca01b: pop    rax
    0x22ca01c: ret
    0x22ca01d: mov    rsi,rsp
    0x22ca020: call   1e52d70 <void std::__1::vector<GameCore::Definition::ExcludedDistrict*, std::__1::allocator<GameCore::Definition::ExcludedDistrict*> >::__emplace_back_slow_path<GameCore::Definition::ExcludedDistrict*>(GameCore::Definition::ExcludedDistrict*&&)@plt>
    0x22ca025: pop    rax
    0x22ca026: ret
    */
    xp2::unimplemented(0x22ca000);
}

// XP2 pending 0x2246a40
DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246a40: xorps  xmm0,xmm0
    0x2246a43: movups XMMWORD PTR [rdi],xmm0
    0x2246a46: mov    QWORD PTR [rdi+0x10],0x0
    0x2246a4e: ret
    */
    xp2::unimplemented(0x2246a40);
}

// XP2 pending 0x2249390
DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249390: push   rbx
    0x2249391: mov    rbx,rdi
    0x2249394: call   1f89ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::clear()@plt>
    0x2249399: mov    rdi,rbx
    0x224939c: pop    rbx
    0x224939d: jmp    1e88c70 <std::__1::__vector_base<GameCore::Definition::ExcludedGreatPersonClass*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249390);
}

// XP2 pending 0x22928b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::begin() {
    /* XP2 assembly
    0x22928b0: mov    rax,QWORD PTR [rdi]
    0x22928b3: ret
    */
    xp2::unimplemented(0x22928b0);
}

// XP2 pending 0x22928c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::end() {
    /* XP2 assembly
    0x22928c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22928c4: ret
    */
    xp2::unimplemented(0x22928c0);
}

// XP2 pending 0x2295ba0
const GameCore::Definition::ExcludedGreatPersonClass * DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2295ba0: push   rbp
    0x2295ba1: push   r15
    0x2295ba3: push   r14
    0x2295ba5: push   rbx
    0x2295ba6: push   rax
    0x2295ba7: mov    r14d,esi
    0x2295baa: mov    rbp,QWORD PTR [rdi]
    0x2295bad: mov    r15,QWORD PTR [rdi+0x8]
    0x2295bb1: cmp    rbp,r15
    0x2295bb4: je     2295bda
    0x2295bb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2295bc0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2295bc4: mov    rdi,rbx
    0x2295bc7: call   1f91000 <GameCore::Definition::ExcludedGreatPersonClass::GetDatabaseRowId() const@plt>
    0x2295bcc: cmp    eax,r14d
    0x2295bcf: je     2295bdc
    0x2295bd1: add    rbp,0x8
    0x2295bd5: cmp    r15,rbp
    0x2295bd8: jne    2295bc0
    0x2295bda: xor    ebx,ebx
    0x2295bdc: mov    rax,rbx
    0x2295bdf: add    rsp,0x8
    0x2295be3: pop    rbx
    0x2295be4: pop    r14
    0x2295be6: pop    r15
    0x2295be8: pop    rbp
    0x2295be9: ret
    */
    xp2::unimplemented(0x2295ba0);
}

// XP2 pending 0x22a0750
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::clear() {
    /* XP2 assembly
    0x22a0750: push   r15
    0x22a0752: push   r14
    0x22a0754: push   rbx
    0x22a0755: mov    r14,rdi
    0x22a0758: mov    rbx,QWORD PTR [r14]
    0x22a075b: mov    r15,QWORD PTR [r14+0x8]
    0x22a075f: cmp    rbx,r15
    0x22a0762: je     22a0787
    0x22a0764: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0770: mov    rdi,QWORD PTR [rbx]
    0x22a0773: test   rdi,rdi
    0x22a0776: je     22a077e
    0x22a0778: mov    rax,QWORD PTR [rdi]
    0x22a077b: call   QWORD PTR [rax+0x8]
    0x22a077e: add    rbx,0x8
    0x22a0782: cmp    r15,rbx
    0x22a0785: jne    22a0770
    0x22a0787: mov    rax,QWORD PTR [r14]
    0x22a078a: mov    QWORD PTR [r14+0x8],rax
    0x22a078e: pop    rbx
    0x22a078f: pop    r14
    0x22a0791: pop    r15
    0x22a0793: ret
    */
    xp2::unimplemented(0x22a0750);
}

// XP2 pending 0x22ca2d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ca2d0: mov    esi,esi
    0x22ca2d2: jmp    1e91930 <std::__1::vector<GameCore::Definition::ExcludedGreatPersonClass*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ca2d0);
}

// XP2 pending 0x22ca2f0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::size() const {
    /* XP2 assembly
    0x22ca2f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca2f4: sub    rax,QWORD PTR [rdi]
    0x22ca2f7: shr    rax,0x3
    0x22ca2fb: ret
    */
    xp2::unimplemented(0x22ca2f0);
}

// XP2 pending 0x22ca300
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::push_back(GameCore::Definition::ExcludedGreatPersonClass * value) {
    /* XP2 assembly
    0x22ca300: push   rax
    0x22ca301: mov    QWORD PTR [rsp],rsi
    0x22ca305: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca309: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ca30d: jae    22ca31d
    0x22ca30f: mov    rcx,QWORD PTR [rsp]
    0x22ca313: mov    QWORD PTR [rax],rcx
    0x22ca316: add    QWORD PTR [rdi+0x8],0x8
    0x22ca31b: pop    rax
    0x22ca31c: ret
    0x22ca31d: mov    rsi,rsp
    0x22ca320: call   1ef5640 <void std::__1::vector<GameCore::Definition::ExcludedGreatPersonClass*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass*> >::__emplace_back_slow_path<GameCore::Definition::ExcludedGreatPersonClass*>(GameCore::Definition::ExcludedGreatPersonClass*&&)@plt>
    0x22ca325: pop    rax
    0x22ca326: ret
    */
    xp2::unimplemented(0x22ca300);
}

// XP2 pending 0x2246a50
DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246a50: xorps  xmm0,xmm0
    0x2246a53: movups XMMWORD PTR [rdi],xmm0
    0x2246a56: mov    QWORD PTR [rdi+0x10],0x0
    0x2246a5e: ret
    */
    xp2::unimplemented(0x2246a50);
}

// XP2 pending 0x2249370
DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249370: push   rbx
    0x2249371: mov    rbx,rdi
    0x2249374: call   1e37160 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::clear()@plt>
    0x2249379: mov    rdi,rbx
    0x224937c: pop    rbx
    0x224937d: jmp    1ebf230 <std::__1::__vector_base<GameCore::Definition::ExclusiveAgenda*, std::__1::allocator<GameCore::Definition::ExclusiveAgenda*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249370);
}

// XP2 pending 0x2292910
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::begin() {
    /* XP2 assembly
    0x2292910: mov    rax,QWORD PTR [rdi]
    0x2292913: ret
    */
    xp2::unimplemented(0x2292910);
}

// XP2 pending 0x2292920
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::end() {
    /* XP2 assembly
    0x2292920: mov    rax,QWORD PTR [rdi+0x8]
    0x2292924: ret
    */
    xp2::unimplemented(0x2292920);
}

// XP2 pending 0x22a07c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::clear() {
    /* XP2 assembly
    0x22a07c0: push   r15
    0x22a07c2: push   r14
    0x22a07c4: push   rbx
    0x22a07c5: mov    r14,rdi
    0x22a07c8: mov    rbx,QWORD PTR [r14]
    0x22a07cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a07cf: cmp    rbx,r15
    0x22a07d2: je     22a07f7
    0x22a07d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a07e0: mov    rdi,QWORD PTR [rbx]
    0x22a07e3: test   rdi,rdi
    0x22a07e6: je     22a07ee
    0x22a07e8: mov    rax,QWORD PTR [rdi]
    0x22a07eb: call   QWORD PTR [rax+0x8]
    0x22a07ee: add    rbx,0x8
    0x22a07f2: cmp    r15,rbx
    0x22a07f5: jne    22a07e0
    0x22a07f7: mov    rax,QWORD PTR [r14]
    0x22a07fa: mov    QWORD PTR [r14+0x8],rax
    0x22a07fe: pop    rbx
    0x22a07ff: pop    r14
    0x22a0801: pop    r15
    0x22a0803: ret
    */
    xp2::unimplemented(0x22a07c0);
}

// XP2 pending 0x22ca5d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ca5d0: mov    esi,esi
    0x22ca5d2: jmp    1f6f570 <std::__1::vector<GameCore::Definition::ExclusiveAgenda*, std::__1::allocator<GameCore::Definition::ExclusiveAgenda*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ca5d0);
}

// XP2 pending 0x22ca5f0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::size() const {
    /* XP2 assembly
    0x22ca5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca5f4: sub    rax,QWORD PTR [rdi]
    0x22ca5f7: shr    rax,0x3
    0x22ca5fb: ret
    */
    xp2::unimplemented(0x22ca5f0);
}

// XP2 pending 0x22ca600
void DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">>::push_back(GameCore::Definition::ExclusiveAgenda * value) {
    /* XP2 assembly
    0x22ca600: push   rax
    0x22ca601: mov    QWORD PTR [rsp],rsi
    0x22ca605: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca609: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ca60d: jae    22ca61d
    0x22ca60f: mov    rcx,QWORD PTR [rsp]
    0x22ca613: mov    QWORD PTR [rax],rcx
    0x22ca616: add    QWORD PTR [rdi+0x8],0x8
    0x22ca61b: pop    rax
    0x22ca61c: ret
    0x22ca61d: mov    rsi,rsp
    0x22ca620: call   1ef3930 <void std::__1::vector<GameCore::Definition::ExclusiveAgenda*, std::__1::allocator<GameCore::Definition::ExclusiveAgenda*> >::__emplace_back_slow_path<GameCore::Definition::ExclusiveAgenda*>(GameCore::Definition::ExclusiveAgenda*&&)@plt>
    0x22ca625: pop    rax
    0x22ca626: ret
    */
    xp2::unimplemented(0x22ca600);
}

// XP2 pending 0x2246a60
DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246a60: xorps  xmm0,xmm0
    0x2246a63: movups XMMWORD PTR [rdi],xmm0
    0x2246a66: mov    QWORD PTR [rdi+0x10],0x0
    0x2246a6e: ret
    */
    xp2::unimplemented(0x2246a60);
}

// XP2 pending 0x2249350
DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249350: push   rbx
    0x2249351: mov    rbx,rdi
    0x2249354: call   1e2b420 <GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::clear()@plt>
    0x2249359: mov    rdi,rbx
    0x224935c: pop    rbx
    0x224935d: jmp    1e46fb0 <std::__1::__vector_base<GameCore::Definition::FavoredReligion*, std::__1::allocator<GameCore::Definition::FavoredReligion*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249350);
}

// XP2 pending 0x22a0830
void DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::clear() {
    /* XP2 assembly
    0x22a0830: push   r15
    0x22a0832: push   r14
    0x22a0834: push   rbx
    0x22a0835: mov    r14,rdi
    0x22a0838: mov    rbx,QWORD PTR [r14]
    0x22a083b: mov    r15,QWORD PTR [r14+0x8]
    0x22a083f: cmp    rbx,r15
    0x22a0842: je     22a0867
    0x22a0844: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0850: mov    rdi,QWORD PTR [rbx]
    0x22a0853: test   rdi,rdi
    0x22a0856: je     22a085e
    0x22a0858: mov    rax,QWORD PTR [rdi]
    0x22a085b: call   QWORD PTR [rax+0x8]
    0x22a085e: add    rbx,0x8
    0x22a0862: cmp    r15,rbx
    0x22a0865: jne    22a0850
    0x22a0867: mov    rax,QWORD PTR [r14]
    0x22a086a: mov    QWORD PTR [r14+0x8],rax
    0x22a086e: pop    rbx
    0x22a086f: pop    r14
    0x22a0871: pop    r15
    0x22a0873: ret
    */
    xp2::unimplemented(0x22a0830);
}

// XP2 pending 0x22ca8d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ca8d0: mov    esi,esi
    0x22ca8d2: jmp    1faa210 <std::__1::vector<GameCore::Definition::FavoredReligion*, std::__1::allocator<GameCore::Definition::FavoredReligion*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ca8d0);
}

// XP2 pending 0x22ca8f0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::size() const {
    /* XP2 assembly
    0x22ca8f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca8f4: sub    rax,QWORD PTR [rdi]
    0x22ca8f7: shr    rax,0x3
    0x22ca8fb: ret
    */
    xp2::unimplemented(0x22ca8f0);
}

// XP2 pending 0x22ca900
void DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::push_back(GameCore::Definition::FavoredReligion * value) {
    /* XP2 assembly
    0x22ca900: push   rax
    0x22ca901: mov    QWORD PTR [rsp],rsi
    0x22ca905: mov    rax,QWORD PTR [rdi+0x8]
    0x22ca909: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ca90d: jae    22ca91d
    0x22ca90f: mov    rcx,QWORD PTR [rsp]
    0x22ca913: mov    QWORD PTR [rax],rcx
    0x22ca916: add    QWORD PTR [rdi+0x8],0x8
    0x22ca91b: pop    rax
    0x22ca91c: ret
    0x22ca91d: mov    rsi,rsp
    0x22ca920: call   1ed7c60 <void std::__1::vector<GameCore::Definition::FavoredReligion*, std::__1::allocator<GameCore::Definition::FavoredReligion*> >::__emplace_back_slow_path<GameCore::Definition::FavoredReligion*>(GameCore::Definition::FavoredReligion*&&)@plt>
    0x22ca925: pop    rax
    0x22ca926: ret
    */
    xp2::unimplemented(0x22ca900);
}

// XP2 pending 0x231bed0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::begin() {
    /* XP2 assembly
    0x231bed0: mov    rax,QWORD PTR [rdi]
    0x231bed3: ret
    */
    xp2::unimplemented(0x231bed0);
}

// XP2 pending 0x231bee0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">>::end() {
    /* XP2 assembly
    0x231bee0: mov    rax,QWORD PTR [rdi+0x8]
    0x231bee4: ret
    */
    xp2::unimplemented(0x231bee0);
}

// XP2 pending 0x2246a80
DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246a80: xorps  xmm0,xmm0
    0x2246a83: movups XMMWORD PTR [rdi],xmm0
    0x2246a86: mov    QWORD PTR [rdi+0x10],0x0
    0x2246a8e: ret
    */
    xp2::unimplemented(0x2246a80);
}

// XP2 pending 0x2249310
DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249310: push   rbx
    0x2249311: mov    rbx,rdi
    0x2249314: call   1e1e5a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::clear()@plt>
    0x2249319: mov    rdi,rbx
    0x224931c: pop    rbx
    0x224931d: jmp    1e271f0 <std::__1::__vector_base<GameCore::Definition::Feature_AdjacentYield*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249310);
}

// XP2 pending 0x2292a50
const GameCore::Definition::Feature_AdjacentYield * DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2292a50: push   rbp
    0x2292a51: push   r15
    0x2292a53: push   r14
    0x2292a55: push   rbx
    0x2292a56: push   rax
    0x2292a57: mov    r14d,esi
    0x2292a5a: mov    rbp,QWORD PTR [rdi]
    0x2292a5d: mov    r15,QWORD PTR [rdi+0x8]
    0x2292a61: cmp    rbp,r15
    0x2292a64: je     2292a8a
    0x2292a66: cs nop WORD PTR [rax+rax*1+0x0]
    0x2292a70: mov    rbx,QWORD PTR [rbp+0x0]
    0x2292a74: mov    rdi,rbx
    0x2292a77: call   1f4dbc0 <GameCore::Definition::Feature_AdjacentYield::GetDatabaseRowId() const@plt>
    0x2292a7c: cmp    eax,r14d
    0x2292a7f: je     2292a8c
    0x2292a81: add    rbp,0x8
    0x2292a85: cmp    r15,rbp
    0x2292a88: jne    2292a70
    0x2292a8a: xor    ebx,ebx
    0x2292a8c: mov    rax,rbx
    0x2292a8f: add    rsp,0x8
    0x2292a93: pop    rbx
    0x2292a94: pop    r14
    0x2292a96: pop    r15
    0x2292a98: pop    rbp
    0x2292a99: ret
    */
    xp2::unimplemented(0x2292a50);
}

// XP2 pending 0x2293940
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::begin() {
    /* XP2 assembly
    0x2293940: mov    rax,QWORD PTR [rdi]
    0x2293943: ret
    */
    xp2::unimplemented(0x2293940);
}

// XP2 pending 0x2293950
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::end() {
    /* XP2 assembly
    0x2293950: mov    rax,QWORD PTR [rdi+0x8]
    0x2293954: ret
    */
    xp2::unimplemented(0x2293950);
}

// XP2 pending 0x22a0910
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::clear() {
    /* XP2 assembly
    0x22a0910: push   r15
    0x22a0912: push   r14
    0x22a0914: push   rbx
    0x22a0915: mov    r14,rdi
    0x22a0918: mov    rbx,QWORD PTR [r14]
    0x22a091b: mov    r15,QWORD PTR [r14+0x8]
    0x22a091f: cmp    rbx,r15
    0x22a0922: je     22a0947
    0x22a0924: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0930: mov    rdi,QWORD PTR [rbx]
    0x22a0933: test   rdi,rdi
    0x22a0936: je     22a093e
    0x22a0938: mov    rax,QWORD PTR [rdi]
    0x22a093b: call   QWORD PTR [rax+0x8]
    0x22a093e: add    rbx,0x8
    0x22a0942: cmp    r15,rbx
    0x22a0945: jne    22a0930
    0x22a0947: mov    rax,QWORD PTR [r14]
    0x22a094a: mov    QWORD PTR [r14+0x8],rax
    0x22a094e: pop    rbx
    0x22a094f: pop    r14
    0x22a0951: pop    r15
    0x22a0953: ret
    */
    xp2::unimplemented(0x22a0910);
}

// XP2 pending 0x22cb3e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cb3e0: mov    esi,esi
    0x22cb3e2: jmp    1e299e0 <std::__1::vector<GameCore::Definition::Feature_AdjacentYield*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22cb3e0);
}

// XP2 pending 0x22cb400
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::size() const {
    /* XP2 assembly
    0x22cb400: mov    rax,QWORD PTR [rdi+0x8]
    0x22cb404: sub    rax,QWORD PTR [rdi]
    0x22cb407: shr    rax,0x3
    0x22cb40b: ret
    */
    xp2::unimplemented(0x22cb400);
}

// XP2 pending 0x22cb410
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::push_back(GameCore::Definition::Feature_AdjacentYield * value) {
    /* XP2 assembly
    0x22cb410: push   rax
    0x22cb411: mov    QWORD PTR [rsp],rsi
    0x22cb415: mov    rax,QWORD PTR [rdi+0x8]
    0x22cb419: cmp    rax,QWORD PTR [rdi+0x10]
    0x22cb41d: jae    22cb42d
    0x22cb41f: mov    rcx,QWORD PTR [rsp]
    0x22cb423: mov    QWORD PTR [rax],rcx
    0x22cb426: add    QWORD PTR [rdi+0x8],0x8
    0x22cb42b: pop    rax
    0x22cb42c: ret
    0x22cb42d: mov    rsi,rsp
    0x22cb430: call   1e42dc0 <void std::__1::vector<GameCore::Definition::Feature_AdjacentYield*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield*> >::__emplace_back_slow_path<GameCore::Definition::Feature_AdjacentYield*>(GameCore::Definition::Feature_AdjacentYield*&&)@plt>
    0x22cb435: pop    rax
    0x22cb436: ret
    */
    xp2::unimplemented(0x22cb410);
}

// XP2 pending 0x2246aa0
DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246aa0: xorps  xmm0,xmm0
    0x2246aa3: movups XMMWORD PTR [rdi],xmm0
    0x2246aa6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246aae: ret
    */
    xp2::unimplemented(0x2246aa0);
}

// XP2 pending 0x22492d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22492d0: push   rbx
    0x22492d1: mov    rbx,rdi
    0x22492d4: call   1e44860 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::clear()@plt>
    0x22492d9: mov    rdi,rbx
    0x22492dc: pop    rbx
    0x22492dd: jmp    1f312d0 <std::__1::__vector_base<GameCore::Definition::Feature_Remove*, std::__1::allocator<GameCore::Definition::Feature_Remove*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22492d0);
}

// XP2 pending 0x2292dd0
const GameCore::Definition::Feature_Remove * DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2292dd0: push   rbp
    0x2292dd1: push   r15
    0x2292dd3: push   r14
    0x2292dd5: push   rbx
    0x2292dd6: push   rax
    0x2292dd7: mov    r14d,esi
    0x2292dda: mov    rbp,QWORD PTR [rdi]
    0x2292ddd: mov    r15,QWORD PTR [rdi+0x8]
    0x2292de1: cmp    rbp,r15
    0x2292de4: je     2292e0a
    0x2292de6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2292df0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2292df4: mov    rdi,rbx
    0x2292df7: call   1eddf40 <GameCore::Definition::Feature_Remove::GetDatabaseRowId() const@plt>
    0x2292dfc: cmp    eax,r14d
    0x2292dff: je     2292e0c
    0x2292e01: add    rbp,0x8
    0x2292e05: cmp    r15,rbp
    0x2292e08: jne    2292df0
    0x2292e0a: xor    ebx,ebx
    0x2292e0c: mov    rax,rbx
    0x2292e0f: add    rsp,0x8
    0x2292e13: pop    rbx
    0x2292e14: pop    r14
    0x2292e16: pop    r15
    0x2292e18: pop    rbp
    0x2292e19: ret
    */
    xp2::unimplemented(0x2292dd0);
}

// XP2 pending 0x2293990
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::begin() {
    /* XP2 assembly
    0x2293990: mov    rax,QWORD PTR [rdi]
    0x2293993: ret
    */
    xp2::unimplemented(0x2293990);
}

// XP2 pending 0x22939a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::end() {
    /* XP2 assembly
    0x22939a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22939a4: ret
    */
    xp2::unimplemented(0x22939a0);
}

// XP2 pending 0x22a09f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::clear() {
    /* XP2 assembly
    0x22a09f0: push   r15
    0x22a09f2: push   r14
    0x22a09f4: push   rbx
    0x22a09f5: mov    r14,rdi
    0x22a09f8: mov    rbx,QWORD PTR [r14]
    0x22a09fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a09ff: cmp    rbx,r15
    0x22a0a02: je     22a0a27
    0x22a0a04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0a10: mov    rdi,QWORD PTR [rbx]
    0x22a0a13: test   rdi,rdi
    0x22a0a16: je     22a0a1e
    0x22a0a18: mov    rax,QWORD PTR [rdi]
    0x22a0a1b: call   QWORD PTR [rax+0x8]
    0x22a0a1e: add    rbx,0x8
    0x22a0a22: cmp    r15,rbx
    0x22a0a25: jne    22a0a10
    0x22a0a27: mov    rax,QWORD PTR [r14]
    0x22a0a2a: mov    QWORD PTR [r14+0x8],rax
    0x22a0a2e: pop    rbx
    0x22a0a2f: pop    r14
    0x22a0a31: pop    r15
    0x22a0a33: ret
    */
    xp2::unimplemented(0x22a09f0);
}

// XP2 pending 0x22cbf10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cbf10: mov    esi,esi
    0x22cbf12: jmp    1fa9cc0 <std::__1::vector<GameCore::Definition::Feature_Remove*, std::__1::allocator<GameCore::Definition::Feature_Remove*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22cbf10);
}

// XP2 pending 0x22cbf30
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::size() const {
    /* XP2 assembly
    0x22cbf30: mov    rax,QWORD PTR [rdi+0x8]
    0x22cbf34: sub    rax,QWORD PTR [rdi]
    0x22cbf37: shr    rax,0x3
    0x22cbf3b: ret
    */
    xp2::unimplemented(0x22cbf30);
}

// XP2 pending 0x22cbf40
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::push_back(GameCore::Definition::Feature_Remove * value) {
    /* XP2 assembly
    0x22cbf40: push   rax
    0x22cbf41: mov    QWORD PTR [rsp],rsi
    0x22cbf45: mov    rax,QWORD PTR [rdi+0x8]
    0x22cbf49: cmp    rax,QWORD PTR [rdi+0x10]
    0x22cbf4d: jae    22cbf5d
    0x22cbf4f: mov    rcx,QWORD PTR [rsp]
    0x22cbf53: mov    QWORD PTR [rax],rcx
    0x22cbf56: add    QWORD PTR [rdi+0x8],0x8
    0x22cbf5b: pop    rax
    0x22cbf5c: ret
    0x22cbf5d: mov    rsi,rsp
    0x22cbf60: call   1f1e6b0 <void std::__1::vector<GameCore::Definition::Feature_Remove*, std::__1::allocator<GameCore::Definition::Feature_Remove*> >::__emplace_back_slow_path<GameCore::Definition::Feature_Remove*>(GameCore::Definition::Feature_Remove*&&)@plt>
    0x22cbf65: pop    rax
    0x22cbf66: ret
    */
    xp2::unimplemented(0x22cbf40);
}

// XP2 pending 0x2246ad0
DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246ad0: xorps  xmm0,xmm0
    0x2246ad3: movups XMMWORD PTR [rdi],xmm0
    0x2246ad6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246ade: ret
    */
    xp2::unimplemented(0x2246ad0);
}

// XP2 pending 0x2249270
DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249270: push   rbx
    0x2249271: mov    rbx,rdi
    0x2249274: call   1e02f40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::clear()@plt>
    0x2249279: mov    rdi,rbx
    0x224927c: pop    rbx
    0x224927d: jmp    1e903d0 <std::__1::__vector_base<GameCore::Definition::Feature_YieldChange*, std::__1::allocator<GameCore::Definition::Feature_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249270);
}

// XP2 pending 0x22935c0
const GameCore::Definition::Feature_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22935c0: push   rbp
    0x22935c1: push   r15
    0x22935c3: push   r14
    0x22935c5: push   rbx
    0x22935c6: push   rax
    0x22935c7: mov    r14d,esi
    0x22935ca: mov    rbp,QWORD PTR [rdi]
    0x22935cd: mov    r15,QWORD PTR [rdi+0x8]
    0x22935d1: cmp    rbp,r15
    0x22935d4: je     22935fa
    0x22935d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22935e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22935e4: mov    rdi,rbx
    0x22935e7: call   1ee7050 <GameCore::Definition::Feature_YieldChange::GetDatabaseRowId() const@plt>
    0x22935ec: cmp    eax,r14d
    0x22935ef: je     22935fc
    0x22935f1: add    rbp,0x8
    0x22935f5: cmp    r15,rbp
    0x22935f8: jne    22935e0
    0x22935fa: xor    ebx,ebx
    0x22935fc: mov    rax,rbx
    0x22935ff: add    rsp,0x8
    0x2293603: pop    rbx
    0x2293604: pop    r14
    0x2293606: pop    r15
    0x2293608: pop    rbp
    0x2293609: ret
    */
    xp2::unimplemented(0x22935c0);
}

// XP2 pending 0x2293a10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::begin() {
    /* XP2 assembly
    0x2293a10: mov    rax,QWORD PTR [rdi]
    0x2293a13: ret
    */
    xp2::unimplemented(0x2293a10);
}

// XP2 pending 0x2293a20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::end() {
    /* XP2 assembly
    0x2293a20: mov    rax,QWORD PTR [rdi+0x8]
    0x2293a24: ret
    */
    xp2::unimplemented(0x2293a20);
}

// XP2 pending 0x22a0b40
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::clear() {
    /* XP2 assembly
    0x22a0b40: push   r15
    0x22a0b42: push   r14
    0x22a0b44: push   rbx
    0x22a0b45: mov    r14,rdi
    0x22a0b48: mov    rbx,QWORD PTR [r14]
    0x22a0b4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0b4f: cmp    rbx,r15
    0x22a0b52: je     22a0b77
    0x22a0b54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0b60: mov    rdi,QWORD PTR [rbx]
    0x22a0b63: test   rdi,rdi
    0x22a0b66: je     22a0b6e
    0x22a0b68: mov    rax,QWORD PTR [rdi]
    0x22a0b6b: call   QWORD PTR [rax+0x8]
    0x22a0b6e: add    rbx,0x8
    0x22a0b72: cmp    r15,rbx
    0x22a0b75: jne    22a0b60
    0x22a0b77: mov    rax,QWORD PTR [r14]
    0x22a0b7a: mov    QWORD PTR [r14+0x8],rax
    0x22a0b7e: pop    rbx
    0x22a0b7f: pop    r14
    0x22a0b81: pop    r15
    0x22a0b83: ret
    */
    xp2::unimplemented(0x22a0b40);
}

// XP2 pending 0x22cd260
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cd260: mov    esi,esi
    0x22cd262: jmp    1f693d0 <std::__1::vector<GameCore::Definition::Feature_YieldChange*, std::__1::allocator<GameCore::Definition::Feature_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22cd260);
}

// XP2 pending 0x22cd280
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::size() const {
    /* XP2 assembly
    0x22cd280: mov    rax,QWORD PTR [rdi+0x8]
    0x22cd284: sub    rax,QWORD PTR [rdi]
    0x22cd287: shr    rax,0x3
    0x22cd28b: ret
    */
    xp2::unimplemented(0x22cd280);
}

// XP2 pending 0x22cd290
void DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::push_back(GameCore::Definition::Feature_YieldChange * value) {
    /* XP2 assembly
    0x22cd290: push   rax
    0x22cd291: mov    QWORD PTR [rsp],rsi
    0x22cd295: mov    rax,QWORD PTR [rdi+0x8]
    0x22cd299: cmp    rax,QWORD PTR [rdi+0x10]
    0x22cd29d: jae    22cd2ad
    0x22cd29f: mov    rcx,QWORD PTR [rsp]
    0x22cd2a3: mov    QWORD PTR [rax],rcx
    0x22cd2a6: add    QWORD PTR [rdi+0x8],0x8
    0x22cd2ab: pop    rax
    0x22cd2ac: ret
    0x22cd2ad: mov    rsi,rsp
    0x22cd2b0: call   1f49a70 <void std::__1::vector<GameCore::Definition::Feature_YieldChange*, std::__1::allocator<GameCore::Definition::Feature_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Feature_YieldChange*>(GameCore::Definition::Feature_YieldChange*&&)@plt>
    0x22cd2b5: pop    rax
    0x22cd2b6: ret
    */
    xp2::unimplemented(0x22cd290);
}

// XP2 pending 0x2bf6a20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::begin() const {
    /* XP2 assembly
    0x2bf6a20: mov    rax,QWORD PTR [rdi]
    0x2bf6a23: ret
    */
    xp2::unimplemented(0x2bf6a20);
}

// XP2 pending 0x2bf6a30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::end() const {
    /* XP2 assembly
    0x2bf6a30: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf6a34: ret
    */
    xp2::unimplemented(0x2bf6a30);
}

// XP2 pending 0x2246b00
DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246b00: xorps  xmm0,xmm0
    0x2246b03: movups XMMWORD PTR [rdi],xmm0
    0x2246b06: mov    QWORD PTR [rdi+0x10],0x0
    0x2246b0e: ret
    */
    xp2::unimplemented(0x2246b00);
}

// XP2 pending 0x2249210
DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249210: push   rbx
    0x2249211: mov    rbx,rdi
    0x2249214: call   1f08530 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::clear()@plt>
    0x2249219: mov    rdi,rbx
    0x224921c: pop    rbx
    0x224921d: jmp    1ea6580 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Duration*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249210);
}

// XP2 pending 0x22941b0
const GameCore::Definition::GameSpeed_Duration * DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22941b0: push   rbp
    0x22941b1: push   r15
    0x22941b3: push   r14
    0x22941b5: push   rbx
    0x22941b6: push   rax
    0x22941b7: mov    r14d,esi
    0x22941ba: mov    rbp,QWORD PTR [rdi]
    0x22941bd: mov    r15,QWORD PTR [rdi+0x8]
    0x22941c1: cmp    rbp,r15
    0x22941c4: je     22941ea
    0x22941c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22941d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22941d4: mov    rdi,rbx
    0x22941d7: call   1ee9bf0 <GameCore::Definition::GameSpeed_Duration::GetDatabaseRowId() const@plt>
    0x22941dc: cmp    eax,r14d
    0x22941df: je     22941ec
    0x22941e1: add    rbp,0x8
    0x22941e5: cmp    r15,rbp
    0x22941e8: jne    22941d0
    0x22941ea: xor    ebx,ebx
    0x22941ec: mov    rax,rbx
    0x22941ef: add    rsp,0x8
    0x22941f3: pop    rbx
    0x22941f4: pop    r14
    0x22941f6: pop    r15
    0x22941f8: pop    rbp
    0x22941f9: ret
    */
    xp2::unimplemented(0x22941b0);
}

// XP2 pending 0x22a0c90
void DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::clear() {
    /* XP2 assembly
    0x22a0c90: push   r15
    0x22a0c92: push   r14
    0x22a0c94: push   rbx
    0x22a0c95: mov    r14,rdi
    0x22a0c98: mov    rbx,QWORD PTR [r14]
    0x22a0c9b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0c9f: cmp    rbx,r15
    0x22a0ca2: je     22a0cc7
    0x22a0ca4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0cb0: mov    rdi,QWORD PTR [rbx]
    0x22a0cb3: test   rdi,rdi
    0x22a0cb6: je     22a0cbe
    0x22a0cb8: mov    rax,QWORD PTR [rdi]
    0x22a0cbb: call   QWORD PTR [rax+0x8]
    0x22a0cbe: add    rbx,0x8
    0x22a0cc2: cmp    r15,rbx
    0x22a0cc5: jne    22a0cb0
    0x22a0cc7: mov    rax,QWORD PTR [r14]
    0x22a0cca: mov    QWORD PTR [r14+0x8],rax
    0x22a0cce: pop    rbx
    0x22a0ccf: pop    r14
    0x22a0cd1: pop    r15
    0x22a0cd3: ret
    */
    xp2::unimplemented(0x22a0c90);
}

// XP2 pending 0x22ce5b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ce5b0: mov    esi,esi
    0x22ce5b2: jmp    1e43990 <std::__1::vector<GameCore::Definition::GameSpeed_Duration*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ce5b0);
}

// XP2 pending 0x22ce5d0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::size() const {
    /* XP2 assembly
    0x22ce5d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ce5d4: sub    rax,QWORD PTR [rdi]
    0x22ce5d7: shr    rax,0x3
    0x22ce5db: ret
    */
    xp2::unimplemented(0x22ce5d0);
}

// XP2 pending 0x22ce5e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::push_back(GameCore::Definition::GameSpeed_Duration * value) {
    /* XP2 assembly
    0x22ce5e0: push   rax
    0x22ce5e1: mov    QWORD PTR [rsp],rsi
    0x22ce5e5: mov    rax,QWORD PTR [rdi+0x8]
    0x22ce5e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ce5ed: jae    22ce5fd
    0x22ce5ef: mov    rcx,QWORD PTR [rsp]
    0x22ce5f3: mov    QWORD PTR [rax],rcx
    0x22ce5f6: add    QWORD PTR [rdi+0x8],0x8
    0x22ce5fb: pop    rax
    0x22ce5fc: ret
    0x22ce5fd: mov    rsi,rsp
    0x22ce600: call   1e12e50 <void std::__1::vector<GameCore::Definition::GameSpeed_Duration*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed_Duration*>(GameCore::Definition::GameSpeed_Duration*&&)@plt>
    0x22ce605: pop    rax
    0x22ce606: ret
    */
    xp2::unimplemented(0x22ce5e0);
}

// XP2 pending 0x231c120
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::begin() {
    /* XP2 assembly
    0x231c120: mov    rax,QWORD PTR [rdi]
    0x231c123: ret
    */
    xp2::unimplemented(0x231c120);
}

// XP2 pending 0x231c130
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::end() {
    /* XP2 assembly
    0x231c130: mov    rax,QWORD PTR [rdi+0x8]
    0x231c134: ret
    */
    xp2::unimplemented(0x231c130);
}

// XP2 pending 0x2246b20
DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246b20: xorps  xmm0,xmm0
    0x2246b23: movups XMMWORD PTR [rdi],xmm0
    0x2246b26: mov    QWORD PTR [rdi+0x10],0x0
    0x2246b2e: ret
    */
    xp2::unimplemented(0x2246b20);
}

// XP2 pending 0x22491d0
DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22491d0: push   rbx
    0x22491d1: mov    rbx,rdi
    0x22491d4: call   1e6f2a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::clear()@plt>
    0x22491d9: mov    rdi,rbx
    0x22491dc: pop    rbx
    0x22491dd: jmp    1fb4c30 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Turn*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22491d0);
}

// XP2 pending 0x2293e10
const GameCore::Definition::GameSpeed_Turn * DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2293e10: push   rbp
    0x2293e11: push   r15
    0x2293e13: push   r14
    0x2293e15: push   rbx
    0x2293e16: push   rax
    0x2293e17: mov    r14d,esi
    0x2293e1a: mov    rbp,QWORD PTR [rdi]
    0x2293e1d: mov    r15,QWORD PTR [rdi+0x8]
    0x2293e21: cmp    rbp,r15
    0x2293e24: je     2293e4a
    0x2293e26: cs nop WORD PTR [rax+rax*1+0x0]
    0x2293e30: mov    rbx,QWORD PTR [rbp+0x0]
    0x2293e34: mov    rdi,rbx
    0x2293e37: call   1e1f890 <GameCore::Definition::GameSpeed_Turn::GetDatabaseRowId() const@plt>
    0x2293e3c: cmp    eax,r14d
    0x2293e3f: je     2293e4c
    0x2293e41: add    rbp,0x8
    0x2293e45: cmp    r15,rbp
    0x2293e48: jne    2293e30
    0x2293e4a: xor    ebx,ebx
    0x2293e4c: mov    rax,rbx
    0x2293e4f: add    rsp,0x8
    0x2293e53: pop    rbx
    0x2293e54: pop    r14
    0x2293e56: pop    r15
    0x2293e58: pop    rbp
    0x2293e59: ret
    */
    xp2::unimplemented(0x2293e10);
}

// XP2 pending 0x2294530
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::begin() {
    /* XP2 assembly
    0x2294530: mov    rax,QWORD PTR [rdi]
    0x2294533: ret
    */
    xp2::unimplemented(0x2294530);
}

// XP2 pending 0x2294540
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::end() {
    /* XP2 assembly
    0x2294540: mov    rax,QWORD PTR [rdi+0x8]
    0x2294544: ret
    */
    xp2::unimplemented(0x2294540);
}

// XP2 pending 0x22a0d70
void DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::clear() {
    /* XP2 assembly
    0x22a0d70: push   r15
    0x22a0d72: push   r14
    0x22a0d74: push   rbx
    0x22a0d75: mov    r14,rdi
    0x22a0d78: mov    rbx,QWORD PTR [r14]
    0x22a0d7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0d7f: cmp    rbx,r15
    0x22a0d82: je     22a0da7
    0x22a0d84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0d90: mov    rdi,QWORD PTR [rbx]
    0x22a0d93: test   rdi,rdi
    0x22a0d96: je     22a0d9e
    0x22a0d98: mov    rax,QWORD PTR [rdi]
    0x22a0d9b: call   QWORD PTR [rax+0x8]
    0x22a0d9e: add    rbx,0x8
    0x22a0da2: cmp    r15,rbx
    0x22a0da5: jne    22a0d90
    0x22a0da7: mov    rax,QWORD PTR [r14]
    0x22a0daa: mov    QWORD PTR [r14+0x8],rax
    0x22a0dae: pop    rbx
    0x22a0daf: pop    r14
    0x22a0db1: pop    r15
    0x22a0db3: ret
    */
    xp2::unimplemented(0x22a0d70);
}

// XP2 pending 0x22cf0e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cf0e0: mov    esi,esi
    0x22cf0e2: jmp    1eac770 <std::__1::vector<GameCore::Definition::GameSpeed_Turn*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22cf0e0);
}

// XP2 pending 0x22cf100
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::size() const {
    /* XP2 assembly
    0x22cf100: mov    rax,QWORD PTR [rdi+0x8]
    0x22cf104: sub    rax,QWORD PTR [rdi]
    0x22cf107: shr    rax,0x3
    0x22cf10b: ret
    */
    xp2::unimplemented(0x22cf100);
}

// XP2 pending 0x22cf110
void DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::push_back(GameCore::Definition::GameSpeed_Turn * value) {
    /* XP2 assembly
    0x22cf110: push   rax
    0x22cf111: mov    QWORD PTR [rsp],rsi
    0x22cf115: mov    rax,QWORD PTR [rdi+0x8]
    0x22cf119: cmp    rax,QWORD PTR [rdi+0x10]
    0x22cf11d: jae    22cf12d
    0x22cf11f: mov    rcx,QWORD PTR [rsp]
    0x22cf123: mov    QWORD PTR [rax],rcx
    0x22cf126: add    QWORD PTR [rdi+0x8],0x8
    0x22cf12b: pop    rax
    0x22cf12c: ret
    0x22cf12d: mov    rsi,rsp
    0x22cf130: call   1e94ff0 <void std::__1::vector<GameCore::Definition::GameSpeed_Turn*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed_Turn*>(GameCore::Definition::GameSpeed_Turn*&&)@plt>
    0x22cf135: pop    rax
    0x22cf136: ret
    */
    xp2::unimplemented(0x22cf110);
}

// XP2 pending 0x2246b80
DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246b80: xorps  xmm0,xmm0
    0x2246b83: movups XMMWORD PTR [rdi],xmm0
    0x2246b86: mov    QWORD PTR [rdi+0x10],0x0
    0x2246b8e: ret
    */
    xp2::unimplemented(0x2246b80);
}

// XP2 pending 0x2249110
DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249110: push   rbx
    0x2249111: mov    rbx,rdi
    0x2249114: call   1e2fe70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::clear()@plt>
    0x2249119: mov    rdi,rbx
    0x224911c: pop    rbx
    0x224911d: jmp    1f09450 <std::__1::__vector_base<GameCore::Definition::Government_SlotCount*, std::__1::allocator<GameCore::Definition::Government_SlotCount*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249110);
}

// XP2 pending 0x22949d0
const GameCore::Definition::Government_SlotCount * DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22949d0: push   rbp
    0x22949d1: push   r15
    0x22949d3: push   r14
    0x22949d5: push   rbx
    0x22949d6: push   rax
    0x22949d7: mov    r14d,esi
    0x22949da: mov    rbp,QWORD PTR [rdi]
    0x22949dd: mov    r15,QWORD PTR [rdi+0x8]
    0x22949e1: cmp    rbp,r15
    0x22949e4: je     2294a0a
    0x22949e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22949f0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22949f4: mov    rdi,rbx
    0x22949f7: call   1ec8110 <GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const@plt>
    0x22949fc: cmp    eax,r14d
    0x22949ff: je     2294a0c
    0x2294a01: add    rbp,0x8
    0x2294a05: cmp    r15,rbp
    0x2294a08: jne    22949f0
    0x2294a0a: xor    ebx,ebx
    0x2294a0c: mov    rax,rbx
    0x2294a0f: add    rsp,0x8
    0x2294a13: pop    rbx
    0x2294a14: pop    r14
    0x2294a16: pop    r15
    0x2294a18: pop    rbp
    0x2294a19: ret
    */
    xp2::unimplemented(0x22949d0);
}

// XP2 pending 0x2294e30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::begin() {
    /* XP2 assembly
    0x2294e30: mov    rax,QWORD PTR [rdi]
    0x2294e33: ret
    */
    xp2::unimplemented(0x2294e30);
}

// XP2 pending 0x2294e40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::end() {
    /* XP2 assembly
    0x2294e40: mov    rax,QWORD PTR [rdi+0x8]
    0x2294e44: ret
    */
    xp2::unimplemented(0x2294e40);
}

// XP2 pending 0x22a1010
void DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::clear() {
    /* XP2 assembly
    0x22a1010: push   r15
    0x22a1012: push   r14
    0x22a1014: push   rbx
    0x22a1015: mov    r14,rdi
    0x22a1018: mov    rbx,QWORD PTR [r14]
    0x22a101b: mov    r15,QWORD PTR [r14+0x8]
    0x22a101f: cmp    rbx,r15
    0x22a1022: je     22a1047
    0x22a1024: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1030: mov    rdi,QWORD PTR [rbx]
    0x22a1033: test   rdi,rdi
    0x22a1036: je     22a103e
    0x22a1038: mov    rax,QWORD PTR [rdi]
    0x22a103b: call   QWORD PTR [rax+0x8]
    0x22a103e: add    rbx,0x8
    0x22a1042: cmp    r15,rbx
    0x22a1045: jne    22a1030
    0x22a1047: mov    rax,QWORD PTR [r14]
    0x22a104a: mov    QWORD PTR [r14+0x8],rax
    0x22a104e: pop    rbx
    0x22a104f: pop    r14
    0x22a1051: pop    r15
    0x22a1053: ret
    */
    xp2::unimplemented(0x22a1010);
}

// XP2 pending 0x22d1cb0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d1cb0: mov    esi,esi
    0x22d1cb2: jmp    1fadbb0 <std::__1::vector<GameCore::Definition::Government_SlotCount*, std::__1::allocator<GameCore::Definition::Government_SlotCount*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22d1cb0);
}

// XP2 pending 0x22d1cd0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::size() const {
    /* XP2 assembly
    0x22d1cd0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d1cd4: sub    rax,QWORD PTR [rdi]
    0x22d1cd7: shr    rax,0x3
    0x22d1cdb: ret
    */
    xp2::unimplemented(0x22d1cd0);
}

// XP2 pending 0x22d1ce0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::push_back(GameCore::Definition::Government_SlotCount * value) {
    /* XP2 assembly
    0x22d1ce0: push   rax
    0x22d1ce1: mov    QWORD PTR [rsp],rsi
    0x22d1ce5: mov    rax,QWORD PTR [rdi+0x8]
    0x22d1ce9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22d1ced: jae    22d1cfd
    0x22d1cef: mov    rcx,QWORD PTR [rsp]
    0x22d1cf3: mov    QWORD PTR [rax],rcx
    0x22d1cf6: add    QWORD PTR [rdi+0x8],0x8
    0x22d1cfb: pop    rax
    0x22d1cfc: ret
    0x22d1cfd: mov    rsi,rsp
    0x22d1d00: call   1e93a60 <void std::__1::vector<GameCore::Definition::Government_SlotCount*, std::__1::allocator<GameCore::Definition::Government_SlotCount*> >::__emplace_back_slow_path<GameCore::Definition::Government_SlotCount*>(GameCore::Definition::Government_SlotCount*&&)@plt>
    0x22d1d05: pop    rax
    0x22d1d06: ret
    */
    xp2::unimplemented(0x22d1ce0);
}

// XP2 pending 0x2246c00
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246c00: xorps  xmm0,xmm0
    0x2246c03: movups XMMWORD PTR [rdi],xmm0
    0x2246c06: mov    QWORD PTR [rdi+0x10],0x0
    0x2246c0e: ret
    */
    xp2::unimplemented(0x2246c00);
}

// XP2 pending 0x2249010
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2249010: push   rbx
    0x2249011: mov    rbx,rdi
    0x2249014: call   1f62af0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::clear()@plt>
    0x2249019: mov    rdi,rbx
    0x224901c: pop    rbx
    0x224901d: jmp    1e86610 <std::__1::__vector_base<GameCore::Definition::GovernorModifiers*, std::__1::allocator<GameCore::Definition::GovernorModifiers*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2249010);
}

// XP2 pending 0x22a1390
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::clear() {
    /* XP2 assembly
    0x22a1390: push   r15
    0x22a1392: push   r14
    0x22a1394: push   rbx
    0x22a1395: mov    r14,rdi
    0x22a1398: mov    rbx,QWORD PTR [r14]
    0x22a139b: mov    r15,QWORD PTR [r14+0x8]
    0x22a139f: cmp    rbx,r15
    0x22a13a2: je     22a13c7
    0x22a13a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a13b0: mov    rdi,QWORD PTR [rbx]
    0x22a13b3: test   rdi,rdi
    0x22a13b6: je     22a13be
    0x22a13b8: mov    rax,QWORD PTR [rdi]
    0x22a13bb: call   QWORD PTR [rax+0x8]
    0x22a13be: add    rbx,0x8
    0x22a13c2: cmp    r15,rbx
    0x22a13c5: jne    22a13b0
    0x22a13c7: mov    rax,QWORD PTR [r14]
    0x22a13ca: mov    QWORD PTR [r14+0x8],rax
    0x22a13ce: pop    rbx
    0x22a13cf: pop    r14
    0x22a13d1: pop    r15
    0x22a13d3: ret
    */
    xp2::unimplemented(0x22a1390);
}

// XP2 pending 0x22d58a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d58a0: mov    esi,esi
    0x22d58a2: jmp    1f7ac30 <std::__1::vector<GameCore::Definition::GovernorModifiers*, std::__1::allocator<GameCore::Definition::GovernorModifiers*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22d58a0);
}

// XP2 pending 0x22d58c0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::size() const {
    /* XP2 assembly
    0x22d58c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d58c4: sub    rax,QWORD PTR [rdi]
    0x22d58c7: shr    rax,0x3
    0x22d58cb: ret
    */
    xp2::unimplemented(0x22d58c0);
}

// XP2 pending 0x22d58d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::push_back(GameCore::Definition::GovernorModifiers * value) {
    /* XP2 assembly
    0x22d58d0: push   rax
    0x22d58d1: mov    QWORD PTR [rsp],rsi
    0x22d58d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22d58d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22d58dd: jae    22d58ed
    0x22d58df: mov    rcx,QWORD PTR [rsp]
    0x22d58e3: mov    QWORD PTR [rax],rcx
    0x22d58e6: add    QWORD PTR [rdi+0x8],0x8
    0x22d58eb: pop    rax
    0x22d58ec: ret
    0x22d58ed: mov    rsi,rsp
    0x22d58f0: call   1f77c40 <void std::__1::vector<GameCore::Definition::GovernorModifiers*, std::__1::allocator<GameCore::Definition::GovernorModifiers*> >::__emplace_back_slow_path<GameCore::Definition::GovernorModifiers*>(GameCore::Definition::GovernorModifiers*&&)@plt>
    0x22d58f5: pop    rax
    0x22d58f6: ret
    */
    xp2::unimplemented(0x22d58d0);
}

// XP2 pending 0x231c5a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::begin() {
    /* XP2 assembly
    0x231c5a0: mov    rax,QWORD PTR [rdi]
    0x231c5a3: ret
    */
    xp2::unimplemented(0x231c5a0);
}

// XP2 pending 0x231c5b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">>::end() {
    /* XP2 assembly
    0x231c5b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c5b4: ret
    */
    xp2::unimplemented(0x231c5b0);
}

// XP2 pending 0x2246c30
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246c30: xorps  xmm0,xmm0
    0x2246c33: movups XMMWORD PTR [rdi],xmm0
    0x2246c36: mov    QWORD PTR [rdi+0x10],0x0
    0x2246c3e: ret
    */
    xp2::unimplemented(0x2246c30);
}

// XP2 pending 0x2248fb0
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248fb0: push   rbx
    0x2248fb1: mov    rbx,rdi
    0x2248fb4: call   1e8a180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::clear()@plt>
    0x2248fb9: mov    rdi,rbx
    0x2248fbc: pop    rbx
    0x2248fbd: jmp    1f9a0d0 <std::__1::__vector_base<GameCore::Definition::GovernorPromotionModifier*, std::__1::allocator<GameCore::Definition::GovernorPromotionModifier*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248fb0);
}

// XP2 pending 0x2295a60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::begin() {
    /* XP2 assembly
    0x2295a60: mov    rax,QWORD PTR [rdi]
    0x2295a63: ret
    */
    xp2::unimplemented(0x2295a60);
}

// XP2 pending 0x2295a70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::end() {
    /* XP2 assembly
    0x2295a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2295a74: ret
    */
    xp2::unimplemented(0x2295a70);
}

// XP2 pending 0x22a14e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::clear() {
    /* XP2 assembly
    0x22a14e0: push   r15
    0x22a14e2: push   r14
    0x22a14e4: push   rbx
    0x22a14e5: mov    r14,rdi
    0x22a14e8: mov    rbx,QWORD PTR [r14]
    0x22a14eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a14ef: cmp    rbx,r15
    0x22a14f2: je     22a1517
    0x22a14f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1500: mov    rdi,QWORD PTR [rbx]
    0x22a1503: test   rdi,rdi
    0x22a1506: je     22a150e
    0x22a1508: mov    rax,QWORD PTR [rdi]
    0x22a150b: call   QWORD PTR [rax+0x8]
    0x22a150e: add    rbx,0x8
    0x22a1512: cmp    r15,rbx
    0x22a1515: jne    22a1500
    0x22a1517: mov    rax,QWORD PTR [r14]
    0x22a151a: mov    QWORD PTR [r14+0x8],rax
    0x22a151e: pop    rbx
    0x22a151f: pop    r14
    0x22a1521: pop    r15
    0x22a1523: ret
    */
    xp2::unimplemented(0x22a14e0);
}

// XP2 pending 0x22d6be0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d6be0: mov    esi,esi
    0x22d6be2: jmp    1e02c30 <std::__1::vector<GameCore::Definition::GovernorPromotionModifier*, std::__1::allocator<GameCore::Definition::GovernorPromotionModifier*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22d6be0);
}

// XP2 pending 0x22d6c10
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::push_back(GameCore::Definition::GovernorPromotionModifier * value) {
    /* XP2 assembly
    0x22d6c10: push   rax
    0x22d6c11: mov    QWORD PTR [rsp],rsi
    0x22d6c15: mov    rax,QWORD PTR [rdi+0x8]
    0x22d6c19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22d6c1d: jae    22d6c2d
    0x22d6c1f: mov    rcx,QWORD PTR [rsp]
    0x22d6c23: mov    QWORD PTR [rax],rcx
    0x22d6c26: add    QWORD PTR [rdi+0x8],0x8
    0x22d6c2b: pop    rax
    0x22d6c2c: ret
    0x22d6c2d: mov    rsi,rsp
    0x22d6c30: call   1e8ee20 <void std::__1::vector<GameCore::Definition::GovernorPromotionModifier*, std::__1::allocator<GameCore::Definition::GovernorPromotionModifier*> >::__emplace_back_slow_path<GameCore::Definition::GovernorPromotionModifier*>(GameCore::Definition::GovernorPromotionModifier*&&)@plt>
    0x22d6c35: pop    rax
    0x22d6c36: ret
    */
    xp2::unimplemented(0x22d6c10);
}

// XP2 pending 0x242fa60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::begin() const {
    /* XP2 assembly
    0x242fa60: mov    rax,QWORD PTR [rdi]
    0x242fa63: ret
    */
    xp2::unimplemented(0x242fa60);
}

// XP2 pending 0x242fa70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">>::end() const {
    /* XP2 assembly
    0x242fa70: mov    rax,QWORD PTR [rdi+0x8]
    0x242fa74: ret
    */
    xp2::unimplemented(0x242fa70);
}

// XP2 pending 0x2246c40
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246c40: xorps  xmm0,xmm0
    0x2246c43: movups XMMWORD PTR [rdi],xmm0
    0x2246c46: mov    QWORD PTR [rdi+0x10],0x0
    0x2246c4e: ret
    */
    xp2::unimplemented(0x2246c40);
}

// XP2 pending 0x2248f90
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248f90: push   rbx
    0x2248f91: mov    rbx,rdi
    0x2248f94: call   1f1e8b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::clear()@plt>
    0x2248f99: mov    rdi,rbx
    0x2248f9c: pop    rbx
    0x2248f9d: jmp    1ed4930 <std::__1::__vector_base<GameCore::Definition::GovernorPromotionPrereq*, std::__1::allocator<GameCore::Definition::GovernorPromotionPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248f90);
}

// XP2 pending 0x22a1550
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::clear() {
    /* XP2 assembly
    0x22a1550: push   r15
    0x22a1552: push   r14
    0x22a1554: push   rbx
    0x22a1555: mov    r14,rdi
    0x22a1558: mov    rbx,QWORD PTR [r14]
    0x22a155b: mov    r15,QWORD PTR [r14+0x8]
    0x22a155f: cmp    rbx,r15
    0x22a1562: je     22a1587
    0x22a1564: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1570: mov    rdi,QWORD PTR [rbx]
    0x22a1573: test   rdi,rdi
    0x22a1576: je     22a157e
    0x22a1578: mov    rax,QWORD PTR [rdi]
    0x22a157b: call   QWORD PTR [rax+0x8]
    0x22a157e: add    rbx,0x8
    0x22a1582: cmp    r15,rbx
    0x22a1585: jne    22a1570
    0x22a1587: mov    rax,QWORD PTR [r14]
    0x22a158a: mov    QWORD PTR [r14+0x8],rax
    0x22a158e: pop    rbx
    0x22a158f: pop    r14
    0x22a1591: pop    r15
    0x22a1593: ret
    */
    xp2::unimplemented(0x22a1550);
}

// XP2 pending 0x22d6ee0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d6ee0: mov    esi,esi
    0x22d6ee2: jmp    1e4fe70 <std::__1::vector<GameCore::Definition::GovernorPromotionPrereq*, std::__1::allocator<GameCore::Definition::GovernorPromotionPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22d6ee0);
}

// XP2 pending 0x22d6f00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::size() const {
    /* XP2 assembly
    0x22d6f00: mov    rax,QWORD PTR [rdi+0x8]
    0x22d6f04: sub    rax,QWORD PTR [rdi]
    0x22d6f07: shr    rax,0x3
    0x22d6f0b: ret
    */
    xp2::unimplemented(0x22d6f00);
}

// XP2 pending 0x22d6f10
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::push_back(GameCore::Definition::GovernorPromotionPrereq * value) {
    /* XP2 assembly
    0x22d6f10: push   rax
    0x22d6f11: mov    QWORD PTR [rsp],rsi
    0x22d6f15: mov    rax,QWORD PTR [rdi+0x8]
    0x22d6f19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22d6f1d: jae    22d6f2d
    0x22d6f1f: mov    rcx,QWORD PTR [rsp]
    0x22d6f23: mov    QWORD PTR [rax],rcx
    0x22d6f26: add    QWORD PTR [rdi+0x8],0x8
    0x22d6f2b: pop    rax
    0x22d6f2c: ret
    0x22d6f2d: mov    rsi,rsp
    0x22d6f30: call   1f0b800 <void std::__1::vector<GameCore::Definition::GovernorPromotionPrereq*, std::__1::allocator<GameCore::Definition::GovernorPromotionPrereq*> >::__emplace_back_slow_path<GameCore::Definition::GovernorPromotionPrereq*>(GameCore::Definition::GovernorPromotionPrereq*&&)@plt>
    0x22d6f35: pop    rax
    0x22d6f36: ret
    */
    xp2::unimplemented(0x22d6f10);
}

// XP2 pending 0x231c660
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::begin() {
    /* XP2 assembly
    0x231c660: mov    rax,QWORD PTR [rdi]
    0x231c663: ret
    */
    xp2::unimplemented(0x231c660);
}

// XP2 pending 0x231c670
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">>::end() {
    /* XP2 assembly
    0x231c670: mov    rax,QWORD PTR [rdi+0x8]
    0x231c674: ret
    */
    xp2::unimplemented(0x231c670);
}

// XP2 pending 0x2246c50
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246c50: xorps  xmm0,xmm0
    0x2246c53: movups XMMWORD PTR [rdi],xmm0
    0x2246c56: mov    QWORD PTR [rdi+0x10],0x0
    0x2246c5e: ret
    */
    xp2::unimplemented(0x2246c50);
}

// XP2 pending 0x2248f70
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248f70: push   rbx
    0x2248f71: mov    rbx,rdi
    0x2248f74: call   1edcfe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::clear()@plt>
    0x2248f79: mov    rdi,rbx
    0x2248f7c: pop    rbx
    0x2248f7d: jmp    1efa9b0 <std::__1::__vector_base<GameCore::Definition::GovernorPromotionSet*, std::__1::allocator<GameCore::Definition::GovernorPromotionSet*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248f70);
}

// XP2 pending 0x22a15c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::clear() {
    /* XP2 assembly
    0x22a15c0: push   r15
    0x22a15c2: push   r14
    0x22a15c4: push   rbx
    0x22a15c5: mov    r14,rdi
    0x22a15c8: mov    rbx,QWORD PTR [r14]
    0x22a15cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a15cf: cmp    rbx,r15
    0x22a15d2: je     22a15f7
    0x22a15d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a15e0: mov    rdi,QWORD PTR [rbx]
    0x22a15e3: test   rdi,rdi
    0x22a15e6: je     22a15ee
    0x22a15e8: mov    rax,QWORD PTR [rdi]
    0x22a15eb: call   QWORD PTR [rax+0x8]
    0x22a15ee: add    rbx,0x8
    0x22a15f2: cmp    r15,rbx
    0x22a15f5: jne    22a15e0
    0x22a15f7: mov    rax,QWORD PTR [r14]
    0x22a15fa: mov    QWORD PTR [r14+0x8],rax
    0x22a15fe: pop    rbx
    0x22a15ff: pop    r14
    0x22a1601: pop    r15
    0x22a1603: ret
    */
    xp2::unimplemented(0x22a15c0);
}

// XP2 pending 0x22d71e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d71e0: mov    esi,esi
    0x22d71e2: jmp    1e872a0 <std::__1::vector<GameCore::Definition::GovernorPromotionSet*, std::__1::allocator<GameCore::Definition::GovernorPromotionSet*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22d71e0);
}

// XP2 pending 0x22d7200
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::size() const {
    /* XP2 assembly
    0x22d7200: mov    rax,QWORD PTR [rdi+0x8]
    0x22d7204: sub    rax,QWORD PTR [rdi]
    0x22d7207: shr    rax,0x3
    0x22d720b: ret
    */
    xp2::unimplemented(0x22d7200);
}

// XP2 pending 0x22d7210
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::push_back(GameCore::Definition::GovernorPromotionSet * value) {
    /* XP2 assembly
    0x22d7210: push   rax
    0x22d7211: mov    QWORD PTR [rsp],rsi
    0x22d7215: mov    rax,QWORD PTR [rdi+0x8]
    0x22d7219: cmp    rax,QWORD PTR [rdi+0x10]
    0x22d721d: jae    22d722d
    0x22d721f: mov    rcx,QWORD PTR [rsp]
    0x22d7223: mov    QWORD PTR [rax],rcx
    0x22d7226: add    QWORD PTR [rdi+0x8],0x8
    0x22d722b: pop    rax
    0x22d722c: ret
    0x22d722d: mov    rsi,rsp
    0x22d7230: call   1f73370 <void std::__1::vector<GameCore::Definition::GovernorPromotionSet*, std::__1::allocator<GameCore::Definition::GovernorPromotionSet*> >::__emplace_back_slow_path<GameCore::Definition::GovernorPromotionSet*>(GameCore::Definition::GovernorPromotionSet*&&)@plt>
    0x22d7235: pop    rax
    0x22d7236: ret
    */
    xp2::unimplemented(0x22d7210);
}

// XP2 pending 0x231c690
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::begin() {
    /* XP2 assembly
    0x231c690: mov    rax,QWORD PTR [rdi]
    0x231c693: ret
    */
    xp2::unimplemented(0x231c690);
}

// XP2 pending 0x231c6a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">>::end() {
    /* XP2 assembly
    0x231c6a0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c6a4: ret
    */
    xp2::unimplemented(0x231c6a0);
}

// XP2 pending 0x2246c60
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246c60: xorps  xmm0,xmm0
    0x2246c63: movups XMMWORD PTR [rdi],xmm0
    0x2246c66: mov    QWORD PTR [rdi+0x10],0x0
    0x2246c6e: ret
    */
    xp2::unimplemented(0x2246c60);
}

// XP2 pending 0x2248f50
DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248f50: push   rbx
    0x2248f51: mov    rbx,rdi
    0x2248f54: call   1e59b10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::clear()@plt>
    0x2248f59: mov    rdi,rbx
    0x2248f5c: pop    rbx
    0x2248f5d: jmp    1e0d6a0 <std::__1::__vector_base<GameCore::Definition::GovernorReplace*, std::__1::allocator<GameCore::Definition::GovernorReplace*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248f50);
}

// XP2 pending 0x2295ac0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::begin() {
    /* XP2 assembly
    0x2295ac0: mov    rax,QWORD PTR [rdi]
    0x2295ac3: ret
    */
    xp2::unimplemented(0x2295ac0);
}

// XP2 pending 0x2295ad0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::end() {
    /* XP2 assembly
    0x2295ad0: mov    rax,QWORD PTR [rdi+0x8]
    0x2295ad4: ret
    */
    xp2::unimplemented(0x2295ad0);
}

// XP2 pending 0x22a1630
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::clear() {
    /* XP2 assembly
    0x22a1630: push   r15
    0x22a1632: push   r14
    0x22a1634: push   rbx
    0x22a1635: mov    r14,rdi
    0x22a1638: mov    rbx,QWORD PTR [r14]
    0x22a163b: mov    r15,QWORD PTR [r14+0x8]
    0x22a163f: cmp    rbx,r15
    0x22a1642: je     22a1667
    0x22a1644: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1650: mov    rdi,QWORD PTR [rbx]
    0x22a1653: test   rdi,rdi
    0x22a1656: je     22a165e
    0x22a1658: mov    rax,QWORD PTR [rdi]
    0x22a165b: call   QWORD PTR [rax+0x8]
    0x22a165e: add    rbx,0x8
    0x22a1662: cmp    r15,rbx
    0x22a1665: jne    22a1650
    0x22a1667: mov    rax,QWORD PTR [r14]
    0x22a166a: mov    QWORD PTR [r14+0x8],rax
    0x22a166e: pop    rbx
    0x22a166f: pop    r14
    0x22a1671: pop    r15
    0x22a1673: ret
    */
    xp2::unimplemented(0x22a1630);
}

// XP2 pending 0x22d74e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d74e0: mov    esi,esi
    0x22d74e2: jmp    1f09eb0 <std::__1::vector<GameCore::Definition::GovernorReplace*, std::__1::allocator<GameCore::Definition::GovernorReplace*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22d74e0);
}

// XP2 pending 0x22d7510
void DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::push_back(GameCore::Definition::GovernorReplace * value) {
    /* XP2 assembly
    0x22d7510: push   rax
    0x22d7511: mov    QWORD PTR [rsp],rsi
    0x22d7515: mov    rax,QWORD PTR [rdi+0x8]
    0x22d7519: cmp    rax,QWORD PTR [rdi+0x10]
    0x22d751d: jae    22d752d
    0x22d751f: mov    rcx,QWORD PTR [rsp]
    0x22d7523: mov    QWORD PTR [rax],rcx
    0x22d7526: add    QWORD PTR [rdi+0x8],0x8
    0x22d752b: pop    rax
    0x22d752c: ret
    0x22d752d: mov    rsi,rsp
    0x22d7530: call   1f48890 <void std::__1::vector<GameCore::Definition::GovernorReplace*, std::__1::allocator<GameCore::Definition::GovernorReplace*> >::__emplace_back_slow_path<GameCore::Definition::GovernorReplace*>(GameCore::Definition::GovernorReplace*&&)@plt>
    0x22d7535: pop    rax
    0x22d7536: ret
    */
    xp2::unimplemented(0x22d7510);
}

// XP2 pending 0x2b0d590
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::begin() const {
    /* XP2 assembly
    0x2b0d590: mov    rax,QWORD PTR [rdi]
    0x2b0d593: ret
    */
    xp2::unimplemented(0x2b0d590);
}

// XP2 pending 0x2b0d5a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">>::end() const {
    /* XP2 assembly
    0x2b0d5a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2b0d5a4: ret
    */
    xp2::unimplemented(0x2b0d5a0);
}

// XP2 pending 0x2246ce0
DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246ce0: xorps  xmm0,xmm0
    0x2246ce3: movups XMMWORD PTR [rdi],xmm0
    0x2246ce6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246cee: ret
    */
    xp2::unimplemented(0x2246ce0);
}

// XP2 pending 0x2248e50
DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248e50: push   rbx
    0x2248e51: mov    rbx,rdi
    0x2248e54: call   1eea690 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::clear()@plt>
    0x2248e59: mov    rdi,rbx
    0x2248e5c: pop    rbx
    0x2248e5d: jmp    1f89c10 <std::__1::__vector_base<GameCore::Definition::GreatWorkModifier*, std::__1::allocator<GameCore::Definition::GreatWorkModifier*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248e50);
}

// XP2 pending 0x22a19b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::clear() {
    /* XP2 assembly
    0x22a19b0: push   r15
    0x22a19b2: push   r14
    0x22a19b4: push   rbx
    0x22a19b5: mov    r14,rdi
    0x22a19b8: mov    rbx,QWORD PTR [r14]
    0x22a19bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a19bf: cmp    rbx,r15
    0x22a19c2: je     22a19e7
    0x22a19c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a19d0: mov    rdi,QWORD PTR [rbx]
    0x22a19d3: test   rdi,rdi
    0x22a19d6: je     22a19de
    0x22a19d8: mov    rax,QWORD PTR [rdi]
    0x22a19db: call   QWORD PTR [rax+0x8]
    0x22a19de: add    rbx,0x8
    0x22a19e2: cmp    r15,rbx
    0x22a19e5: jne    22a19d0
    0x22a19e7: mov    rax,QWORD PTR [r14]
    0x22a19ea: mov    QWORD PTR [r14+0x8],rax
    0x22a19ee: pop    rbx
    0x22a19ef: pop    r14
    0x22a19f1: pop    r15
    0x22a19f3: ret
    */
    xp2::unimplemented(0x22a19b0);
}

// XP2 pending 0x22da6a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22da6a0: mov    esi,esi
    0x22da6a2: jmp    1e7bc70 <std::__1::vector<GameCore::Definition::GreatWorkModifier*, std::__1::allocator<GameCore::Definition::GreatWorkModifier*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22da6a0);
}

// XP2 pending 0x22da6c0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::size() const {
    /* XP2 assembly
    0x22da6c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22da6c4: sub    rax,QWORD PTR [rdi]
    0x22da6c7: shr    rax,0x3
    0x22da6cb: ret
    */
    xp2::unimplemented(0x22da6c0);
}

// XP2 pending 0x22da6d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::push_back(GameCore::Definition::GreatWorkModifier * value) {
    /* XP2 assembly
    0x22da6d0: push   rax
    0x22da6d1: mov    QWORD PTR [rsp],rsi
    0x22da6d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22da6d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22da6dd: jae    22da6ed
    0x22da6df: mov    rcx,QWORD PTR [rsp]
    0x22da6e3: mov    QWORD PTR [rax],rcx
    0x22da6e6: add    QWORD PTR [rdi+0x8],0x8
    0x22da6eb: pop    rax
    0x22da6ec: ret
    0x22da6ed: mov    rsi,rsp
    0x22da6f0: call   1e3b4f0 <void std::__1::vector<GameCore::Definition::GreatWorkModifier*, std::__1::allocator<GameCore::Definition::GreatWorkModifier*> >::__emplace_back_slow_path<GameCore::Definition::GreatWorkModifier*>(GameCore::Definition::GreatWorkModifier*&&)@plt>
    0x22da6f5: pop    rax
    0x22da6f6: ret
    */
    xp2::unimplemented(0x22da6d0);
}

// XP2 pending 0x231c860
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::begin() {
    /* XP2 assembly
    0x231c860: mov    rax,QWORD PTR [rdi]
    0x231c863: ret
    */
    xp2::unimplemented(0x231c860);
}

// XP2 pending 0x231c870
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">>::end() {
    /* XP2 assembly
    0x231c870: mov    rax,QWORD PTR [rdi+0x8]
    0x231c874: ret
    */
    xp2::unimplemented(0x231c870);
}

// XP2 pending 0x205add0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::begin() const {
    /* XP2 assembly
    0x205add0: mov    rax,QWORD PTR [rdi]
    0x205add3: ret
    */
    xp2::unimplemented(0x205add0);
}

// XP2 pending 0x205ade0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::end() const {
    /* XP2 assembly
    0x205ade0: mov    rax,QWORD PTR [rdi+0x8]
    0x205ade4: ret
    */
    xp2::unimplemented(0x205ade0);
}

// XP2 pending 0x2246cc0
DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246cc0: xorps  xmm0,xmm0
    0x2246cc3: movups XMMWORD PTR [rdi],xmm0
    0x2246cc6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246cce: ret
    */
    xp2::unimplemented(0x2246cc0);
}

// XP2 pending 0x2248e90
DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248e90: push   rbx
    0x2248e91: mov    rbx,rdi
    0x2248e94: call   1f57460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::clear()@plt>
    0x2248e99: mov    rdi,rbx
    0x2248e9c: pop    rbx
    0x2248e9d: jmp    1f53ef0 <std::__1::__vector_base<GameCore::Definition::GreatWork_ValidSubType*, std::__1::allocator<GameCore::Definition::GreatWork_ValidSubType*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248e90);
}

// XP2 pending 0x2296910
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::begin() {
    /* XP2 assembly
    0x2296910: mov    rax,QWORD PTR [rdi]
    0x2296913: ret
    */
    xp2::unimplemented(0x2296910);
}

// XP2 pending 0x2296920
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::end() {
    /* XP2 assembly
    0x2296920: mov    rax,QWORD PTR [rdi+0x8]
    0x2296924: ret
    */
    xp2::unimplemented(0x2296920);
}

// XP2 pending 0x22a18d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::clear() {
    /* XP2 assembly
    0x22a18d0: push   r15
    0x22a18d2: push   r14
    0x22a18d4: push   rbx
    0x22a18d5: mov    r14,rdi
    0x22a18d8: mov    rbx,QWORD PTR [r14]
    0x22a18db: mov    r15,QWORD PTR [r14+0x8]
    0x22a18df: cmp    rbx,r15
    0x22a18e2: je     22a1907
    0x22a18e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a18f0: mov    rdi,QWORD PTR [rbx]
    0x22a18f3: test   rdi,rdi
    0x22a18f6: je     22a18fe
    0x22a18f8: mov    rax,QWORD PTR [rdi]
    0x22a18fb: call   QWORD PTR [rax+0x8]
    0x22a18fe: add    rbx,0x8
    0x22a1902: cmp    r15,rbx
    0x22a1905: jne    22a18f0
    0x22a1907: mov    rax,QWORD PTR [r14]
    0x22a190a: mov    QWORD PTR [r14+0x8],rax
    0x22a190e: pop    rbx
    0x22a190f: pop    r14
    0x22a1911: pop    r15
    0x22a1913: ret
    */
    xp2::unimplemented(0x22a18d0);
}

// XP2 pending 0x22da0a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22da0a0: mov    esi,esi
    0x22da0a2: jmp    1f2b4a0 <std::__1::vector<GameCore::Definition::GreatWork_ValidSubType*, std::__1::allocator<GameCore::Definition::GreatWork_ValidSubType*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22da0a0);
}

// XP2 pending 0x22da0c0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::size() const {
    /* XP2 assembly
    0x22da0c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22da0c4: sub    rax,QWORD PTR [rdi]
    0x22da0c7: shr    rax,0x3
    0x22da0cb: ret
    */
    xp2::unimplemented(0x22da0c0);
}

// XP2 pending 0x22da0d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">>::push_back(GameCore::Definition::GreatWork_ValidSubType * value) {
    /* XP2 assembly
    0x22da0d0: push   rax
    0x22da0d1: mov    QWORD PTR [rsp],rsi
    0x22da0d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22da0d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22da0dd: jae    22da0ed
    0x22da0df: mov    rcx,QWORD PTR [rsp]
    0x22da0e3: mov    QWORD PTR [rax],rcx
    0x22da0e6: add    QWORD PTR [rdi+0x8],0x8
    0x22da0eb: pop    rax
    0x22da0ec: ret
    0x22da0ed: mov    rsi,rsp
    0x22da0f0: call   1f31800 <void std::__1::vector<GameCore::Definition::GreatWork_ValidSubType*, std::__1::allocator<GameCore::Definition::GreatWork_ValidSubType*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork_ValidSubType*>(GameCore::Definition::GreatWork_ValidSubType*&&)@plt>
    0x22da0f5: pop    rax
    0x22da0f6: ret
    */
    xp2::unimplemented(0x22da0d0);
}

// XP2 pending 0x2246cd0
DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246cd0: xorps  xmm0,xmm0
    0x2246cd3: movups XMMWORD PTR [rdi],xmm0
    0x2246cd6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246cde: ret
    */
    xp2::unimplemented(0x2246cd0);
}

// XP2 pending 0x2248e70
DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248e70: push   rbx
    0x2248e71: mov    rbx,rdi
    0x2248e74: call   1e360d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::clear()@plt>
    0x2248e79: mov    rdi,rbx
    0x2248e7c: pop    rbx
    0x2248e7d: jmp    1e0ffe0 <std::__1::__vector_base<GameCore::Definition::GreatWork_YieldChange*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248e70);
}

// XP2 pending 0x2296510
const GameCore::Definition::GreatWork_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2296510: push   rbp
    0x2296511: push   r15
    0x2296513: push   r14
    0x2296515: push   rbx
    0x2296516: push   rax
    0x2296517: mov    r14d,esi
    0x229651a: mov    rbp,QWORD PTR [rdi]
    0x229651d: mov    r15,QWORD PTR [rdi+0x8]
    0x2296521: cmp    rbp,r15
    0x2296524: je     229654a
    0x2296526: cs nop WORD PTR [rax+rax*1+0x0]
    0x2296530: mov    rbx,QWORD PTR [rbp+0x0]
    0x2296534: mov    rdi,rbx
    0x2296537: call   1f5f660 <GameCore::Definition::GreatWork_YieldChange::GetDatabaseRowId() const@plt>
    0x229653c: cmp    eax,r14d
    0x229653f: je     229654c
    0x2296541: add    rbp,0x8
    0x2296545: cmp    r15,rbp
    0x2296548: jne    2296530
    0x229654a: xor    ebx,ebx
    0x229654c: mov    rax,rbx
    0x229654f: add    rsp,0x8
    0x2296553: pop    rbx
    0x2296554: pop    r14
    0x2296556: pop    r15
    0x2296558: pop    rbp
    0x2296559: ret
    */
    xp2::unimplemented(0x2296510);
}

// XP2 pending 0x2296a00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::begin() {
    /* XP2 assembly
    0x2296a00: mov    rax,QWORD PTR [rdi]
    0x2296a03: ret
    */
    xp2::unimplemented(0x2296a00);
}

// XP2 pending 0x2296a10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::end() {
    /* XP2 assembly
    0x2296a10: mov    rax,QWORD PTR [rdi+0x8]
    0x2296a14: ret
    */
    xp2::unimplemented(0x2296a10);
}

// XP2 pending 0x22a1940
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::clear() {
    /* XP2 assembly
    0x22a1940: push   r15
    0x22a1942: push   r14
    0x22a1944: push   rbx
    0x22a1945: mov    r14,rdi
    0x22a1948: mov    rbx,QWORD PTR [r14]
    0x22a194b: mov    r15,QWORD PTR [r14+0x8]
    0x22a194f: cmp    rbx,r15
    0x22a1952: je     22a1977
    0x22a1954: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1960: mov    rdi,QWORD PTR [rbx]
    0x22a1963: test   rdi,rdi
    0x22a1966: je     22a196e
    0x22a1968: mov    rax,QWORD PTR [rdi]
    0x22a196b: call   QWORD PTR [rax+0x8]
    0x22a196e: add    rbx,0x8
    0x22a1972: cmp    r15,rbx
    0x22a1975: jne    22a1960
    0x22a1977: mov    rax,QWORD PTR [r14]
    0x22a197a: mov    QWORD PTR [r14+0x8],rax
    0x22a197e: pop    rbx
    0x22a197f: pop    r14
    0x22a1981: pop    r15
    0x22a1983: ret
    */
    xp2::unimplemented(0x22a1940);
}

// XP2 pending 0x22da3a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22da3a0: mov    esi,esi
    0x22da3a2: jmp    1f5ffc0 <std::__1::vector<GameCore::Definition::GreatWork_YieldChange*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22da3a0);
}

// XP2 pending 0x22da3c0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::size() const {
    /* XP2 assembly
    0x22da3c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22da3c4: sub    rax,QWORD PTR [rdi]
    0x22da3c7: shr    rax,0x3
    0x22da3cb: ret
    */
    xp2::unimplemented(0x22da3c0);
}

// XP2 pending 0x22da3d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::push_back(GameCore::Definition::GreatWork_YieldChange * value) {
    /* XP2 assembly
    0x22da3d0: push   rax
    0x22da3d1: mov    QWORD PTR [rsp],rsi
    0x22da3d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22da3d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22da3dd: jae    22da3ed
    0x22da3df: mov    rcx,QWORD PTR [rsp]
    0x22da3e3: mov    QWORD PTR [rax],rcx
    0x22da3e6: add    QWORD PTR [rdi+0x8],0x8
    0x22da3eb: pop    rax
    0x22da3ec: ret
    0x22da3ed: mov    rsi,rsp
    0x22da3f0: call   1f43bc0 <void std::__1::vector<GameCore::Definition::GreatWork_YieldChange*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork_YieldChange*>(GameCore::Definition::GreatWork_YieldChange*&&)@plt>
    0x22da3f5: pop    rax
    0x22da3f6: ret
    */
    xp2::unimplemented(0x22da3d0);
}

// XP2 pending 0x2246d40
DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246d40: xorps  xmm0,xmm0
    0x2246d43: movups XMMWORD PTR [rdi],xmm0
    0x2246d46: mov    QWORD PTR [rdi+0x10],0x0
    0x2246d4e: ret
    */
    xp2::unimplemented(0x2246d40);
}

// XP2 pending 0x2248d90
DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248d90: push   rbx
    0x2248d91: mov    rbx,rdi
    0x2248d94: call   1ef46b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::clear()@plt>
    0x2248d99: mov    rdi,rbx
    0x2248d9c: pop    rbx
    0x2248d9d: jmp    1f55a90 <std::__1::__vector_base<GameCore::Definition::HeroClassProgression*, std::__1::allocator<GameCore::Definition::HeroClassProgression*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248d90);
}

// XP2 pending 0x2296ae0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::begin() {
    /* XP2 assembly
    0x2296ae0: mov    rax,QWORD PTR [rdi]
    0x2296ae3: ret
    */
    xp2::unimplemented(0x2296ae0);
}

// XP2 pending 0x2296af0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::end() {
    /* XP2 assembly
    0x2296af0: mov    rax,QWORD PTR [rdi+0x8]
    0x2296af4: ret
    */
    xp2::unimplemented(0x2296af0);
}

// XP2 pending 0x22a1c50
void DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::clear() {
    /* XP2 assembly
    0x22a1c50: push   r15
    0x22a1c52: push   r14
    0x22a1c54: push   rbx
    0x22a1c55: mov    r14,rdi
    0x22a1c58: mov    rbx,QWORD PTR [r14]
    0x22a1c5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1c5f: cmp    rbx,r15
    0x22a1c62: je     22a1c87
    0x22a1c64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1c70: mov    rdi,QWORD PTR [rbx]
    0x22a1c73: test   rdi,rdi
    0x22a1c76: je     22a1c7e
    0x22a1c78: mov    rax,QWORD PTR [rdi]
    0x22a1c7b: call   QWORD PTR [rax+0x8]
    0x22a1c7e: add    rbx,0x8
    0x22a1c82: cmp    r15,rbx
    0x22a1c85: jne    22a1c70
    0x22a1c87: mov    rax,QWORD PTR [r14]
    0x22a1c8a: mov    QWORD PTR [r14+0x8],rax
    0x22a1c8e: pop    rbx
    0x22a1c8f: pop    r14
    0x22a1c91: pop    r15
    0x22a1c93: ret
    */
    xp2::unimplemented(0x22a1c50);
}

// XP2 pending 0x22dd270
void DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dd270: mov    esi,esi
    0x22dd272: jmp    1e8fbe0 <std::__1::vector<GameCore::Definition::HeroClassProgression*, std::__1::allocator<GameCore::Definition::HeroClassProgression*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22dd270);
}

// XP2 pending 0x22dd290
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::size() const {
    /* XP2 assembly
    0x22dd290: mov    rax,QWORD PTR [rdi+0x8]
    0x22dd294: sub    rax,QWORD PTR [rdi]
    0x22dd297: shr    rax,0x3
    0x22dd29b: ret
    */
    xp2::unimplemented(0x22dd290);
}

// XP2 pending 0x22dd2a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::push_back(GameCore::Definition::HeroClassProgression * value) {
    /* XP2 assembly
    0x22dd2a0: push   rax
    0x22dd2a1: mov    QWORD PTR [rsp],rsi
    0x22dd2a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22dd2a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22dd2ad: jae    22dd2bd
    0x22dd2af: mov    rcx,QWORD PTR [rsp]
    0x22dd2b3: mov    QWORD PTR [rax],rcx
    0x22dd2b6: add    QWORD PTR [rdi+0x8],0x8
    0x22dd2bb: pop    rax
    0x22dd2bc: ret
    0x22dd2bd: mov    rsi,rsp
    0x22dd2c0: call   1eec8b0 <void std::__1::vector<GameCore::Definition::HeroClassProgression*, std::__1::allocator<GameCore::Definition::HeroClassProgression*> >::__emplace_back_slow_path<GameCore::Definition::HeroClassProgression*>(GameCore::Definition::HeroClassProgression*&&)@plt>
    0x22dd2c5: pop    rax
    0x22dd2c6: ret
    */
    xp2::unimplemented(0x22dd2a0);
}

// XP2 pending 0x265ae60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::begin() const {
    /* XP2 assembly
    0x265ae60: mov    rax,QWORD PTR [rdi]
    0x265ae63: ret
    */
    xp2::unimplemented(0x265ae60);
}

// XP2 pending 0x265ae70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">>::end() const {
    /* XP2 assembly
    0x265ae70: mov    rax,QWORD PTR [rdi+0x8]
    0x265ae74: ret
    */
    xp2::unimplemented(0x265ae70);
}

// XP2 pending 0x2246d50
DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246d50: xorps  xmm0,xmm0
    0x2246d53: movups XMMWORD PTR [rdi],xmm0
    0x2246d56: mov    QWORD PTR [rdi+0x10],0x0
    0x2246d5e: ret
    */
    xp2::unimplemented(0x2246d50);
}

// XP2 pending 0x2248d70
DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248d70: push   rbx
    0x2248d71: mov    rbx,rdi
    0x2248d74: call   1e706f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::clear()@plt>
    0x2248d79: mov    rdi,rbx
    0x2248d7c: pop    rbx
    0x2248d7d: jmp    1ea5850 <std::__1::__vector_base<GameCore::Definition::HeroClassUnitCommand*, std::__1::allocator<GameCore::Definition::HeroClassUnitCommand*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248d70);
}

// XP2 pending 0x2296b90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::begin() {
    /* XP2 assembly
    0x2296b90: mov    rax,QWORD PTR [rdi]
    0x2296b93: ret
    */
    xp2::unimplemented(0x2296b90);
}

// XP2 pending 0x2296ba0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::end() {
    /* XP2 assembly
    0x2296ba0: mov    rax,QWORD PTR [rdi+0x8]
    0x2296ba4: ret
    */
    xp2::unimplemented(0x2296ba0);
}

// XP2 pending 0x22a1cc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::clear() {
    /* XP2 assembly
    0x22a1cc0: push   r15
    0x22a1cc2: push   r14
    0x22a1cc4: push   rbx
    0x22a1cc5: mov    r14,rdi
    0x22a1cc8: mov    rbx,QWORD PTR [r14]
    0x22a1ccb: mov    r15,QWORD PTR [r14+0x8]
    0x22a1ccf: cmp    rbx,r15
    0x22a1cd2: je     22a1cf7
    0x22a1cd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1ce0: mov    rdi,QWORD PTR [rbx]
    0x22a1ce3: test   rdi,rdi
    0x22a1ce6: je     22a1cee
    0x22a1ce8: mov    rax,QWORD PTR [rdi]
    0x22a1ceb: call   QWORD PTR [rax+0x8]
    0x22a1cee: add    rbx,0x8
    0x22a1cf2: cmp    r15,rbx
    0x22a1cf5: jne    22a1ce0
    0x22a1cf7: mov    rax,QWORD PTR [r14]
    0x22a1cfa: mov    QWORD PTR [r14+0x8],rax
    0x22a1cfe: pop    rbx
    0x22a1cff: pop    r14
    0x22a1d01: pop    r15
    0x22a1d03: ret
    */
    xp2::unimplemented(0x22a1cc0);
}

// XP2 pending 0x22dd570
void DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dd570: mov    esi,esi
    0x22dd572: jmp    1f8c7e0 <std::__1::vector<GameCore::Definition::HeroClassUnitCommand*, std::__1::allocator<GameCore::Definition::HeroClassUnitCommand*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22dd570);
}

// XP2 pending 0x22dd590
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::size() const {
    /* XP2 assembly
    0x22dd590: mov    rax,QWORD PTR [rdi+0x8]
    0x22dd594: sub    rax,QWORD PTR [rdi]
    0x22dd597: shr    rax,0x3
    0x22dd59b: ret
    */
    xp2::unimplemented(0x22dd590);
}

// XP2 pending 0x22dd5a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::push_back(GameCore::Definition::HeroClassUnitCommand * value) {
    /* XP2 assembly
    0x22dd5a0: push   rax
    0x22dd5a1: mov    QWORD PTR [rsp],rsi
    0x22dd5a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22dd5a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22dd5ad: jae    22dd5bd
    0x22dd5af: mov    rcx,QWORD PTR [rsp]
    0x22dd5b3: mov    QWORD PTR [rax],rcx
    0x22dd5b6: add    QWORD PTR [rdi+0x8],0x8
    0x22dd5bb: pop    rax
    0x22dd5bc: ret
    0x22dd5bd: mov    rsi,rsp
    0x22dd5c0: call   1f7cc30 <void std::__1::vector<GameCore::Definition::HeroClassUnitCommand*, std::__1::allocator<GameCore::Definition::HeroClassUnitCommand*> >::__emplace_back_slow_path<GameCore::Definition::HeroClassUnitCommand*>(GameCore::Definition::HeroClassUnitCommand*&&)@plt>
    0x22dd5c5: pop    rax
    0x22dd5c6: ret
    */
    xp2::unimplemented(0x22dd5a0);
}

// XP2 pending 0x265b310
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::begin() const {
    /* XP2 assembly
    0x265b310: mov    rax,QWORD PTR [rdi]
    0x265b313: ret
    */
    xp2::unimplemented(0x265b310);
}

// XP2 pending 0x265b320
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">>::end() const {
    /* XP2 assembly
    0x265b320: mov    rax,QWORD PTR [rdi+0x8]
    0x265b324: ret
    */
    xp2::unimplemented(0x265b320);
}

// XP2 pending 0x2246d70
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246d70: xorps  xmm0,xmm0
    0x2246d73: movups XMMWORD PTR [rdi],xmm0
    0x2246d76: mov    QWORD PTR [rdi+0x10],0x0
    0x2246d7e: ret
    */
    xp2::unimplemented(0x2246d70);
}

// XP2 pending 0x2248d30
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248d30: push   rbx
    0x2248d31: mov    rbx,rdi
    0x2248d34: call   1e09f10 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::clear()@plt>
    0x2248d39: mov    rdi,rbx
    0x2248d3c: pop    rbx
    0x2248d3d: jmp    1f9e350 <std::__1::__vector_base<GameCore::Definition::Improvement_Adjacency*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248d30);
}

// XP2 pending 0x2296ca0
const GameCore::Definition::Improvement_Adjacency * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2296ca0: push   rbp
    0x2296ca1: push   r15
    0x2296ca3: push   r14
    0x2296ca5: push   rbx
    0x2296ca6: push   rax
    0x2296ca7: mov    r14d,esi
    0x2296caa: mov    rbp,QWORD PTR [rdi]
    0x2296cad: mov    r15,QWORD PTR [rdi+0x8]
    0x2296cb1: cmp    rbp,r15
    0x2296cb4: je     2296cda
    0x2296cb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2296cc0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2296cc4: mov    rdi,rbx
    0x2296cc7: call   1e6aea0 <GameCore::Definition::Improvement_Adjacency::GetDatabaseRowId() const@plt>
    0x2296ccc: cmp    eax,r14d
    0x2296ccf: je     2296cdc
    0x2296cd1: add    rbp,0x8
    0x2296cd5: cmp    r15,rbp
    0x2296cd8: jne    2296cc0
    0x2296cda: xor    ebx,ebx
    0x2296cdc: mov    rax,rbx
    0x2296cdf: add    rsp,0x8
    0x2296ce3: pop    rbx
    0x2296ce4: pop    r14
    0x2296ce6: pop    r15
    0x2296ce8: pop    rbp
    0x2296ce9: ret
    */
    xp2::unimplemented(0x2296ca0);
}

// XP2 pending 0x22989f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::begin() {
    /* XP2 assembly
    0x22989f0: mov    rax,QWORD PTR [rdi]
    0x22989f3: ret
    */
    xp2::unimplemented(0x22989f0);
}

// XP2 pending 0x2298a00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::end() {
    /* XP2 assembly
    0x2298a00: mov    rax,QWORD PTR [rdi+0x8]
    0x2298a04: ret
    */
    xp2::unimplemented(0x2298a00);
}

// XP2 pending 0x22a1da0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::clear() {
    /* XP2 assembly
    0x22a1da0: push   r15
    0x22a1da2: push   r14
    0x22a1da4: push   rbx
    0x22a1da5: mov    r14,rdi
    0x22a1da8: mov    rbx,QWORD PTR [r14]
    0x22a1dab: mov    r15,QWORD PTR [r14+0x8]
    0x22a1daf: cmp    rbx,r15
    0x22a1db2: je     22a1dd7
    0x22a1db4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1dc0: mov    rdi,QWORD PTR [rbx]
    0x22a1dc3: test   rdi,rdi
    0x22a1dc6: je     22a1dce
    0x22a1dc8: mov    rax,QWORD PTR [rdi]
    0x22a1dcb: call   QWORD PTR [rax+0x8]
    0x22a1dce: add    rbx,0x8
    0x22a1dd2: cmp    r15,rbx
    0x22a1dd5: jne    22a1dc0
    0x22a1dd7: mov    rax,QWORD PTR [r14]
    0x22a1dda: mov    QWORD PTR [r14+0x8],rax
    0x22a1dde: pop    rbx
    0x22a1ddf: pop    r14
    0x22a1de1: pop    r15
    0x22a1de3: ret
    */
    xp2::unimplemented(0x22a1da0);
}

// XP2 pending 0x22de080
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22de080: mov    esi,esi
    0x22de082: jmp    1f64eb0 <std::__1::vector<GameCore::Definition::Improvement_Adjacency*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22de080);
}

// XP2 pending 0x22de0a0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::size() const {
    /* XP2 assembly
    0x22de0a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22de0a4: sub    rax,QWORD PTR [rdi]
    0x22de0a7: shr    rax,0x3
    0x22de0ab: ret
    */
    xp2::unimplemented(0x22de0a0);
}

// XP2 pending 0x22de0b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::push_back(GameCore::Definition::Improvement_Adjacency * value) {
    /* XP2 assembly
    0x22de0b0: push   rax
    0x22de0b1: mov    QWORD PTR [rsp],rsi
    0x22de0b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22de0b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22de0bd: jae    22de0cd
    0x22de0bf: mov    rcx,QWORD PTR [rsp]
    0x22de0c3: mov    QWORD PTR [rax],rcx
    0x22de0c6: add    QWORD PTR [rdi+0x8],0x8
    0x22de0cb: pop    rax
    0x22de0cc: ret
    0x22de0cd: mov    rsi,rsp
    0x22de0d0: call   1e1ffe0 <void std::__1::vector<GameCore::Definition::Improvement_Adjacency*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_Adjacency*>(GameCore::Definition::Improvement_Adjacency*&&)@plt>
    0x22de0d5: pop    rax
    0x22de0d6: ret
    */
    xp2::unimplemented(0x22de0b0);
}

// XP2 pending 0x2246d80
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246d80: xorps  xmm0,xmm0
    0x2246d83: movups XMMWORD PTR [rdi],xmm0
    0x2246d86: mov    QWORD PTR [rdi+0x10],0x0
    0x2246d8e: ret
    */
    xp2::unimplemented(0x2246d80);
}

// XP2 pending 0x2248d10
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248d10: push   rbx
    0x2248d11: mov    rbx,rdi
    0x2248d14: call   1e1a1e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::clear()@plt>
    0x2248d19: mov    rdi,rbx
    0x2248d1c: pop    rbx
    0x2248d1d: jmp    1e04f10 <std::__1::__vector_base<GameCore::Definition::Improvement_BonusYieldChange*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248d10);
}

// XP2 pending 0x2297020
const GameCore::Definition::Improvement_BonusYieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2297020: push   rbp
    0x2297021: push   r15
    0x2297023: push   r14
    0x2297025: push   rbx
    0x2297026: push   rax
    0x2297027: mov    r14d,esi
    0x229702a: mov    rbp,QWORD PTR [rdi]
    0x229702d: mov    r15,QWORD PTR [rdi+0x8]
    0x2297031: cmp    rbp,r15
    0x2297034: je     229705a
    0x2297036: cs nop WORD PTR [rax+rax*1+0x0]
    0x2297040: mov    rbx,QWORD PTR [rbp+0x0]
    0x2297044: mov    rdi,rbx
    0x2297047: call   1e4b6f0 <GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const@plt>
    0x229704c: cmp    eax,r14d
    0x229704f: je     229705c
    0x2297051: add    rbp,0x8
    0x2297055: cmp    r15,rbp
    0x2297058: jne    2297040
    0x229705a: xor    ebx,ebx
    0x229705c: mov    rax,rbx
    0x229705f: add    rsp,0x8
    0x2297063: pop    rbx
    0x2297064: pop    r14
    0x2297066: pop    r15
    0x2297068: pop    rbp
    0x2297069: ret
    */
    xp2::unimplemented(0x2297020);
}

// XP2 pending 0x2298a40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::begin() {
    /* XP2 assembly
    0x2298a40: mov    rax,QWORD PTR [rdi]
    0x2298a43: ret
    */
    xp2::unimplemented(0x2298a40);
}

// XP2 pending 0x2298a50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::end() {
    /* XP2 assembly
    0x2298a50: mov    rax,QWORD PTR [rdi+0x8]
    0x2298a54: ret
    */
    xp2::unimplemented(0x2298a50);
}

// XP2 pending 0x22a1e10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::clear() {
    /* XP2 assembly
    0x22a1e10: push   r15
    0x22a1e12: push   r14
    0x22a1e14: push   rbx
    0x22a1e15: mov    r14,rdi
    0x22a1e18: mov    rbx,QWORD PTR [r14]
    0x22a1e1b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1e1f: cmp    rbx,r15
    0x22a1e22: je     22a1e47
    0x22a1e24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1e30: mov    rdi,QWORD PTR [rbx]
    0x22a1e33: test   rdi,rdi
    0x22a1e36: je     22a1e3e
    0x22a1e38: mov    rax,QWORD PTR [rdi]
    0x22a1e3b: call   QWORD PTR [rax+0x8]
    0x22a1e3e: add    rbx,0x8
    0x22a1e42: cmp    r15,rbx
    0x22a1e45: jne    22a1e30
    0x22a1e47: mov    rax,QWORD PTR [r14]
    0x22a1e4a: mov    QWORD PTR [r14+0x8],rax
    0x22a1e4e: pop    rbx
    0x22a1e4f: pop    r14
    0x22a1e51: pop    r15
    0x22a1e53: ret
    */
    xp2::unimplemented(0x22a1e10);
}

// XP2 pending 0x22de380
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22de380: mov    esi,esi
    0x22de382: jmp    1f969d0 <std::__1::vector<GameCore::Definition::Improvement_BonusYieldChange*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22de380);
}

// XP2 pending 0x22de3a0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::size() const {
    /* XP2 assembly
    0x22de3a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22de3a4: sub    rax,QWORD PTR [rdi]
    0x22de3a7: shr    rax,0x3
    0x22de3ab: ret
    */
    xp2::unimplemented(0x22de3a0);
}

// XP2 pending 0x22de3b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::push_back(GameCore::Definition::Improvement_BonusYieldChange * value) {
    /* XP2 assembly
    0x22de3b0: push   rax
    0x22de3b1: mov    QWORD PTR [rsp],rsi
    0x22de3b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22de3b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22de3bd: jae    22de3cd
    0x22de3bf: mov    rcx,QWORD PTR [rsp]
    0x22de3c3: mov    QWORD PTR [rax],rcx
    0x22de3c6: add    QWORD PTR [rdi+0x8],0x8
    0x22de3cb: pop    rax
    0x22de3cc: ret
    0x22de3cd: mov    rsi,rsp
    0x22de3d0: call   1e23be0 <void std::__1::vector<GameCore::Definition::Improvement_BonusYieldChange*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_BonusYieldChange*>(GameCore::Definition::Improvement_BonusYieldChange*&&)@plt>
    0x22de3d5: pop    rax
    0x22de3d6: ret
    */
    xp2::unimplemented(0x22de3b0);
}

// XP2 pending 0x2246d90
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246d90: xorps  xmm0,xmm0
    0x2246d93: movups XMMWORD PTR [rdi],xmm0
    0x2246d96: mov    QWORD PTR [rdi+0x10],0x0
    0x2246d9e: ret
    */
    xp2::unimplemented(0x2246d90);
}

// XP2 pending 0x2248cf0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248cf0: push   rbx
    0x2248cf1: mov    rbx,rdi
    0x2248cf4: call   1e6dec0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::clear()@plt>
    0x2248cf9: mov    rdi,rbx
    0x2248cfc: pop    rbx
    0x2248cfd: jmp    1e5eec0 <std::__1::__vector_base<GameCore::Definition::Improvement_InvalidAdjacentFeature*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248cf0);
}

// XP2 pending 0x22973a0
const GameCore::Definition::Improvement_InvalidAdjacentFeature * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22973a0: push   rbp
    0x22973a1: push   r15
    0x22973a3: push   r14
    0x22973a5: push   rbx
    0x22973a6: push   rax
    0x22973a7: mov    r14d,esi
    0x22973aa: mov    rbp,QWORD PTR [rdi]
    0x22973ad: mov    r15,QWORD PTR [rdi+0x8]
    0x22973b1: cmp    rbp,r15
    0x22973b4: je     22973da
    0x22973b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22973c0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22973c4: mov    rdi,rbx
    0x22973c7: call   1f77d20 <GameCore::Definition::Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const@plt>
    0x22973cc: cmp    eax,r14d
    0x22973cf: je     22973dc
    0x22973d1: add    rbp,0x8
    0x22973d5: cmp    r15,rbp
    0x22973d8: jne    22973c0
    0x22973da: xor    ebx,ebx
    0x22973dc: mov    rax,rbx
    0x22973df: add    rsp,0x8
    0x22973e3: pop    rbx
    0x22973e4: pop    r14
    0x22973e6: pop    r15
    0x22973e8: pop    rbp
    0x22973e9: ret
    */
    xp2::unimplemented(0x22973a0);
}

// XP2 pending 0x2298b20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::begin() {
    /* XP2 assembly
    0x2298b20: mov    rax,QWORD PTR [rdi]
    0x2298b23: ret
    */
    xp2::unimplemented(0x2298b20);
}

// XP2 pending 0x2298b30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::end() {
    /* XP2 assembly
    0x2298b30: mov    rax,QWORD PTR [rdi+0x8]
    0x2298b34: ret
    */
    xp2::unimplemented(0x2298b30);
}

// XP2 pending 0x22a1e80
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::clear() {
    /* XP2 assembly
    0x22a1e80: push   r15
    0x22a1e82: push   r14
    0x22a1e84: push   rbx
    0x22a1e85: mov    r14,rdi
    0x22a1e88: mov    rbx,QWORD PTR [r14]
    0x22a1e8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1e8f: cmp    rbx,r15
    0x22a1e92: je     22a1eb7
    0x22a1e94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1ea0: mov    rdi,QWORD PTR [rbx]
    0x22a1ea3: test   rdi,rdi
    0x22a1ea6: je     22a1eae
    0x22a1ea8: mov    rax,QWORD PTR [rdi]
    0x22a1eab: call   QWORD PTR [rax+0x8]
    0x22a1eae: add    rbx,0x8
    0x22a1eb2: cmp    r15,rbx
    0x22a1eb5: jne    22a1ea0
    0x22a1eb7: mov    rax,QWORD PTR [r14]
    0x22a1eba: mov    QWORD PTR [r14+0x8],rax
    0x22a1ebe: pop    rbx
    0x22a1ebf: pop    r14
    0x22a1ec1: pop    r15
    0x22a1ec3: ret
    */
    xp2::unimplemented(0x22a1e80);
}

// XP2 pending 0x22de680
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22de680: mov    esi,esi
    0x22de682: jmp    1e87550 <std::__1::vector<GameCore::Definition::Improvement_InvalidAdjacentFeature*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22de680);
}

// XP2 pending 0x22de6a0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::size() const {
    /* XP2 assembly
    0x22de6a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22de6a4: sub    rax,QWORD PTR [rdi]
    0x22de6a7: shr    rax,0x3
    0x22de6ab: ret
    */
    xp2::unimplemented(0x22de6a0);
}

// XP2 pending 0x22de6b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::push_back(GameCore::Definition::Improvement_InvalidAdjacentFeature * value) {
    /* XP2 assembly
    0x22de6b0: push   rax
    0x22de6b1: mov    QWORD PTR [rsp],rsi
    0x22de6b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22de6b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22de6bd: jae    22de6cd
    0x22de6bf: mov    rcx,QWORD PTR [rsp]
    0x22de6c3: mov    QWORD PTR [rax],rcx
    0x22de6c6: add    QWORD PTR [rdi+0x8],0x8
    0x22de6cb: pop    rax
    0x22de6cc: ret
    0x22de6cd: mov    rsi,rsp
    0x22de6d0: call   1f78580 <void std::__1::vector<GameCore::Definition::Improvement_InvalidAdjacentFeature*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_InvalidAdjacentFeature*>(GameCore::Definition::Improvement_InvalidAdjacentFeature*&&)@plt>
    0x22de6d5: pop    rax
    0x22de6d6: ret
    */
    xp2::unimplemented(0x22de6b0);
}

// XP2 pending 0x2246dc0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246dc0: xorps  xmm0,xmm0
    0x2246dc3: movups XMMWORD PTR [rdi],xmm0
    0x2246dc6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246dce: ret
    */
    xp2::unimplemented(0x2246dc0);
}

// XP2 pending 0x2248c90
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248c90: push   rbx
    0x2248c91: mov    rbx,rdi
    0x2248c94: call   1f03470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::clear()@plt>
    0x2248c99: mov    rdi,rbx
    0x2248c9c: pop    rbx
    0x2248c9d: jmp    1ef16e0 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidAdjacentResource*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248c90);
}

// XP2 pending 0x22977e0
const GameCore::Definition::Improvement_ValidAdjacentResource * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22977e0: push   rbp
    0x22977e1: push   r15
    0x22977e3: push   r14
    0x22977e5: push   rbx
    0x22977e6: push   rax
    0x22977e7: mov    r14d,esi
    0x22977ea: mov    rbp,QWORD PTR [rdi]
    0x22977ed: mov    r15,QWORD PTR [rdi+0x8]
    0x22977f1: cmp    rbp,r15
    0x22977f4: je     229781a
    0x22977f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2297800: mov    rbx,QWORD PTR [rbp+0x0]
    0x2297804: mov    rdi,rbx
    0x2297807: call   1f9ee50 <GameCore::Definition::Improvement_ValidAdjacentResource::GetDatabaseRowId() const@plt>
    0x229780c: cmp    eax,r14d
    0x229780f: je     229781c
    0x2297811: add    rbp,0x8
    0x2297815: cmp    r15,rbp
    0x2297818: jne    2297800
    0x229781a: xor    ebx,ebx
    0x229781c: mov    rax,rbx
    0x229781f: add    rsp,0x8
    0x2297823: pop    rbx
    0x2297824: pop    r14
    0x2297826: pop    r15
    0x2297828: pop    rbp
    0x2297829: ret
    */
    xp2::unimplemented(0x22977e0);
}

// XP2 pending 0x2298c50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::begin() {
    /* XP2 assembly
    0x2298c50: mov    rax,QWORD PTR [rdi]
    0x2298c53: ret
    */
    xp2::unimplemented(0x2298c50);
}

// XP2 pending 0x2298c60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::end() {
    /* XP2 assembly
    0x2298c60: mov    rax,QWORD PTR [rdi+0x8]
    0x2298c64: ret
    */
    xp2::unimplemented(0x2298c60);
}

// XP2 pending 0x22a1fd0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::clear() {
    /* XP2 assembly
    0x22a1fd0: push   r15
    0x22a1fd2: push   r14
    0x22a1fd4: push   rbx
    0x22a1fd5: mov    r14,rdi
    0x22a1fd8: mov    rbx,QWORD PTR [r14]
    0x22a1fdb: mov    r15,QWORD PTR [r14+0x8]
    0x22a1fdf: cmp    rbx,r15
    0x22a1fe2: je     22a2007
    0x22a1fe4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1ff0: mov    rdi,QWORD PTR [rbx]
    0x22a1ff3: test   rdi,rdi
    0x22a1ff6: je     22a1ffe
    0x22a1ff8: mov    rax,QWORD PTR [rdi]
    0x22a1ffb: call   QWORD PTR [rax+0x8]
    0x22a1ffe: add    rbx,0x8
    0x22a2002: cmp    r15,rbx
    0x22a2005: jne    22a1ff0
    0x22a2007: mov    rax,QWORD PTR [r14]
    0x22a200a: mov    QWORD PTR [r14+0x8],rax
    0x22a200e: pop    rbx
    0x22a200f: pop    r14
    0x22a2011: pop    r15
    0x22a2013: ret
    */
    xp2::unimplemented(0x22a1fd0);
}

// XP2 pending 0x22df9e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22df9e0: mov    esi,esi
    0x22df9e2: jmp    1ef5a10 <std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentResource*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22df9e0);
}

// XP2 pending 0x22dfa00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::size() const {
    /* XP2 assembly
    0x22dfa00: mov    rax,QWORD PTR [rdi+0x8]
    0x22dfa04: sub    rax,QWORD PTR [rdi]
    0x22dfa07: shr    rax,0x3
    0x22dfa0b: ret
    */
    xp2::unimplemented(0x22dfa00);
}

// XP2 pending 0x22dfa10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::push_back(GameCore::Definition::Improvement_ValidAdjacentResource * value) {
    /* XP2 assembly
    0x22dfa10: push   rax
    0x22dfa11: mov    QWORD PTR [rsp],rsi
    0x22dfa15: mov    rax,QWORD PTR [rdi+0x8]
    0x22dfa19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22dfa1d: jae    22dfa2d
    0x22dfa1f: mov    rcx,QWORD PTR [rsp]
    0x22dfa23: mov    QWORD PTR [rax],rcx
    0x22dfa26: add    QWORD PTR [rdi+0x8],0x8
    0x22dfa2b: pop    rax
    0x22dfa2c: ret
    0x22dfa2d: mov    rsi,rsp
    0x22dfa30: call   1e225b0 <void std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentResource*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidAdjacentResource*>(GameCore::Definition::Improvement_ValidAdjacentResource*&&)@plt>
    0x22dfa35: pop    rax
    0x22dfa36: ret
    */
    xp2::unimplemented(0x22dfa10);
}

// XP2 pending 0x2246dd0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246dd0: xorps  xmm0,xmm0
    0x2246dd3: movups XMMWORD PTR [rdi],xmm0
    0x2246dd6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246dde: ret
    */
    xp2::unimplemented(0x2246dd0);
}

// XP2 pending 0x2248c70
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248c70: push   rbx
    0x2248c71: mov    rbx,rdi
    0x2248c74: call   1e07390 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::clear()@plt>
    0x2248c79: mov    rdi,rbx
    0x2248c7c: pop    rbx
    0x2248c7d: jmp    1f34b70 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidAdjacentTerrain*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248c70);
}

// XP2 pending 0x2297b60
const GameCore::Definition::Improvement_ValidAdjacentTerrain * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2297b60: push   rbp
    0x2297b61: push   r15
    0x2297b63: push   r14
    0x2297b65: push   rbx
    0x2297b66: push   rax
    0x2297b67: mov    r14d,esi
    0x2297b6a: mov    rbp,QWORD PTR [rdi]
    0x2297b6d: mov    r15,QWORD PTR [rdi+0x8]
    0x2297b71: cmp    rbp,r15
    0x2297b74: je     2297b9a
    0x2297b76: cs nop WORD PTR [rax+rax*1+0x0]
    0x2297b80: mov    rbx,QWORD PTR [rbp+0x0]
    0x2297b84: mov    rdi,rbx
    0x2297b87: call   1e7ba20 <GameCore::Definition::Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const@plt>
    0x2297b8c: cmp    eax,r14d
    0x2297b8f: je     2297b9c
    0x2297b91: add    rbp,0x8
    0x2297b95: cmp    r15,rbp
    0x2297b98: jne    2297b80
    0x2297b9a: xor    ebx,ebx
    0x2297b9c: mov    rax,rbx
    0x2297b9f: add    rsp,0x8
    0x2297ba3: pop    rbx
    0x2297ba4: pop    r14
    0x2297ba6: pop    r15
    0x2297ba8: pop    rbp
    0x2297ba9: ret
    */
    xp2::unimplemented(0x2297b60);
}

// XP2 pending 0x2298cd0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::begin() {
    /* XP2 assembly
    0x2298cd0: mov    rax,QWORD PTR [rdi]
    0x2298cd3: ret
    */
    xp2::unimplemented(0x2298cd0);
}

// XP2 pending 0x2298ce0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::end() {
    /* XP2 assembly
    0x2298ce0: mov    rax,QWORD PTR [rdi+0x8]
    0x2298ce4: ret
    */
    xp2::unimplemented(0x2298ce0);
}

// XP2 pending 0x22a2040
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::clear() {
    /* XP2 assembly
    0x22a2040: push   r15
    0x22a2042: push   r14
    0x22a2044: push   rbx
    0x22a2045: mov    r14,rdi
    0x22a2048: mov    rbx,QWORD PTR [r14]
    0x22a204b: mov    r15,QWORD PTR [r14+0x8]
    0x22a204f: cmp    rbx,r15
    0x22a2052: je     22a2077
    0x22a2054: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2060: mov    rdi,QWORD PTR [rbx]
    0x22a2063: test   rdi,rdi
    0x22a2066: je     22a206e
    0x22a2068: mov    rax,QWORD PTR [rdi]
    0x22a206b: call   QWORD PTR [rax+0x8]
    0x22a206e: add    rbx,0x8
    0x22a2072: cmp    r15,rbx
    0x22a2075: jne    22a2060
    0x22a2077: mov    rax,QWORD PTR [r14]
    0x22a207a: mov    QWORD PTR [r14+0x8],rax
    0x22a207e: pop    rbx
    0x22a207f: pop    r14
    0x22a2081: pop    r15
    0x22a2083: ret
    */
    xp2::unimplemented(0x22a2040);
}

// XP2 pending 0x22dfce0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dfce0: mov    esi,esi
    0x22dfce2: jmp    1f38a80 <std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentTerrain*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22dfce0);
}

// XP2 pending 0x22dfd00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::size() const {
    /* XP2 assembly
    0x22dfd00: mov    rax,QWORD PTR [rdi+0x8]
    0x22dfd04: sub    rax,QWORD PTR [rdi]
    0x22dfd07: shr    rax,0x3
    0x22dfd0b: ret
    */
    xp2::unimplemented(0x22dfd00);
}

// XP2 pending 0x22dfd10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::push_back(GameCore::Definition::Improvement_ValidAdjacentTerrain * value) {
    /* XP2 assembly
    0x22dfd10: push   rax
    0x22dfd11: mov    QWORD PTR [rsp],rsi
    0x22dfd15: mov    rax,QWORD PTR [rdi+0x8]
    0x22dfd19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22dfd1d: jae    22dfd2d
    0x22dfd1f: mov    rcx,QWORD PTR [rsp]
    0x22dfd23: mov    QWORD PTR [rax],rcx
    0x22dfd26: add    QWORD PTR [rdi+0x8],0x8
    0x22dfd2b: pop    rax
    0x22dfd2c: ret
    0x22dfd2d: mov    rsi,rsp
    0x22dfd30: call   1f388b0 <void std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentTerrain*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidAdjacentTerrain*>(GameCore::Definition::Improvement_ValidAdjacentTerrain*&&)@plt>
    0x22dfd35: pop    rax
    0x22dfd36: ret
    */
    xp2::unimplemented(0x22dfd10);
}

// XP2 pending 0x2246de0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246de0: xorps  xmm0,xmm0
    0x2246de3: movups XMMWORD PTR [rdi],xmm0
    0x2246de6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246dee: ret
    */
    xp2::unimplemented(0x2246de0);
}

// XP2 pending 0x2248c50
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248c50: push   rbx
    0x2248c51: mov    rbx,rdi
    0x2248c54: call   1e64000 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::clear()@plt>
    0x2248c59: mov    rdi,rbx
    0x2248c5c: pop    rbx
    0x2248c5d: jmp    1e6f7b0 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248c50);
}

// XP2 pending 0x2297ee0
const GameCore::Definition::Improvement_ValidBuildUnit * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2297ee0: push   rbp
    0x2297ee1: push   r15
    0x2297ee3: push   r14
    0x2297ee5: push   rbx
    0x2297ee6: push   rax
    0x2297ee7: mov    r14d,esi
    0x2297eea: mov    rbp,QWORD PTR [rdi]
    0x2297eed: mov    r15,QWORD PTR [rdi+0x8]
    0x2297ef1: cmp    rbp,r15
    0x2297ef4: je     2297f1a
    0x2297ef6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2297f00: mov    rbx,QWORD PTR [rbp+0x0]
    0x2297f04: mov    rdi,rbx
    0x2297f07: call   1f453c0 <GameCore::Definition::Improvement_ValidBuildUnit::GetDatabaseRowId() const@plt>
    0x2297f0c: cmp    eax,r14d
    0x2297f0f: je     2297f1c
    0x2297f11: add    rbp,0x8
    0x2297f15: cmp    r15,rbp
    0x2297f18: jne    2297f00
    0x2297f1a: xor    ebx,ebx
    0x2297f1c: mov    rax,rbx
    0x2297f1f: add    rsp,0x8
    0x2297f23: pop    rbx
    0x2297f24: pop    r14
    0x2297f26: pop    r15
    0x2297f28: pop    rbp
    0x2297f29: ret
    */
    xp2::unimplemented(0x2297ee0);
}

// XP2 pending 0x2298d50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::begin() {
    /* XP2 assembly
    0x2298d50: mov    rax,QWORD PTR [rdi]
    0x2298d53: ret
    */
    xp2::unimplemented(0x2298d50);
}

// XP2 pending 0x2298d60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::end() {
    /* XP2 assembly
    0x2298d60: mov    rax,QWORD PTR [rdi+0x8]
    0x2298d64: ret
    */
    xp2::unimplemented(0x2298d60);
}

// XP2 pending 0x22a20b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::clear() {
    /* XP2 assembly
    0x22a20b0: push   r15
    0x22a20b2: push   r14
    0x22a20b4: push   rbx
    0x22a20b5: mov    r14,rdi
    0x22a20b8: mov    rbx,QWORD PTR [r14]
    0x22a20bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a20bf: cmp    rbx,r15
    0x22a20c2: je     22a20e7
    0x22a20c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a20d0: mov    rdi,QWORD PTR [rbx]
    0x22a20d3: test   rdi,rdi
    0x22a20d6: je     22a20de
    0x22a20d8: mov    rax,QWORD PTR [rdi]
    0x22a20db: call   QWORD PTR [rax+0x8]
    0x22a20de: add    rbx,0x8
    0x22a20e2: cmp    r15,rbx
    0x22a20e5: jne    22a20d0
    0x22a20e7: mov    rax,QWORD PTR [r14]
    0x22a20ea: mov    QWORD PTR [r14+0x8],rax
    0x22a20ee: pop    rbx
    0x22a20ef: pop    r14
    0x22a20f1: pop    r15
    0x22a20f3: ret
    */
    xp2::unimplemented(0x22a20b0);
}

// XP2 pending 0x22dffe0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dffe0: mov    esi,esi
    0x22dffe2: jmp    1efc930 <std::__1::vector<GameCore::Definition::Improvement_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22dffe0);
}

// XP2 pending 0x22e0000
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::size() const {
    /* XP2 assembly
    0x22e0000: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0004: sub    rax,QWORD PTR [rdi]
    0x22e0007: shr    rax,0x3
    0x22e000b: ret
    */
    xp2::unimplemented(0x22e0000);
}

// XP2 pending 0x22e0010
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::push_back(GameCore::Definition::Improvement_ValidBuildUnit * value) {
    /* XP2 assembly
    0x22e0010: push   rax
    0x22e0011: mov    QWORD PTR [rsp],rsi
    0x22e0015: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0019: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e001d: jae    22e002d
    0x22e001f: mov    rcx,QWORD PTR [rsp]
    0x22e0023: mov    QWORD PTR [rax],rcx
    0x22e0026: add    QWORD PTR [rdi+0x8],0x8
    0x22e002b: pop    rax
    0x22e002c: ret
    0x22e002d: mov    rsi,rsp
    0x22e0030: call   1e35f20 <void std::__1::vector<GameCore::Definition::Improvement_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidBuildUnit*>(GameCore::Definition::Improvement_ValidBuildUnit*&&)@plt>
    0x22e0035: pop    rax
    0x22e0036: ret
    */
    xp2::unimplemented(0x22e0010);
}

// XP2 pending 0x2246df0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246df0: xorps  xmm0,xmm0
    0x2246df3: movups XMMWORD PTR [rdi],xmm0
    0x2246df6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246dfe: ret
    */
    xp2::unimplemented(0x2246df0);
}

// XP2 pending 0x2248c30
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248c30: push   rbx
    0x2248c31: mov    rbx,rdi
    0x2248c34: call   1e8a400 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::clear()@plt>
    0x2248c39: mov    rdi,rbx
    0x2248c3c: pop    rbx
    0x2248c3d: jmp    1f793b0 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidFeature*, std::__1::allocator<GameCore::Definition::Improvement_ValidFeature*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248c30);
}

// XP2 pending 0x2298da0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::begin() {
    /* XP2 assembly
    0x2298da0: mov    rax,QWORD PTR [rdi]
    0x2298da3: ret
    */
    xp2::unimplemented(0x2298da0);
}

// XP2 pending 0x2298db0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::end() {
    /* XP2 assembly
    0x2298db0: mov    rax,QWORD PTR [rdi+0x8]
    0x2298db4: ret
    */
    xp2::unimplemented(0x2298db0);
}

// XP2 pending 0x22a2120
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::clear() {
    /* XP2 assembly
    0x22a2120: push   r15
    0x22a2122: push   r14
    0x22a2124: push   rbx
    0x22a2125: mov    r14,rdi
    0x22a2128: mov    rbx,QWORD PTR [r14]
    0x22a212b: mov    r15,QWORD PTR [r14+0x8]
    0x22a212f: cmp    rbx,r15
    0x22a2132: je     22a2157
    0x22a2134: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2140: mov    rdi,QWORD PTR [rbx]
    0x22a2143: test   rdi,rdi
    0x22a2146: je     22a214e
    0x22a2148: mov    rax,QWORD PTR [rdi]
    0x22a214b: call   QWORD PTR [rax+0x8]
    0x22a214e: add    rbx,0x8
    0x22a2152: cmp    r15,rbx
    0x22a2155: jne    22a2140
    0x22a2157: mov    rax,QWORD PTR [r14]
    0x22a215a: mov    QWORD PTR [r14+0x8],rax
    0x22a215e: pop    rbx
    0x22a215f: pop    r14
    0x22a2161: pop    r15
    0x22a2163: ret
    */
    xp2::unimplemented(0x22a2120);
}

// XP2 pending 0x22e02e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e02e0: mov    esi,esi
    0x22e02e2: jmp    1eb5a00 <std::__1::vector<GameCore::Definition::Improvement_ValidFeature*, std::__1::allocator<GameCore::Definition::Improvement_ValidFeature*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e02e0);
}

// XP2 pending 0x22e0300
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::size() const {
    /* XP2 assembly
    0x22e0300: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0304: sub    rax,QWORD PTR [rdi]
    0x22e0307: shr    rax,0x3
    0x22e030b: ret
    */
    xp2::unimplemented(0x22e0300);
}

// XP2 pending 0x22e0310
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::push_back(GameCore::Definition::Improvement_ValidFeature * value) {
    /* XP2 assembly
    0x22e0310: push   rax
    0x22e0311: mov    QWORD PTR [rsp],rsi
    0x22e0315: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0319: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e031d: jae    22e032d
    0x22e031f: mov    rcx,QWORD PTR [rsp]
    0x22e0323: mov    QWORD PTR [rax],rcx
    0x22e0326: add    QWORD PTR [rdi+0x8],0x8
    0x22e032b: pop    rax
    0x22e032c: ret
    0x22e032d: mov    rsi,rsp
    0x22e0330: call   1ef0cd0 <void std::__1::vector<GameCore::Definition::Improvement_ValidFeature*, std::__1::allocator<GameCore::Definition::Improvement_ValidFeature*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidFeature*>(GameCore::Definition::Improvement_ValidFeature*&&)@plt>
    0x22e0335: pop    rax
    0x22e0336: ret
    */
    xp2::unimplemented(0x22e0310);
}

// XP2 pending 0x2a3e4b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::begin() const {
    /* XP2 assembly
    0x2a3e4b0: mov    rax,QWORD PTR [rdi]
    0x2a3e4b3: ret
    */
    xp2::unimplemented(0x2a3e4b0);
}

// XP2 pending 0x2a3e4c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">>::end() const {
    /* XP2 assembly
    0x2a3e4c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a3e4c4: ret
    */
    xp2::unimplemented(0x2a3e4c0);
}

// XP2 pending 0x2246e00
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246e00: xorps  xmm0,xmm0
    0x2246e03: movups XMMWORD PTR [rdi],xmm0
    0x2246e06: mov    QWORD PTR [rdi+0x10],0x0
    0x2246e0e: ret
    */
    xp2::unimplemented(0x2246e00);
}

// XP2 pending 0x2248c10
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248c10: push   rbx
    0x2248c11: mov    rbx,rdi
    0x2248c14: call   1f167b0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::clear()@plt>
    0x2248c19: mov    rdi,rbx
    0x2248c1c: pop    rbx
    0x2248c1d: jmp    1f82310 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidResource*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248c10);
}

// XP2 pending 0x2298290
const GameCore::Definition::Improvement_ValidResource * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2298290: push   rbp
    0x2298291: push   r15
    0x2298293: push   r14
    0x2298295: push   rbx
    0x2298296: push   rax
    0x2298297: mov    r14d,esi
    0x229829a: mov    rbp,QWORD PTR [rdi]
    0x229829d: mov    r15,QWORD PTR [rdi+0x8]
    0x22982a1: cmp    rbp,r15
    0x22982a4: je     22982ca
    0x22982a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22982b0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22982b4: mov    rdi,rbx
    0x22982b7: call   1eabba0 <GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const@plt>
    0x22982bc: cmp    eax,r14d
    0x22982bf: je     22982cc
    0x22982c1: add    rbp,0x8
    0x22982c5: cmp    r15,rbp
    0x22982c8: jne    22982b0
    0x22982ca: xor    ebx,ebx
    0x22982cc: mov    rax,rbx
    0x22982cf: add    rsp,0x8
    0x22982d3: pop    rbx
    0x22982d4: pop    r14
    0x22982d6: pop    r15
    0x22982d8: pop    rbp
    0x22982d9: ret
    */
    xp2::unimplemented(0x2298290);
}

// XP2 pending 0x2298e60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::begin() {
    /* XP2 assembly
    0x2298e60: mov    rax,QWORD PTR [rdi]
    0x2298e63: ret
    */
    xp2::unimplemented(0x2298e60);
}

// XP2 pending 0x2298e70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::end() {
    /* XP2 assembly
    0x2298e70: mov    rax,QWORD PTR [rdi+0x8]
    0x2298e74: ret
    */
    xp2::unimplemented(0x2298e70);
}

// XP2 pending 0x22a2190
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::clear() {
    /* XP2 assembly
    0x22a2190: push   r15
    0x22a2192: push   r14
    0x22a2194: push   rbx
    0x22a2195: mov    r14,rdi
    0x22a2198: mov    rbx,QWORD PTR [r14]
    0x22a219b: mov    r15,QWORD PTR [r14+0x8]
    0x22a219f: cmp    rbx,r15
    0x22a21a2: je     22a21c7
    0x22a21a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a21b0: mov    rdi,QWORD PTR [rbx]
    0x22a21b3: test   rdi,rdi
    0x22a21b6: je     22a21be
    0x22a21b8: mov    rax,QWORD PTR [rdi]
    0x22a21bb: call   QWORD PTR [rax+0x8]
    0x22a21be: add    rbx,0x8
    0x22a21c2: cmp    r15,rbx
    0x22a21c5: jne    22a21b0
    0x22a21c7: mov    rax,QWORD PTR [r14]
    0x22a21ca: mov    QWORD PTR [r14+0x8],rax
    0x22a21ce: pop    rbx
    0x22a21cf: pop    r14
    0x22a21d1: pop    r15
    0x22a21d3: ret
    */
    xp2::unimplemented(0x22a2190);
}

// XP2 pending 0x22e05e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e05e0: mov    esi,esi
    0x22e05e2: jmp    1eb9170 <std::__1::vector<GameCore::Definition::Improvement_ValidResource*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e05e0);
}

// XP2 pending 0x22e0600
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::size() const {
    /* XP2 assembly
    0x22e0600: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0604: sub    rax,QWORD PTR [rdi]
    0x22e0607: shr    rax,0x3
    0x22e060b: ret
    */
    xp2::unimplemented(0x22e0600);
}

// XP2 pending 0x22e0610
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::push_back(GameCore::Definition::Improvement_ValidResource * value) {
    /* XP2 assembly
    0x22e0610: push   rax
    0x22e0611: mov    QWORD PTR [rsp],rsi
    0x22e0615: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0619: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e061d: jae    22e062d
    0x22e061f: mov    rcx,QWORD PTR [rsp]
    0x22e0623: mov    QWORD PTR [rax],rcx
    0x22e0626: add    QWORD PTR [rdi+0x8],0x8
    0x22e062b: pop    rax
    0x22e062c: ret
    0x22e062d: mov    rsi,rsp
    0x22e0630: call   1e5aff0 <void std::__1::vector<GameCore::Definition::Improvement_ValidResource*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidResource*>(GameCore::Definition::Improvement_ValidResource*&&)@plt>
    0x22e0635: pop    rax
    0x22e0636: ret
    */
    xp2::unimplemented(0x22e0610);
}

// XP2 pending 0x2246e10
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246e10: xorps  xmm0,xmm0
    0x2246e13: movups XMMWORD PTR [rdi],xmm0
    0x2246e16: mov    QWORD PTR [rdi+0x10],0x0
    0x2246e1e: ret
    */
    xp2::unimplemented(0x2246e10);
}

// XP2 pending 0x2248bf0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248bf0: push   rbx
    0x2248bf1: mov    rbx,rdi
    0x2248bf4: call   1ea3a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::clear()@plt>
    0x2248bf9: mov    rdi,rbx
    0x2248bfc: pop    rbx
    0x2248bfd: jmp    1f42c70 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidTerrain*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248bf0);
}

// XP2 pending 0x2298ee0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::begin() {
    /* XP2 assembly
    0x2298ee0: mov    rax,QWORD PTR [rdi]
    0x2298ee3: ret
    */
    xp2::unimplemented(0x2298ee0);
}

// XP2 pending 0x2298ef0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::end() {
    /* XP2 assembly
    0x2298ef0: mov    rax,QWORD PTR [rdi+0x8]
    0x2298ef4: ret
    */
    xp2::unimplemented(0x2298ef0);
}

// XP2 pending 0x22a2200
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::clear() {
    /* XP2 assembly
    0x22a2200: push   r15
    0x22a2202: push   r14
    0x22a2204: push   rbx
    0x22a2205: mov    r14,rdi
    0x22a2208: mov    rbx,QWORD PTR [r14]
    0x22a220b: mov    r15,QWORD PTR [r14+0x8]
    0x22a220f: cmp    rbx,r15
    0x22a2212: je     22a2237
    0x22a2214: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2220: mov    rdi,QWORD PTR [rbx]
    0x22a2223: test   rdi,rdi
    0x22a2226: je     22a222e
    0x22a2228: mov    rax,QWORD PTR [rdi]
    0x22a222b: call   QWORD PTR [rax+0x8]
    0x22a222e: add    rbx,0x8
    0x22a2232: cmp    r15,rbx
    0x22a2235: jne    22a2220
    0x22a2237: mov    rax,QWORD PTR [r14]
    0x22a223a: mov    QWORD PTR [r14+0x8],rax
    0x22a223e: pop    rbx
    0x22a223f: pop    r14
    0x22a2241: pop    r15
    0x22a2243: ret
    */
    xp2::unimplemented(0x22a2200);
}

// XP2 pending 0x22e08e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e08e0: mov    esi,esi
    0x22e08e2: jmp    1e9d0d0 <std::__1::vector<GameCore::Definition::Improvement_ValidTerrain*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e08e0);
}

// XP2 pending 0x22e0900
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::size() const {
    /* XP2 assembly
    0x22e0900: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0904: sub    rax,QWORD PTR [rdi]
    0x22e0907: shr    rax,0x3
    0x22e090b: ret
    */
    xp2::unimplemented(0x22e0900);
}

// XP2 pending 0x22e0910
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::push_back(GameCore::Definition::Improvement_ValidTerrain * value) {
    /* XP2 assembly
    0x22e0910: push   rax
    0x22e0911: mov    QWORD PTR [rsp],rsi
    0x22e0915: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0919: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e091d: jae    22e092d
    0x22e091f: mov    rcx,QWORD PTR [rsp]
    0x22e0923: mov    QWORD PTR [rax],rcx
    0x22e0926: add    QWORD PTR [rdi+0x8],0x8
    0x22e092b: pop    rax
    0x22e092c: ret
    0x22e092d: mov    rsi,rsp
    0x22e0930: call   1f5ac90 <void std::__1::vector<GameCore::Definition::Improvement_ValidTerrain*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidTerrain*>(GameCore::Definition::Improvement_ValidTerrain*&&)@plt>
    0x22e0935: pop    rax
    0x22e0936: ret
    */
    xp2::unimplemented(0x22e0910);
}

// XP2 pending 0x2322860
const GameCore::Definition::Improvement_ValidTerrain * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2322860: push   rbp
    0x2322861: push   r15
    0x2322863: push   r14
    0x2322865: push   rbx
    0x2322866: push   rax
    0x2322867: mov    r14d,esi
    0x232286a: mov    rbp,QWORD PTR [rdi]
    0x232286d: mov    r15,QWORD PTR [rdi+0x8]
    0x2322871: cmp    rbp,r15
    0x2322874: je     232289a
    0x2322876: cs nop WORD PTR [rax+rax*1+0x0]
    0x2322880: mov    rbx,QWORD PTR [rbp+0x0]
    0x2322884: mov    rdi,rbx
    0x2322887: call   1eb2970 <GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const@plt>
    0x232288c: cmp    eax,r14d
    0x232288f: je     232289c
    0x2322891: add    rbp,0x8
    0x2322895: cmp    r15,rbp
    0x2322898: jne    2322880
    0x232289a: xor    ebx,ebx
    0x232289c: mov    rax,rbx
    0x232289f: add    rsp,0x8
    0x23228a3: pop    rbx
    0x23228a4: pop    r14
    0x23228a6: pop    r15
    0x23228a8: pop    rbp
    0x23228a9: ret
    */
    xp2::unimplemented(0x2322860);
}

// XP2 pending 0x2a3e130
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::begin() const {
    /* XP2 assembly
    0x2a3e130: mov    rax,QWORD PTR [rdi]
    0x2a3e133: ret
    */
    xp2::unimplemented(0x2a3e130);
}

// XP2 pending 0x2a3e140
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::end() const {
    /* XP2 assembly
    0x2a3e140: mov    rax,QWORD PTR [rdi+0x8]
    0x2a3e144: ret
    */
    xp2::unimplemented(0x2a3e140);
}

// XP2 pending 0x2246e30
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246e30: xorps  xmm0,xmm0
    0x2246e33: movups XMMWORD PTR [rdi],xmm0
    0x2246e36: mov    QWORD PTR [rdi+0x10],0x0
    0x2246e3e: ret
    */
    xp2::unimplemented(0x2246e30);
}

// XP2 pending 0x2248bb0
DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248bb0: push   rbx
    0x2248bb1: mov    rbx,rdi
    0x2248bb4: call   1e416a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::clear()@plt>
    0x2248bb9: mov    rdi,rbx
    0x2248bbc: pop    rbx
    0x2248bbd: jmp    1e0e320 <std::__1::__vector_base<GameCore::Definition::Improvement_YieldChange*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248bb0);
}

// XP2 pending 0x2298640
const GameCore::Definition::Improvement_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2298640: push   rbp
    0x2298641: push   r15
    0x2298643: push   r14
    0x2298645: push   rbx
    0x2298646: push   rax
    0x2298647: mov    r14d,esi
    0x229864a: mov    rbp,QWORD PTR [rdi]
    0x229864d: mov    r15,QWORD PTR [rdi+0x8]
    0x2298651: cmp    rbp,r15
    0x2298654: je     229867a
    0x2298656: cs nop WORD PTR [rax+rax*1+0x0]
    0x2298660: mov    rbx,QWORD PTR [rbp+0x0]
    0x2298664: mov    rdi,rbx
    0x2298667: call   1f91930 <GameCore::Definition::Improvement_YieldChange::GetDatabaseRowId() const@plt>
    0x229866c: cmp    eax,r14d
    0x229866f: je     229867c
    0x2298671: add    rbp,0x8
    0x2298675: cmp    r15,rbp
    0x2298678: jne    2298660
    0x229867a: xor    ebx,ebx
    0x229867c: mov    rax,rbx
    0x229867f: add    rsp,0x8
    0x2298683: pop    rbx
    0x2298684: pop    r14
    0x2298686: pop    r15
    0x2298688: pop    rbp
    0x2298689: ret
    */
    xp2::unimplemented(0x2298640);
}

// XP2 pending 0x2298fd0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::begin() {
    /* XP2 assembly
    0x2298fd0: mov    rax,QWORD PTR [rdi]
    0x2298fd3: ret
    */
    xp2::unimplemented(0x2298fd0);
}

// XP2 pending 0x2298fe0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::end() {
    /* XP2 assembly
    0x2298fe0: mov    rax,QWORD PTR [rdi+0x8]
    0x2298fe4: ret
    */
    xp2::unimplemented(0x2298fe0);
}

// XP2 pending 0x22a22e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::clear() {
    /* XP2 assembly
    0x22a22e0: push   r15
    0x22a22e2: push   r14
    0x22a22e4: push   rbx
    0x22a22e5: mov    r14,rdi
    0x22a22e8: mov    rbx,QWORD PTR [r14]
    0x22a22eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a22ef: cmp    rbx,r15
    0x22a22f2: je     22a2317
    0x22a22f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2300: mov    rdi,QWORD PTR [rbx]
    0x22a2303: test   rdi,rdi
    0x22a2306: je     22a230e
    0x22a2308: mov    rax,QWORD PTR [rdi]
    0x22a230b: call   QWORD PTR [rax+0x8]
    0x22a230e: add    rbx,0x8
    0x22a2312: cmp    r15,rbx
    0x22a2315: jne    22a2300
    0x22a2317: mov    rax,QWORD PTR [r14]
    0x22a231a: mov    QWORD PTR [r14+0x8],rax
    0x22a231e: pop    rbx
    0x22a231f: pop    r14
    0x22a2321: pop    r15
    0x22a2323: ret
    */
    xp2::unimplemented(0x22a22e0);
}

// XP2 pending 0x22e1410
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e1410: mov    esi,esi
    0x22e1412: jmp    1fa8ed0 <std::__1::vector<GameCore::Definition::Improvement_YieldChange*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e1410);
}

// XP2 pending 0x22e1430
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::size() const {
    /* XP2 assembly
    0x22e1430: mov    rax,QWORD PTR [rdi+0x8]
    0x22e1434: sub    rax,QWORD PTR [rdi]
    0x22e1437: shr    rax,0x3
    0x22e143b: ret
    */
    xp2::unimplemented(0x22e1430);
}

// XP2 pending 0x22e1440
void DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::push_back(GameCore::Definition::Improvement_YieldChange * value) {
    /* XP2 assembly
    0x22e1440: push   rax
    0x22e1441: mov    QWORD PTR [rsp],rsi
    0x22e1445: mov    rax,QWORD PTR [rdi+0x8]
    0x22e1449: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e144d: jae    22e145d
    0x22e144f: mov    rcx,QWORD PTR [rsp]
    0x22e1453: mov    QWORD PTR [rax],rcx
    0x22e1456: add    QWORD PTR [rdi+0x8],0x8
    0x22e145b: pop    rax
    0x22e145c: ret
    0x22e145d: mov    rsi,rsp
    0x22e1460: call   1ec8bb0 <void std::__1::vector<GameCore::Definition::Improvement_YieldChange*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_YieldChange*>(GameCore::Definition::Improvement_YieldChange*&&)@plt>
    0x22e1465: pop    rax
    0x22e1466: ret
    */
    xp2::unimplemented(0x22e1440);
}

// XP2 pending 0x2246e50
DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246e50: xorps  xmm0,xmm0
    0x2246e53: movups XMMWORD PTR [rdi],xmm0
    0x2246e56: mov    QWORD PTR [rdi+0x10],0x0
    0x2246e5e: ret
    */
    xp2::unimplemented(0x2246e50);
}

// XP2 pending 0x2248b70
DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248b70: push   rbx
    0x2248b71: mov    rbx,rdi
    0x2248b74: call   1e657a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::clear()@plt>
    0x2248b79: mov    rdi,rbx
    0x2248b7c: pop    rbx
    0x2248b7d: jmp    1f509b0 <std::__1::__vector_base<GameCore::Definition::Kind*, std::__1::allocator<GameCore::Definition::Kind*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248b70);
}

// XP2 pending 0x22a23c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::clear() {
    /* XP2 assembly
    0x22a23c0: push   r15
    0x22a23c2: push   r14
    0x22a23c4: push   rbx
    0x22a23c5: mov    r14,rdi
    0x22a23c8: mov    rbx,QWORD PTR [r14]
    0x22a23cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a23cf: cmp    rbx,r15
    0x22a23d2: je     22a23f7
    0x22a23d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a23e0: mov    rdi,QWORD PTR [rbx]
    0x22a23e3: test   rdi,rdi
    0x22a23e6: je     22a23ee
    0x22a23e8: mov    rax,QWORD PTR [rdi]
    0x22a23eb: call   QWORD PTR [rax+0x8]
    0x22a23ee: add    rbx,0x8
    0x22a23f2: cmp    r15,rbx
    0x22a23f5: jne    22a23e0
    0x22a23f7: mov    rax,QWORD PTR [r14]
    0x22a23fa: mov    QWORD PTR [r14+0x8],rax
    0x22a23fe: pop    rbx
    0x22a23ff: pop    r14
    0x22a2401: pop    r15
    0x22a2403: ret
    */
    xp2::unimplemented(0x22a23c0);
}

// XP2 pending 0x22e1f40
void DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e1f40: mov    esi,esi
    0x22e1f42: jmp    1e2a960 <std::__1::vector<GameCore::Definition::Kind*, std::__1::allocator<GameCore::Definition::Kind*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e1f40);
}

// XP2 pending 0x22e1f60
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::size() const {
    /* XP2 assembly
    0x22e1f60: mov    rax,QWORD PTR [rdi+0x8]
    0x22e1f64: sub    rax,QWORD PTR [rdi]
    0x22e1f67: shr    rax,0x3
    0x22e1f6b: ret
    */
    xp2::unimplemented(0x22e1f60);
}

// XP2 pending 0x22e1f70
void DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::push_back(GameCore::Definition::Kind * value) {
    /* XP2 assembly
    0x22e1f70: push   rax
    0x22e1f71: mov    QWORD PTR [rsp],rsi
    0x22e1f75: mov    rax,QWORD PTR [rdi+0x8]
    0x22e1f79: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e1f7d: jae    22e1f8d
    0x22e1f7f: mov    rcx,QWORD PTR [rsp]
    0x22e1f83: mov    QWORD PTR [rax],rcx
    0x22e1f86: add    QWORD PTR [rdi+0x8],0x8
    0x22e1f8b: pop    rax
    0x22e1f8c: ret
    0x22e1f8d: mov    rsi,rsp
    0x22e1f90: call   1f8e3f0 <void std::__1::vector<GameCore::Definition::Kind*, std::__1::allocator<GameCore::Definition::Kind*> >::__emplace_back_slow_path<GameCore::Definition::Kind*>(GameCore::Definition::Kind*&&)@plt>
    0x22e1f95: pop    rax
    0x22e1f96: ret
    */
    xp2::unimplemented(0x22e1f70);
}

// XP2 pending 0x231cc60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::begin() {
    /* XP2 assembly
    0x231cc60: mov    rax,QWORD PTR [rdi]
    0x231cc63: ret
    */
    xp2::unimplemented(0x231cc60);
}

// XP2 pending 0x231cc70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">>::end() {
    /* XP2 assembly
    0x231cc70: mov    rax,QWORD PTR [rdi+0x8]
    0x231cc74: ret
    */
    xp2::unimplemented(0x231cc70);
}

// XP2 pending 0x2246e80
DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246e80: xorps  xmm0,xmm0
    0x2246e83: movups XMMWORD PTR [rdi],xmm0
    0x2246e86: mov    QWORD PTR [rdi+0x10],0x0
    0x2246e8e: ret
    */
    xp2::unimplemented(0x2246e80);
}

// XP2 pending 0x2248b10
DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248b10: push   rbx
    0x2248b11: mov    rbx,rdi
    0x2248b14: call   1f54740 <GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::clear()@plt>
    0x2248b19: mov    rdi,rbx
    0x2248b1c: pop    rbx
    0x2248b1d: jmp    1e252b0 <std::__1::__vector_base<GameCore::Definition::LeaderTrait*, std::__1::allocator<GameCore::Definition::LeaderTrait*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248b10);
}

// XP2 pending 0x22a2510
void DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::clear() {
    /* XP2 assembly
    0x22a2510: push   r15
    0x22a2512: push   r14
    0x22a2514: push   rbx
    0x22a2515: mov    r14,rdi
    0x22a2518: mov    rbx,QWORD PTR [r14]
    0x22a251b: mov    r15,QWORD PTR [r14+0x8]
    0x22a251f: cmp    rbx,r15
    0x22a2522: je     22a2547
    0x22a2524: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2530: mov    rdi,QWORD PTR [rbx]
    0x22a2533: test   rdi,rdi
    0x22a2536: je     22a253e
    0x22a2538: mov    rax,QWORD PTR [rdi]
    0x22a253b: call   QWORD PTR [rax+0x8]
    0x22a253e: add    rbx,0x8
    0x22a2542: cmp    r15,rbx
    0x22a2545: jne    22a2530
    0x22a2547: mov    rax,QWORD PTR [r14]
    0x22a254a: mov    QWORD PTR [r14+0x8],rax
    0x22a254e: pop    rbx
    0x22a254f: pop    r14
    0x22a2551: pop    r15
    0x22a2553: ret
    */
    xp2::unimplemented(0x22a2510);
}

// XP2 pending 0x22e3290
void DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e3290: mov    esi,esi
    0x22e3292: jmp    1f20300 <std::__1::vector<GameCore::Definition::LeaderTrait*, std::__1::allocator<GameCore::Definition::LeaderTrait*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e3290);
}

// XP2 pending 0x22e32b0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::size() const {
    /* XP2 assembly
    0x22e32b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e32b4: sub    rax,QWORD PTR [rdi]
    0x22e32b7: shr    rax,0x3
    0x22e32bb: ret
    */
    xp2::unimplemented(0x22e32b0);
}

// XP2 pending 0x22e32c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::push_back(GameCore::Definition::LeaderTrait * value) {
    /* XP2 assembly
    0x22e32c0: push   rax
    0x22e32c1: mov    QWORD PTR [rsp],rsi
    0x22e32c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22e32c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e32cd: jae    22e32dd
    0x22e32cf: mov    rcx,QWORD PTR [rsp]
    0x22e32d3: mov    QWORD PTR [rax],rcx
    0x22e32d6: add    QWORD PTR [rdi+0x8],0x8
    0x22e32db: pop    rax
    0x22e32dc: ret
    0x22e32dd: mov    rsi,rsp
    0x22e32e0: call   1f833e0 <void std::__1::vector<GameCore::Definition::LeaderTrait*, std::__1::allocator<GameCore::Definition::LeaderTrait*> >::__emplace_back_slow_path<GameCore::Definition::LeaderTrait*>(GameCore::Definition::LeaderTrait*&&)@plt>
    0x22e32e5: pop    rax
    0x22e32e6: ret
    */
    xp2::unimplemented(0x22e32c0);
}

// XP2 pending 0x231cd30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::begin() {
    /* XP2 assembly
    0x231cd30: mov    rax,QWORD PTR [rdi]
    0x231cd33: ret
    */
    xp2::unimplemented(0x231cd30);
}

// XP2 pending 0x231cd40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">>::end() {
    /* XP2 assembly
    0x231cd40: mov    rax,QWORD PTR [rdi+0x8]
    0x231cd44: ret
    */
    xp2::unimplemented(0x231cd40);
}

// XP2 pending 0x2246ea0
DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246ea0: xorps  xmm0,xmm0
    0x2246ea3: movups XMMWORD PTR [rdi],xmm0
    0x2246ea6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246eae: ret
    */
    xp2::unimplemented(0x2246ea0);
}

// XP2 pending 0x2248ad0
DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248ad0: push   rbx
    0x2248ad1: mov    rbx,rdi
    0x2248ad4: call   1f5cb40 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::clear()@plt>
    0x2248ad9: mov    rdi,rbx
    0x2248adc: pop    rbx
    0x2248add: jmp    1edb3b0 <std::__1::__vector_base<GameCore::Definition::MajorStartingUnit*, std::__1::allocator<GameCore::Definition::MajorStartingUnit*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248ad0);
}

// XP2 pending 0x2291300
const GameCore::Definition::MajorStartingUnit * DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2291300: push   rbp
    0x2291301: push   r15
    0x2291303: push   r14
    0x2291305: push   rbx
    0x2291306: push   rax
    0x2291307: mov    r14d,esi
    0x229130a: mov    rbp,QWORD PTR [rdi]
    0x229130d: mov    r15,QWORD PTR [rdi+0x8]
    0x2291311: cmp    rbp,r15
    0x2291314: je     229133a
    0x2291316: cs nop WORD PTR [rax+rax*1+0x0]
    0x2291320: mov    rbx,QWORD PTR [rbp+0x0]
    0x2291324: mov    rdi,rbx
    0x2291327: call   1eff2b0 <GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const@plt>
    0x229132c: cmp    eax,r14d
    0x229132f: je     229133c
    0x2291331: add    rbp,0x8
    0x2291335: cmp    r15,rbp
    0x2291338: jne    2291320
    0x229133a: xor    ebx,ebx
    0x229133c: mov    rax,rbx
    0x229133f: add    rsp,0x8
    0x2291343: pop    rbx
    0x2291344: pop    r14
    0x2291346: pop    r15
    0x2291348: pop    rbp
    0x2291349: ret
    */
    xp2::unimplemented(0x2291300);
}

// XP2 pending 0x22997e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::begin() {
    /* XP2 assembly
    0x22997e0: mov    rax,QWORD PTR [rdi]
    0x22997e3: ret
    */
    xp2::unimplemented(0x22997e0);
}

// XP2 pending 0x22997f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::end() {
    /* XP2 assembly
    0x22997f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22997f4: ret
    */
    xp2::unimplemented(0x22997f0);
}

// XP2 pending 0x22a25f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::clear() {
    /* XP2 assembly
    0x22a25f0: push   r15
    0x22a25f2: push   r14
    0x22a25f4: push   rbx
    0x22a25f5: mov    r14,rdi
    0x22a25f8: mov    rbx,QWORD PTR [r14]
    0x22a25fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a25ff: cmp    rbx,r15
    0x22a2602: je     22a2627
    0x22a2604: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2610: mov    rdi,QWORD PTR [rbx]
    0x22a2613: test   rdi,rdi
    0x22a2616: je     22a261e
    0x22a2618: mov    rax,QWORD PTR [rdi]
    0x22a261b: call   QWORD PTR [rax+0x8]
    0x22a261e: add    rbx,0x8
    0x22a2622: cmp    r15,rbx
    0x22a2625: jne    22a2610
    0x22a2627: mov    rax,QWORD PTR [r14]
    0x22a262a: mov    QWORD PTR [r14+0x8],rax
    0x22a262e: pop    rbx
    0x22a262f: pop    r14
    0x22a2631: pop    r15
    0x22a2633: ret
    */
    xp2::unimplemented(0x22a25f0);
}

// XP2 pending 0x22e3dc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e3dc0: mov    esi,esi
    0x22e3dc2: jmp    1e385f0 <std::__1::vector<GameCore::Definition::MajorStartingUnit*, std::__1::allocator<GameCore::Definition::MajorStartingUnit*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e3dc0);
}

// XP2 pending 0x22e3de0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::size() const {
    /* XP2 assembly
    0x22e3de0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e3de4: sub    rax,QWORD PTR [rdi]
    0x22e3de7: shr    rax,0x3
    0x22e3deb: ret
    */
    xp2::unimplemented(0x22e3de0);
}

// XP2 pending 0x22e3df0
void DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::push_back(GameCore::Definition::MajorStartingUnit * value) {
    /* XP2 assembly
    0x22e3df0: push   rax
    0x22e3df1: mov    QWORD PTR [rsp],rsi
    0x22e3df5: mov    rax,QWORD PTR [rdi+0x8]
    0x22e3df9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e3dfd: jae    22e3e0d
    0x22e3dff: mov    rcx,QWORD PTR [rsp]
    0x22e3e03: mov    QWORD PTR [rax],rcx
    0x22e3e06: add    QWORD PTR [rdi+0x8],0x8
    0x22e3e0b: pop    rax
    0x22e3e0c: ret
    0x22e3e0d: mov    rsi,rsp
    0x22e3e10: call   1e71590 <void std::__1::vector<GameCore::Definition::MajorStartingUnit*, std::__1::allocator<GameCore::Definition::MajorStartingUnit*> >::__emplace_back_slow_path<GameCore::Definition::MajorStartingUnit*>(GameCore::Definition::MajorStartingUnit*&&)@plt>
    0x22e3e15: pop    rax
    0x22e3e16: ret
    */
    xp2::unimplemented(0x22e3df0);
}

// XP2 pending 0x2246ec0
DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246ec0: xorps  xmm0,xmm0
    0x2246ec3: movups XMMWORD PTR [rdi],xmm0
    0x2246ec6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246ece: ret
    */
    xp2::unimplemented(0x2246ec0);
}

// XP2 pending 0x2248a90
DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248a90: push   rbx
    0x2248a91: mov    rbx,rdi
    0x2248a94: call   1e767f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::clear()@plt>
    0x2248a99: mov    rdi,rbx
    0x2248a9c: pop    rbx
    0x2248a9d: jmp    1e8a750 <std::__1::__vector_base<GameCore::Definition::Map_GreatPersonClass*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248a90);
}

// XP2 pending 0x22998c0
const GameCore::Definition::Map_GreatPersonClass * DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22998c0: push   rbp
    0x22998c1: push   r15
    0x22998c3: push   r14
    0x22998c5: push   rbx
    0x22998c6: push   rax
    0x22998c7: mov    r14d,esi
    0x22998ca: mov    rbp,QWORD PTR [rdi]
    0x22998cd: mov    r15,QWORD PTR [rdi+0x8]
    0x22998d1: cmp    rbp,r15
    0x22998d4: je     22998fa
    0x22998d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22998e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22998e4: mov    rdi,rbx
    0x22998e7: call   1f452f0 <GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const@plt>
    0x22998ec: cmp    eax,r14d
    0x22998ef: je     22998fc
    0x22998f1: add    rbp,0x8
    0x22998f5: cmp    r15,rbp
    0x22998f8: jne    22998e0
    0x22998fa: xor    ebx,ebx
    0x22998fc: mov    rax,rbx
    0x22998ff: add    rsp,0x8
    0x2299903: pop    rbx
    0x2299904: pop    r14
    0x2299906: pop    r15
    0x2299908: pop    rbp
    0x2299909: ret
    */
    xp2::unimplemented(0x22998c0);
}

// XP2 pending 0x2299c40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::begin() {
    /* XP2 assembly
    0x2299c40: mov    rax,QWORD PTR [rdi]
    0x2299c43: ret
    */
    xp2::unimplemented(0x2299c40);
}

// XP2 pending 0x2299c50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::end() {
    /* XP2 assembly
    0x2299c50: mov    rax,QWORD PTR [rdi+0x8]
    0x2299c54: ret
    */
    xp2::unimplemented(0x2299c50);
}

// XP2 pending 0x22a26d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::clear() {
    /* XP2 assembly
    0x22a26d0: push   r15
    0x22a26d2: push   r14
    0x22a26d4: push   rbx
    0x22a26d5: mov    r14,rdi
    0x22a26d8: mov    rbx,QWORD PTR [r14]
    0x22a26db: mov    r15,QWORD PTR [r14+0x8]
    0x22a26df: cmp    rbx,r15
    0x22a26e2: je     22a2707
    0x22a26e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a26f0: mov    rdi,QWORD PTR [rbx]
    0x22a26f3: test   rdi,rdi
    0x22a26f6: je     22a26fe
    0x22a26f8: mov    rax,QWORD PTR [rdi]
    0x22a26fb: call   QWORD PTR [rax+0x8]
    0x22a26fe: add    rbx,0x8
    0x22a2702: cmp    r15,rbx
    0x22a2705: jne    22a26f0
    0x22a2707: mov    rax,QWORD PTR [r14]
    0x22a270a: mov    QWORD PTR [r14+0x8],rax
    0x22a270e: pop    rbx
    0x22a270f: pop    r14
    0x22a2711: pop    r15
    0x22a2713: ret
    */
    xp2::unimplemented(0x22a26d0);
}

// XP2 pending 0x22e48f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e48f0: mov    esi,esi
    0x22e48f2: jmp    1e953a0 <std::__1::vector<GameCore::Definition::Map_GreatPersonClass*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e48f0);
}

// XP2 pending 0x22e4910
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::size() const {
    /* XP2 assembly
    0x22e4910: mov    rax,QWORD PTR [rdi+0x8]
    0x22e4914: sub    rax,QWORD PTR [rdi]
    0x22e4917: shr    rax,0x3
    0x22e491b: ret
    */
    xp2::unimplemented(0x22e4910);
}

// XP2 pending 0x22e4920
void DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::push_back(GameCore::Definition::Map_GreatPersonClass * value) {
    /* XP2 assembly
    0x22e4920: push   rax
    0x22e4921: mov    QWORD PTR [rsp],rsi
    0x22e4925: mov    rax,QWORD PTR [rdi+0x8]
    0x22e4929: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e492d: jae    22e493d
    0x22e492f: mov    rcx,QWORD PTR [rsp]
    0x22e4933: mov    QWORD PTR [rax],rcx
    0x22e4936: add    QWORD PTR [rdi+0x8],0x8
    0x22e493b: pop    rax
    0x22e493c: ret
    0x22e493d: mov    rsi,rsp
    0x22e4940: call   1f324a0 <void std::__1::vector<GameCore::Definition::Map_GreatPersonClass*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass*> >::__emplace_back_slow_path<GameCore::Definition::Map_GreatPersonClass*>(GameCore::Definition::Map_GreatPersonClass*&&)@plt>
    0x22e4945: pop    rax
    0x22e4946: ret
    */
    xp2::unimplemented(0x22e4920);
}

// XP2 pending 0x2246f20
DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246f20: xorps  xmm0,xmm0
    0x2246f23: movups XMMWORD PTR [rdi],xmm0
    0x2246f26: mov    QWORD PTR [rdi+0x10],0x0
    0x2246f2e: ret
    */
    xp2::unimplemented(0x2246f20);
}

// XP2 pending 0x22489d0
DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22489d0: push   rbx
    0x22489d1: mov    rbx,rdi
    0x22489d4: call   1ee3cb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::clear()@plt>
    0x22489d9: mov    rdi,rbx
    0x22489dc: pop    rbx
    0x22489dd: jmp    1ebf2d0 <std::__1::__vector_base<GameCore::Definition::MomentIllustration*, std::__1::allocator<GameCore::Definition::MomentIllustration*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22489d0);
}

// XP2 pending 0x22a2970
void DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::clear() {
    /* XP2 assembly
    0x22a2970: push   r15
    0x22a2972: push   r14
    0x22a2974: push   rbx
    0x22a2975: mov    r14,rdi
    0x22a2978: mov    rbx,QWORD PTR [r14]
    0x22a297b: mov    r15,QWORD PTR [r14+0x8]
    0x22a297f: cmp    rbx,r15
    0x22a2982: je     22a29a7
    0x22a2984: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2990: mov    rdi,QWORD PTR [rbx]
    0x22a2993: test   rdi,rdi
    0x22a2996: je     22a299e
    0x22a2998: mov    rax,QWORD PTR [rdi]
    0x22a299b: call   QWORD PTR [rax+0x8]
    0x22a299e: add    rbx,0x8
    0x22a29a2: cmp    r15,rbx
    0x22a29a5: jne    22a2990
    0x22a29a7: mov    rax,QWORD PTR [r14]
    0x22a29aa: mov    QWORD PTR [r14+0x8],rax
    0x22a29ae: pop    rbx
    0x22a29af: pop    r14
    0x22a29b1: pop    r15
    0x22a29b3: ret
    */
    xp2::unimplemented(0x22a2970);
}

// XP2 pending 0x22e74c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e74c0: mov    esi,esi
    0x22e74c2: jmp    1e49e20 <std::__1::vector<GameCore::Definition::MomentIllustration*, std::__1::allocator<GameCore::Definition::MomentIllustration*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e74c0);
}

// XP2 pending 0x22e74e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::size() const {
    /* XP2 assembly
    0x22e74e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e74e4: sub    rax,QWORD PTR [rdi]
    0x22e74e7: shr    rax,0x3
    0x22e74eb: ret
    */
    xp2::unimplemented(0x22e74e0);
}

// XP2 pending 0x22e74f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::push_back(GameCore::Definition::MomentIllustration * value) {
    /* XP2 assembly
    0x22e74f0: push   rax
    0x22e74f1: mov    QWORD PTR [rsp],rsi
    0x22e74f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22e74f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e74fd: jae    22e750d
    0x22e74ff: mov    rcx,QWORD PTR [rsp]
    0x22e7503: mov    QWORD PTR [rax],rcx
    0x22e7506: add    QWORD PTR [rdi+0x8],0x8
    0x22e750b: pop    rax
    0x22e750c: ret
    0x22e750d: mov    rsi,rsp
    0x22e7510: call   1e154b0 <void std::__1::vector<GameCore::Definition::MomentIllustration*, std::__1::allocator<GameCore::Definition::MomentIllustration*> >::__emplace_back_slow_path<GameCore::Definition::MomentIllustration*>(GameCore::Definition::MomentIllustration*&&)@plt>
    0x22e7515: pop    rax
    0x22e7516: ret
    */
    xp2::unimplemented(0x22e74f0);
}

// XP2 pending 0x231cfe0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::begin() {
    /* XP2 assembly
    0x231cfe0: mov    rax,QWORD PTR [rdi]
    0x231cfe3: ret
    */
    xp2::unimplemented(0x231cfe0);
}

// XP2 pending 0x231cff0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">>::end() {
    /* XP2 assembly
    0x231cff0: mov    rax,QWORD PTR [rdi+0x8]
    0x231cff4: ret
    */
    xp2::unimplemented(0x231cff0);
}

// XP2 pending 0x2246f50
DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246f50: xorps  xmm0,xmm0
    0x2246f53: movups XMMWORD PTR [rdi],xmm0
    0x2246f56: mov    QWORD PTR [rdi+0x10],0x0
    0x2246f5e: ret
    */
    xp2::unimplemented(0x2246f50);
}

// XP2 pending 0x2248970
DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248970: push   rbx
    0x2248971: mov    rbx,rdi
    0x2248974: call   1f0fb90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::clear()@plt>
    0x2248979: mov    rdi,rbx
    0x224897c: pop    rbx
    0x224897d: jmp    1e232f0 <std::__1::__vector_base<GameCore::Definition::MutuallyExclusiveBuilding*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248970);
}

// XP2 pending 0x2285440
const GameCore::Definition::MutuallyExclusiveBuilding * DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2285440: push   rbp
    0x2285441: push   r15
    0x2285443: push   r14
    0x2285445: push   rbx
    0x2285446: push   rax
    0x2285447: mov    r14d,esi
    0x228544a: mov    rbp,QWORD PTR [rdi]
    0x228544d: mov    r15,QWORD PTR [rdi+0x8]
    0x2285451: cmp    rbp,r15
    0x2285454: je     228547a
    0x2285456: cs nop WORD PTR [rax+rax*1+0x0]
    0x2285460: mov    rbx,QWORD PTR [rbp+0x0]
    0x2285464: mov    rdi,rbx
    0x2285467: call   1ec72e0 <GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const@plt>
    0x228546c: cmp    eax,r14d
    0x228546f: je     228547c
    0x2285471: add    rbp,0x8
    0x2285475: cmp    r15,rbp
    0x2285478: jne    2285460
    0x228547a: xor    ebx,ebx
    0x228547c: mov    rax,rbx
    0x228547f: add    rsp,0x8
    0x2285483: pop    rbx
    0x2285484: pop    r14
    0x2285486: pop    r15
    0x2285488: pop    rbp
    0x2285489: ret
    */
    xp2::unimplemented(0x2285440);
}

// XP2 pending 0x2299e00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::begin() {
    /* XP2 assembly
    0x2299e00: mov    rax,QWORD PTR [rdi]
    0x2299e03: ret
    */
    xp2::unimplemented(0x2299e00);
}

// XP2 pending 0x2299e10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::end() {
    /* XP2 assembly
    0x2299e10: mov    rax,QWORD PTR [rdi+0x8]
    0x2299e14: ret
    */
    xp2::unimplemented(0x2299e10);
}

// XP2 pending 0x22a2ac0
void DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::clear() {
    /* XP2 assembly
    0x22a2ac0: push   r15
    0x22a2ac2: push   r14
    0x22a2ac4: push   rbx
    0x22a2ac5: mov    r14,rdi
    0x22a2ac8: mov    rbx,QWORD PTR [r14]
    0x22a2acb: mov    r15,QWORD PTR [r14+0x8]
    0x22a2acf: cmp    rbx,r15
    0x22a2ad2: je     22a2af7
    0x22a2ad4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2ae0: mov    rdi,QWORD PTR [rbx]
    0x22a2ae3: test   rdi,rdi
    0x22a2ae6: je     22a2aee
    0x22a2ae8: mov    rax,QWORD PTR [rdi]
    0x22a2aeb: call   QWORD PTR [rax+0x8]
    0x22a2aee: add    rbx,0x8
    0x22a2af2: cmp    r15,rbx
    0x22a2af5: jne    22a2ae0
    0x22a2af7: mov    rax,QWORD PTR [r14]
    0x22a2afa: mov    QWORD PTR [r14+0x8],rax
    0x22a2afe: pop    rbx
    0x22a2aff: pop    r14
    0x22a2b01: pop    r15
    0x22a2b03: ret
    */
    xp2::unimplemented(0x22a2ac0);
}

// XP2 pending 0x22e8820
void DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e8820: mov    esi,esi
    0x22e8822: jmp    1f49580 <std::__1::vector<GameCore::Definition::MutuallyExclusiveBuilding*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e8820);
}

// XP2 pending 0x22e8840
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::size() const {
    /* XP2 assembly
    0x22e8840: mov    rax,QWORD PTR [rdi+0x8]
    0x22e8844: sub    rax,QWORD PTR [rdi]
    0x22e8847: shr    rax,0x3
    0x22e884b: ret
    */
    xp2::unimplemented(0x22e8840);
}

// XP2 pending 0x22e8850
void DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::push_back(GameCore::Definition::MutuallyExclusiveBuilding * value) {
    /* XP2 assembly
    0x22e8850: push   rax
    0x22e8851: mov    QWORD PTR [rsp],rsi
    0x22e8855: mov    rax,QWORD PTR [rdi+0x8]
    0x22e8859: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e885d: jae    22e886d
    0x22e885f: mov    rcx,QWORD PTR [rsp]
    0x22e8863: mov    QWORD PTR [rax],rcx
    0x22e8866: add    QWORD PTR [rdi+0x8],0x8
    0x22e886b: pop    rax
    0x22e886c: ret
    0x22e886d: mov    rsi,rsp
    0x22e8870: call   1f1f300 <void std::__1::vector<GameCore::Definition::MutuallyExclusiveBuilding*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding*> >::__emplace_back_slow_path<GameCore::Definition::MutuallyExclusiveBuilding*>(GameCore::Definition::MutuallyExclusiveBuilding*&&)@plt>
    0x22e8875: pop    rax
    0x22e8876: ret
    */
    xp2::unimplemented(0x22e8850);
}

// XP2 pending 0x2246f60
DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246f60: xorps  xmm0,xmm0
    0x2246f63: movups XMMWORD PTR [rdi],xmm0
    0x2246f66: mov    QWORD PTR [rdi+0x10],0x0
    0x2246f6e: ret
    */
    xp2::unimplemented(0x2246f60);
}

// XP2 pending 0x2248950
DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248950: push   rbx
    0x2248951: mov    rbx,rdi
    0x2248954: call   1f7a3d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::clear()@plt>
    0x2248959: mov    rdi,rbx
    0x224895c: pop    rbx
    0x224895d: jmp    1f338c0 <std::__1::__vector_base<GameCore::Definition::MutuallyExclusiveDistrict*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248950);
}

// XP2 pending 0x228eab0
const GameCore::Definition::MutuallyExclusiveDistrict * DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228eab0: push   rbp
    0x228eab1: push   r15
    0x228eab3: push   r14
    0x228eab5: push   rbx
    0x228eab6: push   rax
    0x228eab7: mov    r14d,esi
    0x228eaba: mov    rbp,QWORD PTR [rdi]
    0x228eabd: mov    r15,QWORD PTR [rdi+0x8]
    0x228eac1: cmp    rbp,r15
    0x228eac4: je     228eaea
    0x228eac6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228ead0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228ead4: mov    rdi,rbx
    0x228ead7: call   1eafab0 <GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const@plt>
    0x228eadc: cmp    eax,r14d
    0x228eadf: je     228eaec
    0x228eae1: add    rbp,0x8
    0x228eae5: cmp    r15,rbp
    0x228eae8: jne    228ead0
    0x228eaea: xor    ebx,ebx
    0x228eaec: mov    rax,rbx
    0x228eaef: add    rsp,0x8
    0x228eaf3: pop    rbx
    0x228eaf4: pop    r14
    0x228eaf6: pop    r15
    0x228eaf8: pop    rbp
    0x228eaf9: ret
    */
    xp2::unimplemented(0x228eab0);
}

// XP2 pending 0x2299e80
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::begin() {
    /* XP2 assembly
    0x2299e80: mov    rax,QWORD PTR [rdi]
    0x2299e83: ret
    */
    xp2::unimplemented(0x2299e80);
}

// XP2 pending 0x2299e90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::end() {
    /* XP2 assembly
    0x2299e90: mov    rax,QWORD PTR [rdi+0x8]
    0x2299e94: ret
    */
    xp2::unimplemented(0x2299e90);
}

// XP2 pending 0x22a2b30
void DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::clear() {
    /* XP2 assembly
    0x22a2b30: push   r15
    0x22a2b32: push   r14
    0x22a2b34: push   rbx
    0x22a2b35: mov    r14,rdi
    0x22a2b38: mov    rbx,QWORD PTR [r14]
    0x22a2b3b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2b3f: cmp    rbx,r15
    0x22a2b42: je     22a2b67
    0x22a2b44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2b50: mov    rdi,QWORD PTR [rbx]
    0x22a2b53: test   rdi,rdi
    0x22a2b56: je     22a2b5e
    0x22a2b58: mov    rax,QWORD PTR [rdi]
    0x22a2b5b: call   QWORD PTR [rax+0x8]
    0x22a2b5e: add    rbx,0x8
    0x22a2b62: cmp    r15,rbx
    0x22a2b65: jne    22a2b50
    0x22a2b67: mov    rax,QWORD PTR [r14]
    0x22a2b6a: mov    QWORD PTR [r14+0x8],rax
    0x22a2b6e: pop    rbx
    0x22a2b6f: pop    r14
    0x22a2b71: pop    r15
    0x22a2b73: ret
    */
    xp2::unimplemented(0x22a2b30);
}

// XP2 pending 0x22e8b20
void DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e8b20: mov    esi,esi
    0x22e8b22: jmp    1e3ad40 <std::__1::vector<GameCore::Definition::MutuallyExclusiveDistrict*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e8b20);
}

// XP2 pending 0x22e8b40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::size() const {
    /* XP2 assembly
    0x22e8b40: mov    rax,QWORD PTR [rdi+0x8]
    0x22e8b44: sub    rax,QWORD PTR [rdi]
    0x22e8b47: shr    rax,0x3
    0x22e8b4b: ret
    */
    xp2::unimplemented(0x22e8b40);
}

// XP2 pending 0x22e8b50
void DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::push_back(GameCore::Definition::MutuallyExclusiveDistrict * value) {
    /* XP2 assembly
    0x22e8b50: push   rax
    0x22e8b51: mov    QWORD PTR [rsp],rsi
    0x22e8b55: mov    rax,QWORD PTR [rdi+0x8]
    0x22e8b59: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e8b5d: jae    22e8b6d
    0x22e8b5f: mov    rcx,QWORD PTR [rsp]
    0x22e8b63: mov    QWORD PTR [rax],rcx
    0x22e8b66: add    QWORD PTR [rdi+0x8],0x8
    0x22e8b6b: pop    rax
    0x22e8b6c: ret
    0x22e8b6d: mov    rsi,rsp
    0x22e8b70: call   1e63570 <void std::__1::vector<GameCore::Definition::MutuallyExclusiveDistrict*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict*> >::__emplace_back_slow_path<GameCore::Definition::MutuallyExclusiveDistrict*>(GameCore::Definition::MutuallyExclusiveDistrict*&&)@plt>
    0x22e8b75: pop    rax
    0x22e8b76: ret
    */
    xp2::unimplemented(0x22e8b50);
}

// XP2 pending 0x2246f80
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246f80: xorps  xmm0,xmm0
    0x2246f83: movups XMMWORD PTR [rdi],xmm0
    0x2246f86: mov    QWORD PTR [rdi+0x10],0x0
    0x2246f8e: ret
    */
    xp2::unimplemented(0x2246f80);
}

// XP2 pending 0x2248910
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248910: push   rbx
    0x2248911: mov    rbx,rdi
    0x2248914: call   1f8c380 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::clear()@plt>
    0x2248919: mov    rdi,rbx
    0x224891c: pop    rbx
    0x224891d: jmp    1f06860 <std::__1::__vector_base<GameCore::Definition::NamedDesertCivilization*, std::__1::allocator<GameCore::Definition::NamedDesertCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248910);
}

// XP2 pending 0x2299f60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::begin() {
    /* XP2 assembly
    0x2299f60: mov    rax,QWORD PTR [rdi]
    0x2299f63: ret
    */
    xp2::unimplemented(0x2299f60);
}

// XP2 pending 0x2299f70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::end() {
    /* XP2 assembly
    0x2299f70: mov    rax,QWORD PTR [rdi+0x8]
    0x2299f74: ret
    */
    xp2::unimplemented(0x2299f70);
}

// XP2 pending 0x22a2c10
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::clear() {
    /* XP2 assembly
    0x22a2c10: push   r15
    0x22a2c12: push   r14
    0x22a2c14: push   rbx
    0x22a2c15: mov    r14,rdi
    0x22a2c18: mov    rbx,QWORD PTR [r14]
    0x22a2c1b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2c1f: cmp    rbx,r15
    0x22a2c22: je     22a2c47
    0x22a2c24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2c30: mov    rdi,QWORD PTR [rbx]
    0x22a2c33: test   rdi,rdi
    0x22a2c36: je     22a2c3e
    0x22a2c38: mov    rax,QWORD PTR [rdi]
    0x22a2c3b: call   QWORD PTR [rax+0x8]
    0x22a2c3e: add    rbx,0x8
    0x22a2c42: cmp    r15,rbx
    0x22a2c45: jne    22a2c30
    0x22a2c47: mov    rax,QWORD PTR [r14]
    0x22a2c4a: mov    QWORD PTR [r14+0x8],rax
    0x22a2c4e: pop    rbx
    0x22a2c4f: pop    r14
    0x22a2c51: pop    r15
    0x22a2c53: ret
    */
    xp2::unimplemented(0x22a2c10);
}

// XP2 pending 0x22e9650
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e9650: mov    esi,esi
    0x22e9652: jmp    1e42d90 <std::__1::vector<GameCore::Definition::NamedDesertCivilization*, std::__1::allocator<GameCore::Definition::NamedDesertCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22e9650);
}

// XP2 pending 0x22e9670
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::size() const {
    /* XP2 assembly
    0x22e9670: mov    rax,QWORD PTR [rdi+0x8]
    0x22e9674: sub    rax,QWORD PTR [rdi]
    0x22e9677: shr    rax,0x3
    0x22e967b: ret
    */
    xp2::unimplemented(0x22e9670);
}

// XP2 pending 0x22e9680
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::push_back(GameCore::Definition::NamedDesertCivilization * value) {
    /* XP2 assembly
    0x22e9680: push   rax
    0x22e9681: mov    QWORD PTR [rsp],rsi
    0x22e9685: mov    rax,QWORD PTR [rdi+0x8]
    0x22e9689: cmp    rax,QWORD PTR [rdi+0x10]
    0x22e968d: jae    22e969d
    0x22e968f: mov    rcx,QWORD PTR [rsp]
    0x22e9693: mov    QWORD PTR [rax],rcx
    0x22e9696: add    QWORD PTR [rdi+0x8],0x8
    0x22e969b: pop    rax
    0x22e969c: ret
    0x22e969d: mov    rsi,rsp
    0x22e96a0: call   1ea6170 <void std::__1::vector<GameCore::Definition::NamedDesertCivilization*, std::__1::allocator<GameCore::Definition::NamedDesertCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedDesertCivilization*>(GameCore::Definition::NamedDesertCivilization*&&)@plt>
    0x22e96a5: pop    rax
    0x22e96a6: ret
    */
    xp2::unimplemented(0x22e9680);
}

// XP2 pending 0x2df2a50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::begin() const {
    /* XP2 assembly
    0x2df2a50: mov    rax,QWORD PTR [rdi]
    0x2df2a53: ret
    */
    xp2::unimplemented(0x2df2a50);
}

// XP2 pending 0x2df2a60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">>::end() const {
    /* XP2 assembly
    0x2df2a60: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2a64: ret
    */
    xp2::unimplemented(0x2df2a60);
}

// XP2 pending 0x2246fa0
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246fa0: xorps  xmm0,xmm0
    0x2246fa3: movups XMMWORD PTR [rdi],xmm0
    0x2246fa6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246fae: ret
    */
    xp2::unimplemented(0x2246fa0);
}

// XP2 pending 0x22488d0
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22488d0: push   rbx
    0x22488d1: mov    rbx,rdi
    0x22488d4: call   1e568d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::clear()@plt>
    0x22488d9: mov    rdi,rbx
    0x22488dc: pop    rbx
    0x22488dd: jmp    1ed7da0 <std::__1::__vector_base<GameCore::Definition::NamedLakeCivilization*, std::__1::allocator<GameCore::Definition::NamedLakeCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22488d0);
}

// XP2 pending 0x229a070
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::begin() {
    /* XP2 assembly
    0x229a070: mov    rax,QWORD PTR [rdi]
    0x229a073: ret
    */
    xp2::unimplemented(0x229a070);
}

// XP2 pending 0x229a080
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::end() {
    /* XP2 assembly
    0x229a080: mov    rax,QWORD PTR [rdi+0x8]
    0x229a084: ret
    */
    xp2::unimplemented(0x229a080);
}

// XP2 pending 0x22a2cf0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::clear() {
    /* XP2 assembly
    0x22a2cf0: push   r15
    0x22a2cf2: push   r14
    0x22a2cf4: push   rbx
    0x22a2cf5: mov    r14,rdi
    0x22a2cf8: mov    rbx,QWORD PTR [r14]
    0x22a2cfb: mov    r15,QWORD PTR [r14+0x8]
    0x22a2cff: cmp    rbx,r15
    0x22a2d02: je     22a2d27
    0x22a2d04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2d10: mov    rdi,QWORD PTR [rbx]
    0x22a2d13: test   rdi,rdi
    0x22a2d16: je     22a2d1e
    0x22a2d18: mov    rax,QWORD PTR [rdi]
    0x22a2d1b: call   QWORD PTR [rax+0x8]
    0x22a2d1e: add    rbx,0x8
    0x22a2d22: cmp    r15,rbx
    0x22a2d25: jne    22a2d10
    0x22a2d27: mov    rax,QWORD PTR [r14]
    0x22a2d2a: mov    QWORD PTR [r14+0x8],rax
    0x22a2d2e: pop    rbx
    0x22a2d2f: pop    r14
    0x22a2d31: pop    r15
    0x22a2d33: ret
    */
    xp2::unimplemented(0x22a2cf0);
}

// XP2 pending 0x22ea180
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ea180: mov    esi,esi
    0x22ea182: jmp    1f9ca80 <std::__1::vector<GameCore::Definition::NamedLakeCivilization*, std::__1::allocator<GameCore::Definition::NamedLakeCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ea180);
}

// XP2 pending 0x22ea1a0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::size() const {
    /* XP2 assembly
    0x22ea1a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ea1a4: sub    rax,QWORD PTR [rdi]
    0x22ea1a7: shr    rax,0x3
    0x22ea1ab: ret
    */
    xp2::unimplemented(0x22ea1a0);
}

// XP2 pending 0x22ea1b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::push_back(GameCore::Definition::NamedLakeCivilization * value) {
    /* XP2 assembly
    0x22ea1b0: push   rax
    0x22ea1b1: mov    QWORD PTR [rsp],rsi
    0x22ea1b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22ea1b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ea1bd: jae    22ea1cd
    0x22ea1bf: mov    rcx,QWORD PTR [rsp]
    0x22ea1c3: mov    QWORD PTR [rax],rcx
    0x22ea1c6: add    QWORD PTR [rdi+0x8],0x8
    0x22ea1cb: pop    rax
    0x22ea1cc: ret
    0x22ea1cd: mov    rsi,rsp
    0x22ea1d0: call   1f71a30 <void std::__1::vector<GameCore::Definition::NamedLakeCivilization*, std::__1::allocator<GameCore::Definition::NamedLakeCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedLakeCivilization*>(GameCore::Definition::NamedLakeCivilization*&&)@plt>
    0x22ea1d5: pop    rax
    0x22ea1d6: ret
    */
    xp2::unimplemented(0x22ea1b0);
}

// XP2 pending 0x2df2cb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::begin() const {
    /* XP2 assembly
    0x2df2cb0: mov    rax,QWORD PTR [rdi]
    0x2df2cb3: ret
    */
    xp2::unimplemented(0x2df2cb0);
}

// XP2 pending 0x2df2cc0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">>::end() const {
    /* XP2 assembly
    0x2df2cc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2cc4: ret
    */
    xp2::unimplemented(0x2df2cc0);
}

// XP2 pending 0x2246fc0
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246fc0: xorps  xmm0,xmm0
    0x2246fc3: movups XMMWORD PTR [rdi],xmm0
    0x2246fc6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246fce: ret
    */
    xp2::unimplemented(0x2246fc0);
}

// XP2 pending 0x2248890
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248890: push   rbx
    0x2248891: mov    rbx,rdi
    0x2248894: call   1eabb00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::clear()@plt>
    0x2248899: mov    rdi,rbx
    0x224889c: pop    rbx
    0x224889d: jmp    1f3b360 <std::__1::__vector_base<GameCore::Definition::NamedMountainCivilization*, std::__1::allocator<GameCore::Definition::NamedMountainCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248890);
}

// XP2 pending 0x229a180
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::begin() {
    /* XP2 assembly
    0x229a180: mov    rax,QWORD PTR [rdi]
    0x229a183: ret
    */
    xp2::unimplemented(0x229a180);
}

// XP2 pending 0x229a190
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::end() {
    /* XP2 assembly
    0x229a190: mov    rax,QWORD PTR [rdi+0x8]
    0x229a194: ret
    */
    xp2::unimplemented(0x229a190);
}

// XP2 pending 0x22a2dd0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::clear() {
    /* XP2 assembly
    0x22a2dd0: push   r15
    0x22a2dd2: push   r14
    0x22a2dd4: push   rbx
    0x22a2dd5: mov    r14,rdi
    0x22a2dd8: mov    rbx,QWORD PTR [r14]
    0x22a2ddb: mov    r15,QWORD PTR [r14+0x8]
    0x22a2ddf: cmp    rbx,r15
    0x22a2de2: je     22a2e07
    0x22a2de4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2df0: mov    rdi,QWORD PTR [rbx]
    0x22a2df3: test   rdi,rdi
    0x22a2df6: je     22a2dfe
    0x22a2df8: mov    rax,QWORD PTR [rdi]
    0x22a2dfb: call   QWORD PTR [rax+0x8]
    0x22a2dfe: add    rbx,0x8
    0x22a2e02: cmp    r15,rbx
    0x22a2e05: jne    22a2df0
    0x22a2e07: mov    rax,QWORD PTR [r14]
    0x22a2e0a: mov    QWORD PTR [r14+0x8],rax
    0x22a2e0e: pop    rbx
    0x22a2e0f: pop    r14
    0x22a2e11: pop    r15
    0x22a2e13: ret
    */
    xp2::unimplemented(0x22a2dd0);
}

// XP2 pending 0x22eacb0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22eacb0: mov    esi,esi
    0x22eacb2: jmp    1fa98f0 <std::__1::vector<GameCore::Definition::NamedMountainCivilization*, std::__1::allocator<GameCore::Definition::NamedMountainCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22eacb0);
}

// XP2 pending 0x22eacd0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::size() const {
    /* XP2 assembly
    0x22eacd0: mov    rax,QWORD PTR [rdi+0x8]
    0x22eacd4: sub    rax,QWORD PTR [rdi]
    0x22eacd7: shr    rax,0x3
    0x22eacdb: ret
    */
    xp2::unimplemented(0x22eacd0);
}

// XP2 pending 0x22eace0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::push_back(GameCore::Definition::NamedMountainCivilization * value) {
    /* XP2 assembly
    0x22eace0: push   rax
    0x22eace1: mov    QWORD PTR [rsp],rsi
    0x22eace5: mov    rax,QWORD PTR [rdi+0x8]
    0x22eace9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22eaced: jae    22eacfd
    0x22eacef: mov    rcx,QWORD PTR [rsp]
    0x22eacf3: mov    QWORD PTR [rax],rcx
    0x22eacf6: add    QWORD PTR [rdi+0x8],0x8
    0x22eacfb: pop    rax
    0x22eacfc: ret
    0x22eacfd: mov    rsi,rsp
    0x22ead00: call   1f7aee0 <void std::__1::vector<GameCore::Definition::NamedMountainCivilization*, std::__1::allocator<GameCore::Definition::NamedMountainCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedMountainCivilization*>(GameCore::Definition::NamedMountainCivilization*&&)@plt>
    0x22ead05: pop    rax
    0x22ead06: ret
    */
    xp2::unimplemented(0x22eace0);
}

// XP2 pending 0x2df2b80
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::begin() const {
    /* XP2 assembly
    0x2df2b80: mov    rax,QWORD PTR [rdi]
    0x2df2b83: ret
    */
    xp2::unimplemented(0x2df2b80);
}

// XP2 pending 0x2df2b90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">>::end() const {
    /* XP2 assembly
    0x2df2b90: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2b94: ret
    */
    xp2::unimplemented(0x2df2b90);
}

// XP2 pending 0x2246fe0
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2246fe0: xorps  xmm0,xmm0
    0x2246fe3: movups XMMWORD PTR [rdi],xmm0
    0x2246fe6: mov    QWORD PTR [rdi+0x10],0x0
    0x2246fee: ret
    */
    xp2::unimplemented(0x2246fe0);
}

// XP2 pending 0x2248850
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248850: push   rbx
    0x2248851: mov    rbx,rdi
    0x2248854: call   1e3cf80 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::clear()@plt>
    0x2248859: mov    rdi,rbx
    0x224885c: pop    rbx
    0x224885d: jmp    1e35770 <std::__1::__vector_base<GameCore::Definition::NamedOceanCivilization*, std::__1::allocator<GameCore::Definition::NamedOceanCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248850);
}

// XP2 pending 0x229a290
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::begin() {
    /* XP2 assembly
    0x229a290: mov    rax,QWORD PTR [rdi]
    0x229a293: ret
    */
    xp2::unimplemented(0x229a290);
}

// XP2 pending 0x229a2a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::end() {
    /* XP2 assembly
    0x229a2a0: mov    rax,QWORD PTR [rdi+0x8]
    0x229a2a4: ret
    */
    xp2::unimplemented(0x229a2a0);
}

// XP2 pending 0x22a2eb0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::clear() {
    /* XP2 assembly
    0x22a2eb0: push   r15
    0x22a2eb2: push   r14
    0x22a2eb4: push   rbx
    0x22a2eb5: mov    r14,rdi
    0x22a2eb8: mov    rbx,QWORD PTR [r14]
    0x22a2ebb: mov    r15,QWORD PTR [r14+0x8]
    0x22a2ebf: cmp    rbx,r15
    0x22a2ec2: je     22a2ee7
    0x22a2ec4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2ed0: mov    rdi,QWORD PTR [rbx]
    0x22a2ed3: test   rdi,rdi
    0x22a2ed6: je     22a2ede
    0x22a2ed8: mov    rax,QWORD PTR [rdi]
    0x22a2edb: call   QWORD PTR [rax+0x8]
    0x22a2ede: add    rbx,0x8
    0x22a2ee2: cmp    r15,rbx
    0x22a2ee5: jne    22a2ed0
    0x22a2ee7: mov    rax,QWORD PTR [r14]
    0x22a2eea: mov    QWORD PTR [r14+0x8],rax
    0x22a2eee: pop    rbx
    0x22a2eef: pop    r14
    0x22a2ef1: pop    r15
    0x22a2ef3: ret
    */
    xp2::unimplemented(0x22a2eb0);
}

// XP2 pending 0x22eb7e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22eb7e0: mov    esi,esi
    0x22eb7e2: jmp    1fa4bc0 <std::__1::vector<GameCore::Definition::NamedOceanCivilization*, std::__1::allocator<GameCore::Definition::NamedOceanCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22eb7e0);
}

// XP2 pending 0x22eb800
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::size() const {
    /* XP2 assembly
    0x22eb800: mov    rax,QWORD PTR [rdi+0x8]
    0x22eb804: sub    rax,QWORD PTR [rdi]
    0x22eb807: shr    rax,0x3
    0x22eb80b: ret
    */
    xp2::unimplemented(0x22eb800);
}

// XP2 pending 0x22eb810
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::push_back(GameCore::Definition::NamedOceanCivilization * value) {
    /* XP2 assembly
    0x22eb810: push   rax
    0x22eb811: mov    QWORD PTR [rsp],rsi
    0x22eb815: mov    rax,QWORD PTR [rdi+0x8]
    0x22eb819: cmp    rax,QWORD PTR [rdi+0x10]
    0x22eb81d: jae    22eb82d
    0x22eb81f: mov    rcx,QWORD PTR [rsp]
    0x22eb823: mov    QWORD PTR [rax],rcx
    0x22eb826: add    QWORD PTR [rdi+0x8],0x8
    0x22eb82b: pop    rax
    0x22eb82c: ret
    0x22eb82d: mov    rsi,rsp
    0x22eb830: call   1f815b0 <void std::__1::vector<GameCore::Definition::NamedOceanCivilization*, std::__1::allocator<GameCore::Definition::NamedOceanCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedOceanCivilization*>(GameCore::Definition::NamedOceanCivilization*&&)@plt>
    0x22eb835: pop    rax
    0x22eb836: ret
    */
    xp2::unimplemented(0x22eb810);
}

// XP2 pending 0x2df2df0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::begin() const {
    /* XP2 assembly
    0x2df2df0: mov    rax,QWORD PTR [rdi]
    0x2df2df3: ret
    */
    xp2::unimplemented(0x2df2df0);
}

// XP2 pending 0x2df2e00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">>::end() const {
    /* XP2 assembly
    0x2df2e00: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2e04: ret
    */
    xp2::unimplemented(0x2df2e00);
}

// XP2 pending 0x2247000
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247000: xorps  xmm0,xmm0
    0x2247003: movups XMMWORD PTR [rdi],xmm0
    0x2247006: mov    QWORD PTR [rdi+0x10],0x0
    0x224700e: ret
    */
    xp2::unimplemented(0x2247000);
}

// XP2 pending 0x2248810
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248810: push   rbx
    0x2248811: mov    rbx,rdi
    0x2248814: call   1e61350 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::clear()@plt>
    0x2248819: mov    rdi,rbx
    0x224881c: pop    rbx
    0x224881d: jmp    1f626f0 <std::__1::__vector_base<GameCore::Definition::NamedRiverCivilization*, std::__1::allocator<GameCore::Definition::NamedRiverCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248810);
}

// XP2 pending 0x229a3a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::begin() {
    /* XP2 assembly
    0x229a3a0: mov    rax,QWORD PTR [rdi]
    0x229a3a3: ret
    */
    xp2::unimplemented(0x229a3a0);
}

// XP2 pending 0x229a3b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::end() {
    /* XP2 assembly
    0x229a3b0: mov    rax,QWORD PTR [rdi+0x8]
    0x229a3b4: ret
    */
    xp2::unimplemented(0x229a3b0);
}

// XP2 pending 0x22a2f90
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::clear() {
    /* XP2 assembly
    0x22a2f90: push   r15
    0x22a2f92: push   r14
    0x22a2f94: push   rbx
    0x22a2f95: mov    r14,rdi
    0x22a2f98: mov    rbx,QWORD PTR [r14]
    0x22a2f9b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2f9f: cmp    rbx,r15
    0x22a2fa2: je     22a2fc7
    0x22a2fa4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2fb0: mov    rdi,QWORD PTR [rbx]
    0x22a2fb3: test   rdi,rdi
    0x22a2fb6: je     22a2fbe
    0x22a2fb8: mov    rax,QWORD PTR [rdi]
    0x22a2fbb: call   QWORD PTR [rax+0x8]
    0x22a2fbe: add    rbx,0x8
    0x22a2fc2: cmp    r15,rbx
    0x22a2fc5: jne    22a2fb0
    0x22a2fc7: mov    rax,QWORD PTR [r14]
    0x22a2fca: mov    QWORD PTR [r14+0x8],rax
    0x22a2fce: pop    rbx
    0x22a2fcf: pop    r14
    0x22a2fd1: pop    r15
    0x22a2fd3: ret
    */
    xp2::unimplemented(0x22a2f90);
}

// XP2 pending 0x22ec310
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ec310: mov    esi,esi
    0x22ec312: jmp    1e32340 <std::__1::vector<GameCore::Definition::NamedRiverCivilization*, std::__1::allocator<GameCore::Definition::NamedRiverCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ec310);
}

// XP2 pending 0x22ec330
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::size() const {
    /* XP2 assembly
    0x22ec330: mov    rax,QWORD PTR [rdi+0x8]
    0x22ec334: sub    rax,QWORD PTR [rdi]
    0x22ec337: shr    rax,0x3
    0x22ec33b: ret
    */
    xp2::unimplemented(0x22ec330);
}

// XP2 pending 0x22ec340
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::push_back(GameCore::Definition::NamedRiverCivilization * value) {
    /* XP2 assembly
    0x22ec340: push   rax
    0x22ec341: mov    QWORD PTR [rsp],rsi
    0x22ec345: mov    rax,QWORD PTR [rdi+0x8]
    0x22ec349: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ec34d: jae    22ec35d
    0x22ec34f: mov    rcx,QWORD PTR [rsp]
    0x22ec353: mov    QWORD PTR [rax],rcx
    0x22ec356: add    QWORD PTR [rdi+0x8],0x8
    0x22ec35b: pop    rax
    0x22ec35c: ret
    0x22ec35d: mov    rsi,rsp
    0x22ec360: call   1f965e0 <void std::__1::vector<GameCore::Definition::NamedRiverCivilization*, std::__1::allocator<GameCore::Definition::NamedRiverCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedRiverCivilization*>(GameCore::Definition::NamedRiverCivilization*&&)@plt>
    0x22ec365: pop    rax
    0x22ec366: ret
    */
    xp2::unimplemented(0x22ec340);
}

// XP2 pending 0x2dea220
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::begin() const {
    /* XP2 assembly
    0x2dea220: mov    rax,QWORD PTR [rdi]
    0x2dea223: ret
    */
    xp2::unimplemented(0x2dea220);
}

// XP2 pending 0x2dea230
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">>::end() const {
    /* XP2 assembly
    0x2dea230: mov    rax,QWORD PTR [rdi+0x8]
    0x2dea234: ret
    */
    xp2::unimplemented(0x2dea230);
}

// XP2 pending 0x2247020
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247020: xorps  xmm0,xmm0
    0x2247023: movups XMMWORD PTR [rdi],xmm0
    0x2247026: mov    QWORD PTR [rdi+0x10],0x0
    0x224702e: ret
    */
    xp2::unimplemented(0x2247020);
}

// XP2 pending 0x22487d0
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22487d0: push   rbx
    0x22487d1: mov    rbx,rdi
    0x22487d4: call   1ec4e70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::clear()@plt>
    0x22487d9: mov    rdi,rbx
    0x22487dc: pop    rbx
    0x22487dd: jmp    1f3d530 <std::__1::__vector_base<GameCore::Definition::NamedSeaCivilization*, std::__1::allocator<GameCore::Definition::NamedSeaCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22487d0);
}

// XP2 pending 0x229a4b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::begin() {
    /* XP2 assembly
    0x229a4b0: mov    rax,QWORD PTR [rdi]
    0x229a4b3: ret
    */
    xp2::unimplemented(0x229a4b0);
}

// XP2 pending 0x229a4c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::end() {
    /* XP2 assembly
    0x229a4c0: mov    rax,QWORD PTR [rdi+0x8]
    0x229a4c4: ret
    */
    xp2::unimplemented(0x229a4c0);
}

// XP2 pending 0x22a3070
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::clear() {
    /* XP2 assembly
    0x22a3070: push   r15
    0x22a3072: push   r14
    0x22a3074: push   rbx
    0x22a3075: mov    r14,rdi
    0x22a3078: mov    rbx,QWORD PTR [r14]
    0x22a307b: mov    r15,QWORD PTR [r14+0x8]
    0x22a307f: cmp    rbx,r15
    0x22a3082: je     22a30a7
    0x22a3084: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3090: mov    rdi,QWORD PTR [rbx]
    0x22a3093: test   rdi,rdi
    0x22a3096: je     22a309e
    0x22a3098: mov    rax,QWORD PTR [rdi]
    0x22a309b: call   QWORD PTR [rax+0x8]
    0x22a309e: add    rbx,0x8
    0x22a30a2: cmp    r15,rbx
    0x22a30a5: jne    22a3090
    0x22a30a7: mov    rax,QWORD PTR [r14]
    0x22a30aa: mov    QWORD PTR [r14+0x8],rax
    0x22a30ae: pop    rbx
    0x22a30af: pop    r14
    0x22a30b1: pop    r15
    0x22a30b3: ret
    */
    xp2::unimplemented(0x22a3070);
}

// XP2 pending 0x22ece40
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ece40: mov    esi,esi
    0x22ece42: jmp    1eb9a00 <std::__1::vector<GameCore::Definition::NamedSeaCivilization*, std::__1::allocator<GameCore::Definition::NamedSeaCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ece40);
}

// XP2 pending 0x22ece60
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::size() const {
    /* XP2 assembly
    0x22ece60: mov    rax,QWORD PTR [rdi+0x8]
    0x22ece64: sub    rax,QWORD PTR [rdi]
    0x22ece67: shr    rax,0x3
    0x22ece6b: ret
    */
    xp2::unimplemented(0x22ece60);
}

// XP2 pending 0x22ece70
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::push_back(GameCore::Definition::NamedSeaCivilization * value) {
    /* XP2 assembly
    0x22ece70: push   rax
    0x22ece71: mov    QWORD PTR [rsp],rsi
    0x22ece75: mov    rax,QWORD PTR [rdi+0x8]
    0x22ece79: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ece7d: jae    22ece8d
    0x22ece7f: mov    rcx,QWORD PTR [rsp]
    0x22ece83: mov    QWORD PTR [rax],rcx
    0x22ece86: add    QWORD PTR [rdi+0x8],0x8
    0x22ece8b: pop    rax
    0x22ece8c: ret
    0x22ece8d: mov    rsi,rsp
    0x22ece90: call   1e851e0 <void std::__1::vector<GameCore::Definition::NamedSeaCivilization*, std::__1::allocator<GameCore::Definition::NamedSeaCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedSeaCivilization*>(GameCore::Definition::NamedSeaCivilization*&&)@plt>
    0x22ece95: pop    rax
    0x22ece96: ret
    */
    xp2::unimplemented(0x22ece70);
}

// XP2 pending 0x2df2f30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::begin() const {
    /* XP2 assembly
    0x2df2f30: mov    rax,QWORD PTR [rdi]
    0x2df2f33: ret
    */
    xp2::unimplemented(0x2df2f30);
}

// XP2 pending 0x2df2f40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">>::end() const {
    /* XP2 assembly
    0x2df2f40: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2f44: ret
    */
    xp2::unimplemented(0x2df2f40);
}

// XP2 pending 0x2247040
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247040: xorps  xmm0,xmm0
    0x2247043: movups XMMWORD PTR [rdi],xmm0
    0x2247046: mov    QWORD PTR [rdi+0x10],0x0
    0x224704e: ret
    */
    xp2::unimplemented(0x2247040);
}

// XP2 pending 0x2248790
DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248790: push   rbx
    0x2248791: mov    rbx,rdi
    0x2248794: call   1ec0310 <GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::clear()@plt>
    0x2248799: mov    rdi,rbx
    0x224879c: pop    rbx
    0x224879d: jmp    1e91b60 <std::__1::__vector_base<GameCore::Definition::NamedVolcanoCivilization*, std::__1::allocator<GameCore::Definition::NamedVolcanoCivilization*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248790);
}

// XP2 pending 0x229a5c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::begin() {
    /* XP2 assembly
    0x229a5c0: mov    rax,QWORD PTR [rdi]
    0x229a5c3: ret
    */
    xp2::unimplemented(0x229a5c0);
}

// XP2 pending 0x229a5d0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::end() {
    /* XP2 assembly
    0x229a5d0: mov    rax,QWORD PTR [rdi+0x8]
    0x229a5d4: ret
    */
    xp2::unimplemented(0x229a5d0);
}

// XP2 pending 0x22a3150
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::clear() {
    /* XP2 assembly
    0x22a3150: push   r15
    0x22a3152: push   r14
    0x22a3154: push   rbx
    0x22a3155: mov    r14,rdi
    0x22a3158: mov    rbx,QWORD PTR [r14]
    0x22a315b: mov    r15,QWORD PTR [r14+0x8]
    0x22a315f: cmp    rbx,r15
    0x22a3162: je     22a3187
    0x22a3164: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3170: mov    rdi,QWORD PTR [rbx]
    0x22a3173: test   rdi,rdi
    0x22a3176: je     22a317e
    0x22a3178: mov    rax,QWORD PTR [rdi]
    0x22a317b: call   QWORD PTR [rax+0x8]
    0x22a317e: add    rbx,0x8
    0x22a3182: cmp    r15,rbx
    0x22a3185: jne    22a3170
    0x22a3187: mov    rax,QWORD PTR [r14]
    0x22a318a: mov    QWORD PTR [r14+0x8],rax
    0x22a318e: pop    rbx
    0x22a318f: pop    r14
    0x22a3191: pop    r15
    0x22a3193: ret
    */
    xp2::unimplemented(0x22a3150);
}

// XP2 pending 0x22ed970
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ed970: mov    esi,esi
    0x22ed972: jmp    1e2b870 <std::__1::vector<GameCore::Definition::NamedVolcanoCivilization*, std::__1::allocator<GameCore::Definition::NamedVolcanoCivilization*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ed970);
}

// XP2 pending 0x22ed990
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::size() const {
    /* XP2 assembly
    0x22ed990: mov    rax,QWORD PTR [rdi+0x8]
    0x22ed994: sub    rax,QWORD PTR [rdi]
    0x22ed997: shr    rax,0x3
    0x22ed99b: ret
    */
    xp2::unimplemented(0x22ed990);
}

// XP2 pending 0x22ed9a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::push_back(GameCore::Definition::NamedVolcanoCivilization * value) {
    /* XP2 assembly
    0x22ed9a0: push   rax
    0x22ed9a1: mov    QWORD PTR [rsp],rsi
    0x22ed9a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22ed9a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ed9ad: jae    22ed9bd
    0x22ed9af: mov    rcx,QWORD PTR [rsp]
    0x22ed9b3: mov    QWORD PTR [rax],rcx
    0x22ed9b6: add    QWORD PTR [rdi+0x8],0x8
    0x22ed9bb: pop    rax
    0x22ed9bc: ret
    0x22ed9bd: mov    rsi,rsp
    0x22ed9c0: call   1e6dfc0 <void std::__1::vector<GameCore::Definition::NamedVolcanoCivilization*, std::__1::allocator<GameCore::Definition::NamedVolcanoCivilization*> >::__emplace_back_slow_path<GameCore::Definition::NamedVolcanoCivilization*>(GameCore::Definition::NamedVolcanoCivilization*&&)@plt>
    0x22ed9c5: pop    rax
    0x22ed9c6: ret
    */
    xp2::unimplemented(0x22ed9a0);
}

// XP2 pending 0x2dd9630
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::begin() const {
    /* XP2 assembly
    0x2dd9630: mov    rax,QWORD PTR [rdi]
    0x2dd9633: ret
    */
    xp2::unimplemented(0x2dd9630);
}

// XP2 pending 0x2dd9640
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">>::end() const {
    /* XP2 assembly
    0x2dd9640: mov    rax,QWORD PTR [rdi+0x8]
    0x2dd9644: ret
    */
    xp2::unimplemented(0x2dd9640);
}

// XP2 pending 0x2247070
DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247070: xorps  xmm0,xmm0
    0x2247073: movups XMMWORD PTR [rdi],xmm0
    0x2247076: mov    QWORD PTR [rdi+0x10],0x0
    0x224707e: ret
    */
    xp2::unimplemented(0x2247070);
}

// XP2 pending 0x2248730
DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248730: push   rbx
    0x2248731: mov    rbx,rdi
    0x2248734: call   1e30180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::clear()@plt>
    0x2248739: mov    rdi,rbx
    0x224873c: pop    rbx
    0x224873d: jmp    1dfe920 <std::__1::__vector_base<GameCore::Definition::ObsoletePolicy*, std::__1::allocator<GameCore::Definition::ObsoletePolicy*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248730);
}

// XP2 pending 0x229a670
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::begin() {
    /* XP2 assembly
    0x229a670: mov    rax,QWORD PTR [rdi]
    0x229a673: ret
    */
    xp2::unimplemented(0x229a670);
}

// XP2 pending 0x229a680
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::end() {
    /* XP2 assembly
    0x229a680: mov    rax,QWORD PTR [rdi+0x8]
    0x229a684: ret
    */
    xp2::unimplemented(0x229a680);
}

// XP2 pending 0x22a32a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::clear() {
    /* XP2 assembly
    0x22a32a0: push   r15
    0x22a32a2: push   r14
    0x22a32a4: push   rbx
    0x22a32a5: mov    r14,rdi
    0x22a32a8: mov    rbx,QWORD PTR [r14]
    0x22a32ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a32af: cmp    rbx,r15
    0x22a32b2: je     22a32d7
    0x22a32b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a32c0: mov    rdi,QWORD PTR [rbx]
    0x22a32c3: test   rdi,rdi
    0x22a32c6: je     22a32ce
    0x22a32c8: mov    rax,QWORD PTR [rdi]
    0x22a32cb: call   QWORD PTR [rax+0x8]
    0x22a32ce: add    rbx,0x8
    0x22a32d2: cmp    r15,rbx
    0x22a32d5: jne    22a32c0
    0x22a32d7: mov    rax,QWORD PTR [r14]
    0x22a32da: mov    QWORD PTR [r14+0x8],rax
    0x22a32de: pop    rbx
    0x22a32df: pop    r14
    0x22a32e1: pop    r15
    0x22a32e3: ret
    */
    xp2::unimplemented(0x22a32a0);
}

// XP2 pending 0x22eecd0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22eecd0: mov    esi,esi
    0x22eecd2: jmp    1f54b60 <std::__1::vector<GameCore::Definition::ObsoletePolicy*, std::__1::allocator<GameCore::Definition::ObsoletePolicy*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22eecd0);
}

// XP2 pending 0x22eecf0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::size() const {
    /* XP2 assembly
    0x22eecf0: mov    rax,QWORD PTR [rdi+0x8]
    0x22eecf4: sub    rax,QWORD PTR [rdi]
    0x22eecf7: shr    rax,0x3
    0x22eecfb: ret
    */
    xp2::unimplemented(0x22eecf0);
}

// XP2 pending 0x22eed00
void DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::push_back(GameCore::Definition::ObsoletePolicy * value) {
    /* XP2 assembly
    0x22eed00: push   rax
    0x22eed01: mov    QWORD PTR [rsp],rsi
    0x22eed05: mov    rax,QWORD PTR [rdi+0x8]
    0x22eed09: cmp    rax,QWORD PTR [rdi+0x10]
    0x22eed0d: jae    22eed1d
    0x22eed0f: mov    rcx,QWORD PTR [rsp]
    0x22eed13: mov    QWORD PTR [rax],rcx
    0x22eed16: add    QWORD PTR [rdi+0x8],0x8
    0x22eed1b: pop    rax
    0x22eed1c: ret
    0x22eed1d: mov    rsi,rsp
    0x22eed20: call   1eb94a0 <void std::__1::vector<GameCore::Definition::ObsoletePolicy*, std::__1::allocator<GameCore::Definition::ObsoletePolicy*> >::__emplace_back_slow_path<GameCore::Definition::ObsoletePolicy*>(GameCore::Definition::ObsoletePolicy*&&)@plt>
    0x22eed25: pop    rax
    0x22eed26: ret
    */
    xp2::unimplemented(0x22eed00);
}

// XP2 pending 0x2a80fa0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::begin() const {
    /* XP2 assembly
    0x2a80fa0: mov    rax,QWORD PTR [rdi]
    0x2a80fa3: ret
    */
    xp2::unimplemented(0x2a80fa0);
}

// XP2 pending 0x2a80fb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">>::end() const {
    /* XP2 assembly
    0x2a80fb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a80fb4: ret
    */
    xp2::unimplemented(0x2a80fb0);
}

// XP2 pending 0x22470c0
DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::DefinitionCollection() {
    /* XP2 assembly
    0x22470c0: xorps  xmm0,xmm0
    0x22470c3: movups XMMWORD PTR [rdi],xmm0
    0x22470c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22470ce: ret
    */
    xp2::unimplemented(0x22470c0);
}

// XP2 pending 0x2248690
DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248690: push   rbx
    0x2248691: mov    rbx,rdi
    0x2248694: call   1eea460 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::clear()@plt>
    0x2248699: mov    rdi,rbx
    0x224869c: pop    rbx
    0x224869d: jmp    1f4edd0 <std::__1::__vector_base<GameCore::Definition::PolicyModifier*, std::__1::allocator<GameCore::Definition::PolicyModifier*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248690);
}

// XP2 pending 0x229a750
const GameCore::Definition::PolicyModifier * DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a750: push   rbp
    0x229a751: push   r15
    0x229a753: push   r14
    0x229a755: push   rbx
    0x229a756: push   rax
    0x229a757: mov    r14d,esi
    0x229a75a: mov    rbp,QWORD PTR [rdi]
    0x229a75d: mov    r15,QWORD PTR [rdi+0x8]
    0x229a761: cmp    rbp,r15
    0x229a764: je     229a78a
    0x229a766: cs nop WORD PTR [rax+rax*1+0x0]
    0x229a770: mov    rbx,QWORD PTR [rbp+0x0]
    0x229a774: mov    rdi,rbx
    0x229a777: call   1f86460 <GameCore::Definition::PolicyModifier::GetDatabaseRowId() const@plt>
    0x229a77c: cmp    eax,r14d
    0x229a77f: je     229a78c
    0x229a781: add    rbp,0x8
    0x229a785: cmp    r15,rbp
    0x229a788: jne    229a770
    0x229a78a: xor    ebx,ebx
    0x229a78c: mov    rax,rbx
    0x229a78f: add    rsp,0x8
    0x229a793: pop    rbx
    0x229a794: pop    r14
    0x229a796: pop    r15
    0x229a798: pop    rbp
    0x229a799: ret
    */
    xp2::unimplemented(0x229a750);
}

// XP2 pending 0x22a34d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::clear() {
    /* XP2 assembly
    0x22a34d0: push   r15
    0x22a34d2: push   r14
    0x22a34d4: push   rbx
    0x22a34d5: mov    r14,rdi
    0x22a34d8: mov    rbx,QWORD PTR [r14]
    0x22a34db: mov    r15,QWORD PTR [r14+0x8]
    0x22a34df: cmp    rbx,r15
    0x22a34e2: je     22a3507
    0x22a34e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a34f0: mov    rdi,QWORD PTR [rbx]
    0x22a34f3: test   rdi,rdi
    0x22a34f6: je     22a34fe
    0x22a34f8: mov    rax,QWORD PTR [rdi]
    0x22a34fb: call   QWORD PTR [rax+0x8]
    0x22a34fe: add    rbx,0x8
    0x22a3502: cmp    r15,rbx
    0x22a3505: jne    22a34f0
    0x22a3507: mov    rax,QWORD PTR [r14]
    0x22a350a: mov    QWORD PTR [r14+0x8],rax
    0x22a350e: pop    rbx
    0x22a350f: pop    r14
    0x22a3511: pop    r15
    0x22a3513: ret
    */
    xp2::unimplemented(0x22a34d0);
}

// XP2 pending 0x22f0b20
void DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f0b20: mov    esi,esi
    0x22f0b22: jmp    1e2e000 <std::__1::vector<GameCore::Definition::PolicyModifier*, std::__1::allocator<GameCore::Definition::PolicyModifier*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f0b20);
}

// XP2 pending 0x22f0b40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::size() const {
    /* XP2 assembly
    0x22f0b40: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0b44: sub    rax,QWORD PTR [rdi]
    0x22f0b47: shr    rax,0x3
    0x22f0b4b: ret
    */
    xp2::unimplemented(0x22f0b40);
}

// XP2 pending 0x22f0b50
void DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::push_back(GameCore::Definition::PolicyModifier * value) {
    /* XP2 assembly
    0x22f0b50: push   rax
    0x22f0b51: mov    QWORD PTR [rsp],rsi
    0x22f0b55: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0b59: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f0b5d: jae    22f0b6d
    0x22f0b5f: mov    rcx,QWORD PTR [rsp]
    0x22f0b63: mov    QWORD PTR [rax],rcx
    0x22f0b66: add    QWORD PTR [rdi+0x8],0x8
    0x22f0b6b: pop    rax
    0x22f0b6c: ret
    0x22f0b6d: mov    rsi,rsp
    0x22f0b70: call   1f49b60 <void std::__1::vector<GameCore::Definition::PolicyModifier*, std::__1::allocator<GameCore::Definition::PolicyModifier*> >::__emplace_back_slow_path<GameCore::Definition::PolicyModifier*>(GameCore::Definition::PolicyModifier*&&)@plt>
    0x22f0b75: pop    rax
    0x22f0b76: ret
    */
    xp2::unimplemented(0x22f0b50);
}

// XP2 pending 0x231d500
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::begin() {
    /* XP2 assembly
    0x231d500: mov    rax,QWORD PTR [rdi]
    0x231d503: ret
    */
    xp2::unimplemented(0x231d500);
}

// XP2 pending 0x231d510
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::end() {
    /* XP2 assembly
    0x231d510: mov    rax,QWORD PTR [rdi+0x8]
    0x231d514: ret
    */
    xp2::unimplemented(0x231d510);
}

// XP2 pending 0x22470a0
DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::DefinitionCollection() {
    /* XP2 assembly
    0x22470a0: xorps  xmm0,xmm0
    0x22470a3: movups XMMWORD PTR [rdi],xmm0
    0x22470a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22470ae: ret
    */
    xp2::unimplemented(0x22470a0);
}

// XP2 pending 0x22486d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22486d0: push   rbx
    0x22486d1: mov    rbx,rdi
    0x22486d4: call   1f16ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::clear()@plt>
    0x22486d9: mov    rdi,rbx
    0x22486dc: pop    rbx
    0x22486dd: jmp    1fa82f0 <std::__1::__vector_base<GameCore::Definition::Policy_GovernmentExclusive_XP2*, std::__1::allocator<GameCore::Definition::Policy_GovernmentExclusive_XP2*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22486d0);
}

// XP2 pending 0x22a33f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::clear() {
    /* XP2 assembly
    0x22a33f0: push   r15
    0x22a33f2: push   r14
    0x22a33f4: push   rbx
    0x22a33f5: mov    r14,rdi
    0x22a33f8: mov    rbx,QWORD PTR [r14]
    0x22a33fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a33ff: cmp    rbx,r15
    0x22a3402: je     22a3427
    0x22a3404: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3410: mov    rdi,QWORD PTR [rbx]
    0x22a3413: test   rdi,rdi
    0x22a3416: je     22a341e
    0x22a3418: mov    rax,QWORD PTR [rdi]
    0x22a341b: call   QWORD PTR [rax+0x8]
    0x22a341e: add    rbx,0x8
    0x22a3422: cmp    r15,rbx
    0x22a3425: jne    22a3410
    0x22a3427: mov    rax,QWORD PTR [r14]
    0x22a342a: mov    QWORD PTR [r14+0x8],rax
    0x22a342e: pop    rbx
    0x22a342f: pop    r14
    0x22a3431: pop    r15
    0x22a3433: ret
    */
    xp2::unimplemented(0x22a33f0);
}

// XP2 pending 0x22f0000
void DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f0000: mov    esi,esi
    0x22f0002: jmp    1f927d0 <std::__1::vector<GameCore::Definition::Policy_GovernmentExclusive_XP2*, std::__1::allocator<GameCore::Definition::Policy_GovernmentExclusive_XP2*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f0000);
}

// XP2 pending 0x22f0020
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::size() const {
    /* XP2 assembly
    0x22f0020: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0024: sub    rax,QWORD PTR [rdi]
    0x22f0027: shr    rax,0x3
    0x22f002b: ret
    */
    xp2::unimplemented(0x22f0020);
}

// XP2 pending 0x22f0030
void DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::push_back(GameCore::Definition::Policy_GovernmentExclusive_XP2 * value) {
    /* XP2 assembly
    0x22f0030: push   rax
    0x22f0031: mov    QWORD PTR [rsp],rsi
    0x22f0035: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0039: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f003d: jae    22f004d
    0x22f003f: mov    rcx,QWORD PTR [rsp]
    0x22f0043: mov    QWORD PTR [rax],rcx
    0x22f0046: add    QWORD PTR [rdi+0x8],0x8
    0x22f004b: pop    rax
    0x22f004c: ret
    0x22f004d: mov    rsi,rsp
    0x22f0050: call   1e93f30 <void std::__1::vector<GameCore::Definition::Policy_GovernmentExclusive_XP2*, std::__1::allocator<GameCore::Definition::Policy_GovernmentExclusive_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Policy_GovernmentExclusive_XP2*>(GameCore::Definition::Policy_GovernmentExclusive_XP2*&&)@plt>
    0x22f0055: pop    rax
    0x22f0056: ret
    */
    xp2::unimplemented(0x22f0030);
}

// XP2 pending 0x231d490
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::begin() {
    /* XP2 assembly
    0x231d490: mov    rax,QWORD PTR [rdi]
    0x231d493: ret
    */
    xp2::unimplemented(0x231d490);
}

// XP2 pending 0x231d4a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::end() {
    /* XP2 assembly
    0x231d4a0: mov    rax,QWORD PTR [rdi+0x8]
    0x231d4a4: ret
    */
    xp2::unimplemented(0x231d4a0);
}

// XP2 pending 0x2a80ef0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::begin() const {
    /* XP2 assembly
    0x2a80ef0: mov    rax,QWORD PTR [rdi]
    0x2a80ef3: ret
    */
    xp2::unimplemented(0x2a80ef0);
}

// XP2 pending 0x2a80f00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">>::end() const {
    /* XP2 assembly
    0x2a80f00: mov    rax,QWORD PTR [rdi+0x8]
    0x2a80f04: ret
    */
    xp2::unimplemented(0x2a80f00);
}

// XP2 pending 0x22470d0
DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::DefinitionCollection() {
    /* XP2 assembly
    0x22470d0: xorps  xmm0,xmm0
    0x22470d3: movups XMMWORD PTR [rdi],xmm0
    0x22470d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22470de: ret
    */
    xp2::unimplemented(0x22470d0);
}

// XP2 pending 0x2248670
DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248670: push   rbx
    0x2248671: mov    rbx,rdi
    0x2248674: call   1f15f70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::clear()@plt>
    0x2248679: mov    rdi,rbx
    0x224867c: pop    rbx
    0x224867d: jmp    1e102c0 <std::__1::__vector_base<GameCore::Definition::PrevailingWind*, std::__1::allocator<GameCore::Definition::PrevailingWind*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248670);
}

// XP2 pending 0x22a3540
void DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::clear() {
    /* XP2 assembly
    0x22a3540: push   r15
    0x22a3542: push   r14
    0x22a3544: push   rbx
    0x22a3545: mov    r14,rdi
    0x22a3548: mov    rbx,QWORD PTR [r14]
    0x22a354b: mov    r15,QWORD PTR [r14+0x8]
    0x22a354f: cmp    rbx,r15
    0x22a3552: je     22a3577
    0x22a3554: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3560: mov    rdi,QWORD PTR [rbx]
    0x22a3563: test   rdi,rdi
    0x22a3566: je     22a356e
    0x22a3568: mov    rax,QWORD PTR [rdi]
    0x22a356b: call   QWORD PTR [rax+0x8]
    0x22a356e: add    rbx,0x8
    0x22a3572: cmp    r15,rbx
    0x22a3575: jne    22a3560
    0x22a3577: mov    rax,QWORD PTR [r14]
    0x22a357a: mov    QWORD PTR [r14+0x8],rax
    0x22a357e: pop    rbx
    0x22a357f: pop    r14
    0x22a3581: pop    r15
    0x22a3583: ret
    */
    xp2::unimplemented(0x22a3540);
}

// XP2 pending 0x22f0e20
void DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f0e20: mov    esi,esi
    0x22f0e22: jmp    1ec3b50 <std::__1::vector<GameCore::Definition::PrevailingWind*, std::__1::allocator<GameCore::Definition::PrevailingWind*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f0e20);
}

// XP2 pending 0x22f0e40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::size() const {
    /* XP2 assembly
    0x22f0e40: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0e44: sub    rax,QWORD PTR [rdi]
    0x22f0e47: shr    rax,0x3
    0x22f0e4b: ret
    */
    xp2::unimplemented(0x22f0e40);
}

// XP2 pending 0x22f0e50
void DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::push_back(GameCore::Definition::PrevailingWind * value) {
    /* XP2 assembly
    0x22f0e50: push   rax
    0x22f0e51: mov    QWORD PTR [rsp],rsi
    0x22f0e55: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0e59: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f0e5d: jae    22f0e6d
    0x22f0e5f: mov    rcx,QWORD PTR [rsp]
    0x22f0e63: mov    QWORD PTR [rax],rcx
    0x22f0e66: add    QWORD PTR [rdi+0x8],0x8
    0x22f0e6b: pop    rax
    0x22f0e6c: ret
    0x22f0e6d: mov    rsi,rsp
    0x22f0e70: call   1f57660 <void std::__1::vector<GameCore::Definition::PrevailingWind*, std::__1::allocator<GameCore::Definition::PrevailingWind*> >::__emplace_back_slow_path<GameCore::Definition::PrevailingWind*>(GameCore::Definition::PrevailingWind*&&)@plt>
    0x22f0e75: pop    rax
    0x22f0e76: ret
    */
    xp2::unimplemented(0x22f0e50);
}

// XP2 pending 0x231d530
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::begin() {
    /* XP2 assembly
    0x231d530: mov    rax,QWORD PTR [rdi]
    0x231d533: ret
    */
    xp2::unimplemented(0x231d530);
}

// XP2 pending 0x231d540
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::end() {
    /* XP2 assembly
    0x231d540: mov    rax,QWORD PTR [rdi+0x8]
    0x231d544: ret
    */
    xp2::unimplemented(0x231d540);
}

// XP2 pending 0x29747e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::begin() const {
    /* XP2 assembly
    0x29747e0: mov    rax,QWORD PTR [rdi]
    0x29747e3: ret
    */
    xp2::unimplemented(0x29747e0);
}

// XP2 pending 0x29747f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">>::end() const {
    /* XP2 assembly
    0x29747f0: mov    rax,QWORD PTR [rdi+0x8]
    0x29747f4: ret
    */
    xp2::unimplemented(0x29747f0);
}

// XP2 pending 0x2247160
DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247160: xorps  xmm0,xmm0
    0x2247163: movups XMMWORD PTR [rdi],xmm0
    0x2247166: mov    QWORD PTR [rdi+0x10],0x0
    0x224716e: ret
    */
    xp2::unimplemented(0x2247160);
}

// XP2 pending 0x2248550
DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248550: push   rbx
    0x2248551: mov    rbx,rdi
    0x2248554: call   1f95ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::clear()@plt>
    0x2248559: mov    rdi,rbx
    0x224855c: pop    rbx
    0x224855d: jmp    1e4fe30 <std::__1::__vector_base<GameCore::Definition::ProjectPrereq*, std::__1::allocator<GameCore::Definition::ProjectPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248550);
}

// XP2 pending 0x229ac10
const GameCore::Definition::ProjectPrereq * DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229ac10: push   rbp
    0x229ac11: push   r15
    0x229ac13: push   r14
    0x229ac15: push   rbx
    0x229ac16: push   rax
    0x229ac17: mov    r14d,esi
    0x229ac1a: mov    rbp,QWORD PTR [rdi]
    0x229ac1d: mov    r15,QWORD PTR [rdi+0x8]
    0x229ac21: cmp    rbp,r15
    0x229ac24: je     229ac4a
    0x229ac26: cs nop WORD PTR [rax+rax*1+0x0]
    0x229ac30: mov    rbx,QWORD PTR [rbp+0x0]
    0x229ac34: mov    rdi,rbx
    0x229ac37: call   1ed6770 <GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const@plt>
    0x229ac3c: cmp    eax,r14d
    0x229ac3f: je     229ac4c
    0x229ac41: add    rbp,0x8
    0x229ac45: cmp    r15,rbp
    0x229ac48: jne    229ac30
    0x229ac4a: xor    ebx,ebx
    0x229ac4c: mov    rax,rbx
    0x229ac4f: add    rsp,0x8
    0x229ac53: pop    rbx
    0x229ac54: pop    r14
    0x229ac56: pop    r15
    0x229ac58: pop    rbp
    0x229ac59: ret
    */
    xp2::unimplemented(0x229ac10);
}

// XP2 pending 0x229b7e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::begin() {
    /* XP2 assembly
    0x229b7e0: mov    rax,QWORD PTR [rdi]
    0x229b7e3: ret
    */
    xp2::unimplemented(0x229b7e0);
}

// XP2 pending 0x229b7f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::end() {
    /* XP2 assembly
    0x229b7f0: mov    rax,QWORD PTR [rdi+0x8]
    0x229b7f4: ret
    */
    xp2::unimplemented(0x229b7f0);
}

// XP2 pending 0x22a3930
void DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::clear() {
    /* XP2 assembly
    0x22a3930: push   r15
    0x22a3932: push   r14
    0x22a3934: push   rbx
    0x22a3935: mov    r14,rdi
    0x22a3938: mov    rbx,QWORD PTR [r14]
    0x22a393b: mov    r15,QWORD PTR [r14+0x8]
    0x22a393f: cmp    rbx,r15
    0x22a3942: je     22a3967
    0x22a3944: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3950: mov    rdi,QWORD PTR [rbx]
    0x22a3953: test   rdi,rdi
    0x22a3956: je     22a395e
    0x22a3958: mov    rax,QWORD PTR [rdi]
    0x22a395b: call   QWORD PTR [rax+0x8]
    0x22a395e: add    rbx,0x8
    0x22a3962: cmp    r15,rbx
    0x22a3965: jne    22a3950
    0x22a3967: mov    rax,QWORD PTR [r14]
    0x22a396a: mov    QWORD PTR [r14+0x8],rax
    0x22a396e: pop    rbx
    0x22a396f: pop    r14
    0x22a3971: pop    r15
    0x22a3973: ret
    */
    xp2::unimplemented(0x22a3930);
}

// XP2 pending 0x22f3da0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f3da0: mov    esi,esi
    0x22f3da2: jmp    1e03990 <std::__1::vector<GameCore::Definition::ProjectPrereq*, std::__1::allocator<GameCore::Definition::ProjectPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f3da0);
}

// XP2 pending 0x22f3dc0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::size() const {
    /* XP2 assembly
    0x22f3dc0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3dc4: sub    rax,QWORD PTR [rdi]
    0x22f3dc7: shr    rax,0x3
    0x22f3dcb: ret
    */
    xp2::unimplemented(0x22f3dc0);
}

// XP2 pending 0x22f3dd0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::push_back(GameCore::Definition::ProjectPrereq * value) {
    /* XP2 assembly
    0x22f3dd0: push   rax
    0x22f3dd1: mov    QWORD PTR [rsp],rsi
    0x22f3dd5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3dd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f3ddd: jae    22f3ded
    0x22f3ddf: mov    rcx,QWORD PTR [rsp]
    0x22f3de3: mov    QWORD PTR [rax],rcx
    0x22f3de6: add    QWORD PTR [rdi+0x8],0x8
    0x22f3deb: pop    rax
    0x22f3dec: ret
    0x22f3ded: mov    rsi,rsp
    0x22f3df0: call   1eb55e0 <void std::__1::vector<GameCore::Definition::ProjectPrereq*, std::__1::allocator<GameCore::Definition::ProjectPrereq*> >::__emplace_back_slow_path<GameCore::Definition::ProjectPrereq*>(GameCore::Definition::ProjectPrereq*&&)@plt>
    0x22f3df5: pop    rax
    0x22f3df6: ret
    */
    xp2::unimplemented(0x22f3dd0);
}

// XP2 pending 0x22470f0
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::DefinitionCollection() {
    /* XP2 assembly
    0x22470f0: xorps  xmm0,xmm0
    0x22470f3: movups XMMWORD PTR [rdi],xmm0
    0x22470f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22470fe: ret
    */
    xp2::unimplemented(0x22470f0);
}

// XP2 pending 0x2248630
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248630: push   rbx
    0x2248631: mov    rbx,rdi
    0x2248634: call   1e2fa20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::clear()@plt>
    0x2248639: mov    rdi,rbx
    0x224863c: pop    rbx
    0x224863d: jmp    1e2d880 <std::__1::__vector_base<GameCore::Definition::Project_BuildingCost*, std::__1::allocator<GameCore::Definition::Project_BuildingCost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248630);
}

// XP2 pending 0x229b860
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::begin() {
    /* XP2 assembly
    0x229b860: mov    rax,QWORD PTR [rdi]
    0x229b863: ret
    */
    xp2::unimplemented(0x229b860);
}

// XP2 pending 0x229b870
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::end() {
    /* XP2 assembly
    0x229b870: mov    rax,QWORD PTR [rdi+0x8]
    0x229b874: ret
    */
    xp2::unimplemented(0x229b870);
}

// XP2 pending 0x229ba30
const GameCore::Definition::Project_BuildingCost * DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229ba30: push   rbp
    0x229ba31: push   r15
    0x229ba33: push   r14
    0x229ba35: push   rbx
    0x229ba36: push   rax
    0x229ba37: mov    r14d,esi
    0x229ba3a: mov    rbp,QWORD PTR [rdi]
    0x229ba3d: mov    r15,QWORD PTR [rdi+0x8]
    0x229ba41: cmp    rbp,r15
    0x229ba44: je     229ba6a
    0x229ba46: cs nop WORD PTR [rax+rax*1+0x0]
    0x229ba50: mov    rbx,QWORD PTR [rbp+0x0]
    0x229ba54: mov    rdi,rbx
    0x229ba57: call   1e9cc90 <GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const@plt>
    0x229ba5c: cmp    eax,r14d
    0x229ba5f: je     229ba6c
    0x229ba61: add    rbp,0x8
    0x229ba65: cmp    r15,rbp
    0x229ba68: jne    229ba50
    0x229ba6a: xor    ebx,ebx
    0x229ba6c: mov    rax,rbx
    0x229ba6f: add    rsp,0x8
    0x229ba73: pop    rbx
    0x229ba74: pop    r14
    0x229ba76: pop    r15
    0x229ba78: pop    rbp
    0x229ba79: ret
    */
    xp2::unimplemented(0x229ba30);
}

// XP2 pending 0x22a3620
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::clear() {
    /* XP2 assembly
    0x22a3620: push   r15
    0x22a3622: push   r14
    0x22a3624: push   rbx
    0x22a3625: mov    r14,rdi
    0x22a3628: mov    rbx,QWORD PTR [r14]
    0x22a362b: mov    r15,QWORD PTR [r14+0x8]
    0x22a362f: cmp    rbx,r15
    0x22a3632: je     22a3657
    0x22a3634: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3640: mov    rdi,QWORD PTR [rbx]
    0x22a3643: test   rdi,rdi
    0x22a3646: je     22a364e
    0x22a3648: mov    rax,QWORD PTR [rdi]
    0x22a364b: call   QWORD PTR [rax+0x8]
    0x22a364e: add    rbx,0x8
    0x22a3652: cmp    r15,rbx
    0x22a3655: jne    22a3640
    0x22a3657: mov    rax,QWORD PTR [r14]
    0x22a365a: mov    QWORD PTR [r14+0x8],rax
    0x22a365e: pop    rbx
    0x22a365f: pop    r14
    0x22a3661: pop    r15
    0x22a3663: ret
    */
    xp2::unimplemented(0x22a3620);
}

// XP2 pending 0x22f1930
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f1930: mov    esi,esi
    0x22f1932: jmp    1e8ea50 <std::__1::vector<GameCore::Definition::Project_BuildingCost*, std::__1::allocator<GameCore::Definition::Project_BuildingCost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f1930);
}

// XP2 pending 0x22f1950
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::size() const {
    /* XP2 assembly
    0x22f1950: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1954: sub    rax,QWORD PTR [rdi]
    0x22f1957: shr    rax,0x3
    0x22f195b: ret
    */
    xp2::unimplemented(0x22f1950);
}

// XP2 pending 0x22f1960
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::push_back(GameCore::Definition::Project_BuildingCost * value) {
    /* XP2 assembly
    0x22f1960: push   rax
    0x22f1961: mov    QWORD PTR [rsp],rsi
    0x22f1965: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1969: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f196d: jae    22f197d
    0x22f196f: mov    rcx,QWORD PTR [rsp]
    0x22f1973: mov    QWORD PTR [rax],rcx
    0x22f1976: add    QWORD PTR [rdi+0x8],0x8
    0x22f197b: pop    rax
    0x22f197c: ret
    0x22f197d: mov    rsi,rsp
    0x22f1980: call   1f10330 <void std::__1::vector<GameCore::Definition::Project_BuildingCost*, std::__1::allocator<GameCore::Definition::Project_BuildingCost*> >::__emplace_back_slow_path<GameCore::Definition::Project_BuildingCost*>(GameCore::Definition::Project_BuildingCost*&&)@plt>
    0x22f1985: pop    rax
    0x22f1986: ret
    */
    xp2::unimplemented(0x22f1960);
}

// XP2 pending 0x285fd70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::begin() const {
    /* XP2 assembly
    0x285fd70: mov    rax,QWORD PTR [rdi]
    0x285fd73: ret
    */
    xp2::unimplemented(0x285fd70);
}

// XP2 pending 0x285fd80
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::end() const {
    /* XP2 assembly
    0x285fd80: mov    rax,QWORD PTR [rdi+0x8]
    0x285fd84: ret
    */
    xp2::unimplemented(0x285fd80);
}

// XP2 pending 0x2247100
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247100: xorps  xmm0,xmm0
    0x2247103: movups XMMWORD PTR [rdi],xmm0
    0x2247106: mov    QWORD PTR [rdi+0x10],0x0
    0x224710e: ret
    */
    xp2::unimplemented(0x2247100);
}

// XP2 pending 0x2248610
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248610: push   rbx
    0x2248611: mov    rbx,rdi
    0x2248614: call   1e41430 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::clear()@plt>
    0x2248619: mov    rdi,rbx
    0x224861c: pop    rbx
    0x224861d: jmp    1fa3c60 <std::__1::__vector_base<GameCore::Definition::Project_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248610);
}

// XP2 pending 0x229af90
const GameCore::Definition::Project_GreatPersonPoint * DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229af90: push   rbp
    0x229af91: push   r15
    0x229af93: push   r14
    0x229af95: push   rbx
    0x229af96: push   rax
    0x229af97: mov    r14d,esi
    0x229af9a: mov    rbp,QWORD PTR [rdi]
    0x229af9d: mov    r15,QWORD PTR [rdi+0x8]
    0x229afa1: cmp    rbp,r15
    0x229afa4: je     229afca
    0x229afa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x229afb0: mov    rbx,QWORD PTR [rbp+0x0]
    0x229afb4: mov    rdi,rbx
    0x229afb7: call   1eab4f0 <GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x229afbc: cmp    eax,r14d
    0x229afbf: je     229afcc
    0x229afc1: add    rbp,0x8
    0x229afc5: cmp    r15,rbp
    0x229afc8: jne    229afb0
    0x229afca: xor    ebx,ebx
    0x229afcc: mov    rax,rbx
    0x229afcf: add    rsp,0x8
    0x229afd3: pop    rbx
    0x229afd4: pop    r14
    0x229afd6: pop    r15
    0x229afd8: pop    rbp
    0x229afd9: ret
    */
    xp2::unimplemented(0x229af90);
}

// XP2 pending 0x229b8f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::begin() {
    /* XP2 assembly
    0x229b8f0: mov    rax,QWORD PTR [rdi]
    0x229b8f3: ret
    */
    xp2::unimplemented(0x229b8f0);
}

// XP2 pending 0x229b900
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::end() {
    /* XP2 assembly
    0x229b900: mov    rax,QWORD PTR [rdi+0x8]
    0x229b904: ret
    */
    xp2::unimplemented(0x229b900);
}

// XP2 pending 0x22a3690
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::clear() {
    /* XP2 assembly
    0x22a3690: push   r15
    0x22a3692: push   r14
    0x22a3694: push   rbx
    0x22a3695: mov    r14,rdi
    0x22a3698: mov    rbx,QWORD PTR [r14]
    0x22a369b: mov    r15,QWORD PTR [r14+0x8]
    0x22a369f: cmp    rbx,r15
    0x22a36a2: je     22a36c7
    0x22a36a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a36b0: mov    rdi,QWORD PTR [rbx]
    0x22a36b3: test   rdi,rdi
    0x22a36b6: je     22a36be
    0x22a36b8: mov    rax,QWORD PTR [rdi]
    0x22a36bb: call   QWORD PTR [rax+0x8]
    0x22a36be: add    rbx,0x8
    0x22a36c2: cmp    r15,rbx
    0x22a36c5: jne    22a36b0
    0x22a36c7: mov    rax,QWORD PTR [r14]
    0x22a36ca: mov    QWORD PTR [r14+0x8],rax
    0x22a36ce: pop    rbx
    0x22a36cf: pop    r14
    0x22a36d1: pop    r15
    0x22a36d3: ret
    */
    xp2::unimplemented(0x22a3690);
}

// XP2 pending 0x22f1c30
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f1c30: mov    esi,esi
    0x22f1c32: jmp    1e421b0 <std::__1::vector<GameCore::Definition::Project_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f1c30);
}

// XP2 pending 0x22f1c50
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::size() const {
    /* XP2 assembly
    0x22f1c50: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1c54: sub    rax,QWORD PTR [rdi]
    0x22f1c57: shr    rax,0x3
    0x22f1c5b: ret
    */
    xp2::unimplemented(0x22f1c50);
}

// XP2 pending 0x22f1c60
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::push_back(GameCore::Definition::Project_GreatPersonPoint * value) {
    /* XP2 assembly
    0x22f1c60: push   rax
    0x22f1c61: mov    QWORD PTR [rsp],rsi
    0x22f1c65: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1c69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f1c6d: jae    22f1c7d
    0x22f1c6f: mov    rcx,QWORD PTR [rsp]
    0x22f1c73: mov    QWORD PTR [rax],rcx
    0x22f1c76: add    QWORD PTR [rdi+0x8],0x8
    0x22f1c7b: pop    rax
    0x22f1c7c: ret
    0x22f1c7d: mov    rsi,rsp
    0x22f1c80: call   1f846f0 <void std::__1::vector<GameCore::Definition::Project_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint*> >::__emplace_back_slow_path<GameCore::Definition::Project_GreatPersonPoint*>(GameCore::Definition::Project_GreatPersonPoint*&&)@plt>
    0x22f1c85: pop    rax
    0x22f1c86: ret
    */
    xp2::unimplemented(0x22f1c60);
}

// XP2 pending 0x2247120
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247120: xorps  xmm0,xmm0
    0x2247123: movups XMMWORD PTR [rdi],xmm0
    0x2247126: mov    QWORD PTR [rdi+0x10],0x0
    0x224712e: ret
    */
    xp2::unimplemented(0x2247120);
}

// XP2 pending 0x22485d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22485d0: push   rbx
    0x22485d1: mov    rbx,rdi
    0x22485d4: call   1f2a7a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::clear()@plt>
    0x22485d9: mov    rdi,rbx
    0x22485dc: pop    rbx
    0x22485dd: jmp    1ed9f40 <std::__1::__vector_base<GameCore::Definition::Project_ResourceCost*, std::__1::allocator<GameCore::Definition::Project_ResourceCost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22485d0);
}

// XP2 pending 0x229b970
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::begin() {
    /* XP2 assembly
    0x229b970: mov    rax,QWORD PTR [rdi]
    0x229b973: ret
    */
    xp2::unimplemented(0x229b970);
}

// XP2 pending 0x229b980
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::end() {
    /* XP2 assembly
    0x229b980: mov    rax,QWORD PTR [rdi+0x8]
    0x229b984: ret
    */
    xp2::unimplemented(0x229b980);
}

// XP2 pending 0x22a3770
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::clear() {
    /* XP2 assembly
    0x22a3770: push   r15
    0x22a3772: push   r14
    0x22a3774: push   rbx
    0x22a3775: mov    r14,rdi
    0x22a3778: mov    rbx,QWORD PTR [r14]
    0x22a377b: mov    r15,QWORD PTR [r14+0x8]
    0x22a377f: cmp    rbx,r15
    0x22a3782: je     22a37a7
    0x22a3784: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3790: mov    rdi,QWORD PTR [rbx]
    0x22a3793: test   rdi,rdi
    0x22a3796: je     22a379e
    0x22a3798: mov    rax,QWORD PTR [rdi]
    0x22a379b: call   QWORD PTR [rax+0x8]
    0x22a379e: add    rbx,0x8
    0x22a37a2: cmp    r15,rbx
    0x22a37a5: jne    22a3790
    0x22a37a7: mov    rax,QWORD PTR [r14]
    0x22a37aa: mov    QWORD PTR [r14+0x8],rax
    0x22a37ae: pop    rbx
    0x22a37af: pop    r14
    0x22a37b1: pop    r15
    0x22a37b3: ret
    */
    xp2::unimplemented(0x22a3770);
}

// XP2 pending 0x22f2760
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f2760: mov    esi,esi
    0x22f2762: jmp    1e60670 <std::__1::vector<GameCore::Definition::Project_ResourceCost*, std::__1::allocator<GameCore::Definition::Project_ResourceCost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f2760);
}

// XP2 pending 0x22f2780
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::size() const {
    /* XP2 assembly
    0x22f2780: mov    rax,QWORD PTR [rdi+0x8]
    0x22f2784: sub    rax,QWORD PTR [rdi]
    0x22f2787: shr    rax,0x3
    0x22f278b: ret
    */
    xp2::unimplemented(0x22f2780);
}

// XP2 pending 0x22f2790
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::push_back(GameCore::Definition::Project_ResourceCost * value) {
    /* XP2 assembly
    0x22f2790: push   rax
    0x22f2791: mov    QWORD PTR [rsp],rsi
    0x22f2795: mov    rax,QWORD PTR [rdi+0x8]
    0x22f2799: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f279d: jae    22f27ad
    0x22f279f: mov    rcx,QWORD PTR [rsp]
    0x22f27a3: mov    QWORD PTR [rax],rcx
    0x22f27a6: add    QWORD PTR [rdi+0x8],0x8
    0x22f27ab: pop    rax
    0x22f27ac: ret
    0x22f27ad: mov    rsi,rsp
    0x22f27b0: call   1e01b60 <void std::__1::vector<GameCore::Definition::Project_ResourceCost*, std::__1::allocator<GameCore::Definition::Project_ResourceCost*> >::__emplace_back_slow_path<GameCore::Definition::Project_ResourceCost*>(GameCore::Definition::Project_ResourceCost*&&)@plt>
    0x22f27b5: pop    rax
    0x22f27b6: ret
    */
    xp2::unimplemented(0x22f2790);
}

// XP2 pending 0x285f670
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::begin() const {
    /* XP2 assembly
    0x285f670: mov    rax,QWORD PTR [rdi]
    0x285f673: ret
    */
    xp2::unimplemented(0x285f670);
}

// XP2 pending 0x285f680
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">>::end() const {
    /* XP2 assembly
    0x285f680: mov    rax,QWORD PTR [rdi+0x8]
    0x285f684: ret
    */
    xp2::unimplemented(0x285f680);
}

// XP2 pending 0x2247150
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247150: xorps  xmm0,xmm0
    0x2247153: movups XMMWORD PTR [rdi],xmm0
    0x2247156: mov    QWORD PTR [rdi+0x10],0x0
    0x224715e: ret
    */
    xp2::unimplemented(0x2247150);
}

// XP2 pending 0x2248570
DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248570: push   rbx
    0x2248571: mov    rbx,rdi
    0x2248574: call   1fa49f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::clear()@plt>
    0x2248579: mov    rdi,rbx
    0x224857c: pop    rbx
    0x224857d: jmp    1e2f9c0 <std::__1::__vector_base<GameCore::Definition::Project_YieldConversion*, std::__1::allocator<GameCore::Definition::Project_YieldConversion*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248570);
}

// XP2 pending 0x229b460
const GameCore::Definition::Project_YieldConversion * DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229b460: push   rbp
    0x229b461: push   r15
    0x229b463: push   r14
    0x229b465: push   rbx
    0x229b466: push   rax
    0x229b467: mov    r14d,esi
    0x229b46a: mov    rbp,QWORD PTR [rdi]
    0x229b46d: mov    r15,QWORD PTR [rdi+0x8]
    0x229b471: cmp    rbp,r15
    0x229b474: je     229b49a
    0x229b476: cs nop WORD PTR [rax+rax*1+0x0]
    0x229b480: mov    rbx,QWORD PTR [rbp+0x0]
    0x229b484: mov    rdi,rbx
    0x229b487: call   1e36bc0 <GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const@plt>
    0x229b48c: cmp    eax,r14d
    0x229b48f: je     229b49c
    0x229b491: add    rbp,0x8
    0x229b495: cmp    r15,rbp
    0x229b498: jne    229b480
    0x229b49a: xor    ebx,ebx
    0x229b49c: mov    rax,rbx
    0x229b49f: add    rsp,0x8
    0x229b4a3: pop    rbx
    0x229b4a4: pop    r14
    0x229b4a6: pop    r15
    0x229b4a8: pop    rbp
    0x229b4a9: ret
    */
    xp2::unimplemented(0x229b460);
}

// XP2 pending 0x229be30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::begin() {
    /* XP2 assembly
    0x229be30: mov    rax,QWORD PTR [rdi]
    0x229be33: ret
    */
    xp2::unimplemented(0x229be30);
}

// XP2 pending 0x229be40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::end() {
    /* XP2 assembly
    0x229be40: mov    rax,QWORD PTR [rdi+0x8]
    0x229be44: ret
    */
    xp2::unimplemented(0x229be40);
}

// XP2 pending 0x22a38c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::clear() {
    /* XP2 assembly
    0x22a38c0: push   r15
    0x22a38c2: push   r14
    0x22a38c4: push   rbx
    0x22a38c5: mov    r14,rdi
    0x22a38c8: mov    rbx,QWORD PTR [r14]
    0x22a38cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a38cf: cmp    rbx,r15
    0x22a38d2: je     22a38f7
    0x22a38d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a38e0: mov    rdi,QWORD PTR [rbx]
    0x22a38e3: test   rdi,rdi
    0x22a38e6: je     22a38ee
    0x22a38e8: mov    rax,QWORD PTR [rdi]
    0x22a38eb: call   QWORD PTR [rax+0x8]
    0x22a38ee: add    rbx,0x8
    0x22a38f2: cmp    r15,rbx
    0x22a38f5: jne    22a38e0
    0x22a38f7: mov    rax,QWORD PTR [r14]
    0x22a38fa: mov    QWORD PTR [r14+0x8],rax
    0x22a38fe: pop    rbx
    0x22a38ff: pop    r14
    0x22a3901: pop    r15
    0x22a3903: ret
    */
    xp2::unimplemented(0x22a38c0);
}

// XP2 pending 0x22f3aa0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f3aa0: mov    esi,esi
    0x22f3aa2: jmp    1f41d80 <std::__1::vector<GameCore::Definition::Project_YieldConversion*, std::__1::allocator<GameCore::Definition::Project_YieldConversion*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f3aa0);
}

// XP2 pending 0x22f3ac0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::size() const {
    /* XP2 assembly
    0x22f3ac0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3ac4: sub    rax,QWORD PTR [rdi]
    0x22f3ac7: shr    rax,0x3
    0x22f3acb: ret
    */
    xp2::unimplemented(0x22f3ac0);
}

// XP2 pending 0x22f3ad0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::push_back(GameCore::Definition::Project_YieldConversion * value) {
    /* XP2 assembly
    0x22f3ad0: push   rax
    0x22f3ad1: mov    QWORD PTR [rsp],rsi
    0x22f3ad5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3ad9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f3add: jae    22f3aed
    0x22f3adf: mov    rcx,QWORD PTR [rsp]
    0x22f3ae3: mov    QWORD PTR [rax],rcx
    0x22f3ae6: add    QWORD PTR [rdi+0x8],0x8
    0x22f3aeb: pop    rax
    0x22f3aec: ret
    0x22f3aed: mov    rsi,rsp
    0x22f3af0: call   1f09860 <void std::__1::vector<GameCore::Definition::Project_YieldConversion*, std::__1::allocator<GameCore::Definition::Project_YieldConversion*> >::__emplace_back_slow_path<GameCore::Definition::Project_YieldConversion*>(GameCore::Definition::Project_YieldConversion*&&)@plt>
    0x22f3af5: pop    rax
    0x22f3af6: ret
    */
    xp2::unimplemented(0x22f3ad0);
}

// XP2 pending 0x22471d0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::DefinitionCollection() {
    /* XP2 assembly
    0x22471d0: xorps  xmm0,xmm0
    0x22471d3: movups XMMWORD PTR [rdi],xmm0
    0x22471d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22471de: ret
    */
    xp2::unimplemented(0x22471d0);
}

// XP2 pending 0x2248470
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248470: push   rbx
    0x2248471: mov    rbx,rdi
    0x2248474: call   1ea1fd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::clear()@plt>
    0x2248479: mov    rdi,rbx
    0x224847c: pop    rbx
    0x224847d: jmp    1e18a80 <std::__1::__vector_base<GameCore::Definition::RandomAgendaCivicTag*, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248470);
}

// XP2 pending 0x22a3c40
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::clear() {
    /* XP2 assembly
    0x22a3c40: push   r15
    0x22a3c42: push   r14
    0x22a3c44: push   rbx
    0x22a3c45: mov    r14,rdi
    0x22a3c48: mov    rbx,QWORD PTR [r14]
    0x22a3c4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3c4f: cmp    rbx,r15
    0x22a3c52: je     22a3c77
    0x22a3c54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3c60: mov    rdi,QWORD PTR [rbx]
    0x22a3c63: test   rdi,rdi
    0x22a3c66: je     22a3c6e
    0x22a3c68: mov    rax,QWORD PTR [rdi]
    0x22a3c6b: call   QWORD PTR [rax+0x8]
    0x22a3c6e: add    rbx,0x8
    0x22a3c72: cmp    r15,rbx
    0x22a3c75: jne    22a3c60
    0x22a3c77: mov    rax,QWORD PTR [r14]
    0x22a3c7a: mov    QWORD PTR [r14+0x8],rax
    0x22a3c7e: pop    rbx
    0x22a3c7f: pop    r14
    0x22a3c81: pop    r15
    0x22a3c83: ret
    */
    xp2::unimplemented(0x22a3c40);
}

// XP2 pending 0x22f71a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f71a0: mov    esi,esi
    0x22f71a2: jmp    1f153a0 <std::__1::vector<GameCore::Definition::RandomAgendaCivicTag*, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f71a0);
}

// XP2 pending 0x22f71c0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::size() const {
    /* XP2 assembly
    0x22f71c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f71c4: sub    rax,QWORD PTR [rdi]
    0x22f71c7: shr    rax,0x3
    0x22f71cb: ret
    */
    xp2::unimplemented(0x22f71c0);
}

// XP2 pending 0x22f71d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::push_back(GameCore::Definition::RandomAgendaCivicTag * value) {
    /* XP2 assembly
    0x22f71d0: push   rax
    0x22f71d1: mov    QWORD PTR [rsp],rsi
    0x22f71d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f71d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f71dd: jae    22f71ed
    0x22f71df: mov    rcx,QWORD PTR [rsp]
    0x22f71e3: mov    QWORD PTR [rax],rcx
    0x22f71e6: add    QWORD PTR [rdi+0x8],0x8
    0x22f71eb: pop    rax
    0x22f71ec: ret
    0x22f71ed: mov    rsi,rsp
    0x22f71f0: call   1e7b4d0 <void std::__1::vector<GameCore::Definition::RandomAgendaCivicTag*, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgendaCivicTag*>(GameCore::Definition::RandomAgendaCivicTag*&&)@plt>
    0x22f71f5: pop    rax
    0x22f71f6: ret
    */
    xp2::unimplemented(0x22f71d0);
}

// XP2 pending 0x231d900
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::begin() {
    /* XP2 assembly
    0x231d900: mov    rax,QWORD PTR [rdi]
    0x231d903: ret
    */
    xp2::unimplemented(0x231d900);
}

// XP2 pending 0x231d910
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">>::end() {
    /* XP2 assembly
    0x231d910: mov    rax,QWORD PTR [rdi+0x8]
    0x231d914: ret
    */
    xp2::unimplemented(0x231d910);
}

// XP2 pending 0x22471e0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::DefinitionCollection() {
    /* XP2 assembly
    0x22471e0: xorps  xmm0,xmm0
    0x22471e3: movups XMMWORD PTR [rdi],xmm0
    0x22471e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22471ee: ret
    */
    xp2::unimplemented(0x22471e0);
}

// XP2 pending 0x2248450
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248450: push   rbx
    0x2248451: mov    rbx,rdi
    0x2248454: call   1f67080 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::clear()@plt>
    0x2248459: mov    rdi,rbx
    0x224845c: pop    rbx
    0x224845d: jmp    1f734c0 <std::__1::__vector_base<GameCore::Definition::RandomAgendaEraTag*, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248450);
}

// XP2 pending 0x22a3cb0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::clear() {
    /* XP2 assembly
    0x22a3cb0: push   r15
    0x22a3cb2: push   r14
    0x22a3cb4: push   rbx
    0x22a3cb5: mov    r14,rdi
    0x22a3cb8: mov    rbx,QWORD PTR [r14]
    0x22a3cbb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3cbf: cmp    rbx,r15
    0x22a3cc2: je     22a3ce7
    0x22a3cc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3cd0: mov    rdi,QWORD PTR [rbx]
    0x22a3cd3: test   rdi,rdi
    0x22a3cd6: je     22a3cde
    0x22a3cd8: mov    rax,QWORD PTR [rdi]
    0x22a3cdb: call   QWORD PTR [rax+0x8]
    0x22a3cde: add    rbx,0x8
    0x22a3ce2: cmp    r15,rbx
    0x22a3ce5: jne    22a3cd0
    0x22a3ce7: mov    rax,QWORD PTR [r14]
    0x22a3cea: mov    QWORD PTR [r14+0x8],rax
    0x22a3cee: pop    rbx
    0x22a3cef: pop    r14
    0x22a3cf1: pop    r15
    0x22a3cf3: ret
    */
    xp2::unimplemented(0x22a3cb0);
}

// XP2 pending 0x22f74a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f74a0: mov    esi,esi
    0x22f74a2: jmp    1fb4610 <std::__1::vector<GameCore::Definition::RandomAgendaEraTag*, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f74a0);
}

// XP2 pending 0x22f74c0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::size() const {
    /* XP2 assembly
    0x22f74c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f74c4: sub    rax,QWORD PTR [rdi]
    0x22f74c7: shr    rax,0x3
    0x22f74cb: ret
    */
    xp2::unimplemented(0x22f74c0);
}

// XP2 pending 0x22f74d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::push_back(GameCore::Definition::RandomAgendaEraTag * value) {
    /* XP2 assembly
    0x22f74d0: push   rax
    0x22f74d1: mov    QWORD PTR [rsp],rsi
    0x22f74d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f74d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f74dd: jae    22f74ed
    0x22f74df: mov    rcx,QWORD PTR [rsp]
    0x22f74e3: mov    QWORD PTR [rax],rcx
    0x22f74e6: add    QWORD PTR [rdi+0x8],0x8
    0x22f74eb: pop    rax
    0x22f74ec: ret
    0x22f74ed: mov    rsi,rsp
    0x22f74f0: call   1f56570 <void std::__1::vector<GameCore::Definition::RandomAgendaEraTag*, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgendaEraTag*>(GameCore::Definition::RandomAgendaEraTag*&&)@plt>
    0x22f74f5: pop    rax
    0x22f74f6: ret
    */
    xp2::unimplemented(0x22f74d0);
}

// XP2 pending 0x231d930
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::begin() {
    /* XP2 assembly
    0x231d930: mov    rax,QWORD PTR [rdi]
    0x231d933: ret
    */
    xp2::unimplemented(0x231d930);
}

// XP2 pending 0x231d940
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">>::end() {
    /* XP2 assembly
    0x231d940: mov    rax,QWORD PTR [rdi+0x8]
    0x231d944: ret
    */
    xp2::unimplemented(0x231d940);
}

// XP2 pending 0x2247220
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247220: xorps  xmm0,xmm0
    0x2247223: movups XMMWORD PTR [rdi],xmm0
    0x2247226: mov    QWORD PTR [rdi+0x10],0x0
    0x224722e: ret
    */
    xp2::unimplemented(0x2247220);
}

// XP2 pending 0x22483d0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22483d0: push   rbx
    0x22483d1: mov    rbx,rdi
    0x22483d4: call   1f54410 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::clear()@plt>
    0x22483d9: mov    rdi,rbx
    0x22483dc: pop    rbx
    0x22483dd: jmp    1f5ac40 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Damage*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22483d0);
}

// XP2 pending 0x229c800
const GameCore::Definition::RandomEvent_Damage * DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229c800: push   rbp
    0x229c801: push   r15
    0x229c803: push   r14
    0x229c805: push   rbx
    0x229c806: push   rax
    0x229c807: mov    r14d,esi
    0x229c80a: mov    rbp,QWORD PTR [rdi]
    0x229c80d: mov    r15,QWORD PTR [rdi+0x8]
    0x229c811: cmp    rbp,r15
    0x229c814: je     229c83a
    0x229c816: cs nop WORD PTR [rax+rax*1+0x0]
    0x229c820: mov    rbx,QWORD PTR [rbp+0x0]
    0x229c824: mov    rdi,rbx
    0x229c827: call   1ebee90 <GameCore::Definition::RandomEvent_Damage::GetDatabaseRowId() const@plt>
    0x229c82c: cmp    eax,r14d
    0x229c82f: je     229c83c
    0x229c831: add    rbp,0x8
    0x229c835: cmp    r15,rbp
    0x229c838: jne    229c820
    0x229c83a: xor    ebx,ebx
    0x229c83c: mov    rax,rbx
    0x229c83f: add    rsp,0x8
    0x229c843: pop    rbx
    0x229c844: pop    r14
    0x229c846: pop    r15
    0x229c848: pop    rbp
    0x229c849: ret
    */
    xp2::unimplemented(0x229c800);
}

// XP2 pending 0x229d9b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::begin() {
    /* XP2 assembly
    0x229d9b0: mov    rax,QWORD PTR [rdi]
    0x229d9b3: ret
    */
    xp2::unimplemented(0x229d9b0);
}

// XP2 pending 0x229d9c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::end() {
    /* XP2 assembly
    0x229d9c0: mov    rax,QWORD PTR [rdi+0x8]
    0x229d9c4: ret
    */
    xp2::unimplemented(0x229d9c0);
}

// XP2 pending 0x22a3e70
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::clear() {
    /* XP2 assembly
    0x22a3e70: push   r15
    0x22a3e72: push   r14
    0x22a3e74: push   rbx
    0x22a3e75: mov    r14,rdi
    0x22a3e78: mov    rbx,QWORD PTR [r14]
    0x22a3e7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3e7f: cmp    rbx,r15
    0x22a3e82: je     22a3ea7
    0x22a3e84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3e90: mov    rdi,QWORD PTR [rbx]
    0x22a3e93: test   rdi,rdi
    0x22a3e96: je     22a3e9e
    0x22a3e98: mov    rax,QWORD PTR [rdi]
    0x22a3e9b: call   QWORD PTR [rax+0x8]
    0x22a3e9e: add    rbx,0x8
    0x22a3ea2: cmp    r15,rbx
    0x22a3ea5: jne    22a3e90
    0x22a3ea7: mov    rax,QWORD PTR [r14]
    0x22a3eaa: mov    QWORD PTR [r14+0x8],rax
    0x22a3eae: pop    rbx
    0x22a3eaf: pop    r14
    0x22a3eb1: pop    r15
    0x22a3eb3: ret
    */
    xp2::unimplemented(0x22a3e70);
}

// XP2 pending 0x22f9030
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9030: mov    esi,esi
    0x22f9032: jmp    1f71b40 <std::__1::vector<GameCore::Definition::RandomEvent_Damage*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f9030);
}

// XP2 pending 0x22f9050
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::size() const {
    /* XP2 assembly
    0x22f9050: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9054: sub    rax,QWORD PTR [rdi]
    0x22f9057: shr    rax,0x3
    0x22f905b: ret
    */
    xp2::unimplemented(0x22f9050);
}

// XP2 pending 0x22f9060
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::push_back(GameCore::Definition::RandomEvent_Damage * value) {
    /* XP2 assembly
    0x22f9060: push   rax
    0x22f9061: mov    QWORD PTR [rsp],rsi
    0x22f9065: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9069: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f906d: jae    22f907d
    0x22f906f: mov    rcx,QWORD PTR [rsp]
    0x22f9073: mov    QWORD PTR [rax],rcx
    0x22f9076: add    QWORD PTR [rdi+0x8],0x8
    0x22f907b: pop    rax
    0x22f907c: ret
    0x22f907d: mov    rsi,rsp
    0x22f9080: call   1faf580 <void std::__1::vector<GameCore::Definition::RandomEvent_Damage*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Damage*>(GameCore::Definition::RandomEvent_Damage*&&)@plt>
    0x22f9085: pop    rax
    0x22f9086: ret
    */
    xp2::unimplemented(0x22f9060);
}

// XP2 pending 0x2247230
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247230: xorps  xmm0,xmm0
    0x2247233: movups XMMWORD PTR [rdi],xmm0
    0x2247236: mov    QWORD PTR [rdi+0x10],0x0
    0x224723e: ret
    */
    xp2::unimplemented(0x2247230);
}

// XP2 pending 0x22483b0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22483b0: push   rbx
    0x22483b1: mov    rbx,rdi
    0x22483b4: call   1ec4a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::clear()@plt>
    0x22483b9: mov    rdi,rbx
    0x22483bc: pop    rbx
    0x22483bd: jmp    1ec2fa0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_DamagedUnit*, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22483b0);
}

// XP2 pending 0x22a3ee0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::clear() {
    /* XP2 assembly
    0x22a3ee0: push   r15
    0x22a3ee2: push   r14
    0x22a3ee4: push   rbx
    0x22a3ee5: mov    r14,rdi
    0x22a3ee8: mov    rbx,QWORD PTR [r14]
    0x22a3eeb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3eef: cmp    rbx,r15
    0x22a3ef2: je     22a3f17
    0x22a3ef4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3f00: mov    rdi,QWORD PTR [rbx]
    0x22a3f03: test   rdi,rdi
    0x22a3f06: je     22a3f0e
    0x22a3f08: mov    rax,QWORD PTR [rdi]
    0x22a3f0b: call   QWORD PTR [rax+0x8]
    0x22a3f0e: add    rbx,0x8
    0x22a3f12: cmp    r15,rbx
    0x22a3f15: jne    22a3f00
    0x22a3f17: mov    rax,QWORD PTR [r14]
    0x22a3f1a: mov    QWORD PTR [r14+0x8],rax
    0x22a3f1e: pop    rbx
    0x22a3f1f: pop    r14
    0x22a3f21: pop    r15
    0x22a3f23: ret
    */
    xp2::unimplemented(0x22a3ee0);
}

// XP2 pending 0x22f9330
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9330: mov    esi,esi
    0x22f9332: jmp    1e2b4d0 <std::__1::vector<GameCore::Definition::RandomEvent_DamagedUnit*, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f9330);
}

// XP2 pending 0x22f9350
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::size() const {
    /* XP2 assembly
    0x22f9350: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9354: sub    rax,QWORD PTR [rdi]
    0x22f9357: shr    rax,0x3
    0x22f935b: ret
    */
    xp2::unimplemented(0x22f9350);
}

// XP2 pending 0x22f9360
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::push_back(GameCore::Definition::RandomEvent_DamagedUnit * value) {
    /* XP2 assembly
    0x22f9360: push   rax
    0x22f9361: mov    QWORD PTR [rsp],rsi
    0x22f9365: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9369: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f936d: jae    22f937d
    0x22f936f: mov    rcx,QWORD PTR [rsp]
    0x22f9373: mov    QWORD PTR [rax],rcx
    0x22f9376: add    QWORD PTR [rdi+0x8],0x8
    0x22f937b: pop    rax
    0x22f937c: ret
    0x22f937d: mov    rsi,rsp
    0x22f9380: call   1f806a0 <void std::__1::vector<GameCore::Definition::RandomEvent_DamagedUnit*, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_DamagedUnit*>(GameCore::Definition::RandomEvent_DamagedUnit*&&)@plt>
    0x22f9385: pop    rax
    0x22f9386: ret
    */
    xp2::unimplemented(0x22f9360);
}

// XP2 pending 0x231da30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::begin() {
    /* XP2 assembly
    0x231da30: mov    rax,QWORD PTR [rdi]
    0x231da33: ret
    */
    xp2::unimplemented(0x231da30);
}

// XP2 pending 0x231da40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::end() {
    /* XP2 assembly
    0x231da40: mov    rax,QWORD PTR [rdi+0x8]
    0x231da44: ret
    */
    xp2::unimplemented(0x231da40);
}

// XP2 pending 0x2a13930
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::begin() const {
    /* XP2 assembly
    0x2a13930: mov    rax,QWORD PTR [rdi]
    0x2a13933: ret
    */
    xp2::unimplemented(0x2a13930);
}

// XP2 pending 0x2a13940
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">>::end() const {
    /* XP2 assembly
    0x2a13940: mov    rax,QWORD PTR [rdi+0x8]
    0x2a13944: ret
    */
    xp2::unimplemented(0x2a13940);
}

// XP2 pending 0x2247240
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247240: xorps  xmm0,xmm0
    0x2247243: movups XMMWORD PTR [rdi],xmm0
    0x2247246: mov    QWORD PTR [rdi+0x10],0x0
    0x224724e: ret
    */
    xp2::unimplemented(0x2247240);
}

// XP2 pending 0x2248390
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248390: push   rbx
    0x2248391: mov    rbx,rdi
    0x2248394: call   1e82180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::clear()@plt>
    0x2248399: mov    rdi,rbx
    0x224839c: pop    rbx
    0x224839d: jmp    1e27d20 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Feature*, std::__1::allocator<GameCore::Definition::RandomEvent_Feature*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248390);
}

// XP2 pending 0x22a3f50
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::clear() {
    /* XP2 assembly
    0x22a3f50: push   r15
    0x22a3f52: push   r14
    0x22a3f54: push   rbx
    0x22a3f55: mov    r14,rdi
    0x22a3f58: mov    rbx,QWORD PTR [r14]
    0x22a3f5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3f5f: cmp    rbx,r15
    0x22a3f62: je     22a3f87
    0x22a3f64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3f70: mov    rdi,QWORD PTR [rbx]
    0x22a3f73: test   rdi,rdi
    0x22a3f76: je     22a3f7e
    0x22a3f78: mov    rax,QWORD PTR [rdi]
    0x22a3f7b: call   QWORD PTR [rax+0x8]
    0x22a3f7e: add    rbx,0x8
    0x22a3f82: cmp    r15,rbx
    0x22a3f85: jne    22a3f70
    0x22a3f87: mov    rax,QWORD PTR [r14]
    0x22a3f8a: mov    QWORD PTR [r14+0x8],rax
    0x22a3f8e: pop    rbx
    0x22a3f8f: pop    r14
    0x22a3f91: pop    r15
    0x22a3f93: ret
    */
    xp2::unimplemented(0x22a3f50);
}

// XP2 pending 0x22f9630
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9630: mov    esi,esi
    0x22f9632: jmp    1f317f0 <std::__1::vector<GameCore::Definition::RandomEvent_Feature*, std::__1::allocator<GameCore::Definition::RandomEvent_Feature*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f9630);
}

// XP2 pending 0x22f9650
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::size() const {
    /* XP2 assembly
    0x22f9650: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9654: sub    rax,QWORD PTR [rdi]
    0x22f9657: shr    rax,0x3
    0x22f965b: ret
    */
    xp2::unimplemented(0x22f9650);
}

// XP2 pending 0x22f9660
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::push_back(GameCore::Definition::RandomEvent_Feature * value) {
    /* XP2 assembly
    0x22f9660: push   rax
    0x22f9661: mov    QWORD PTR [rsp],rsi
    0x22f9665: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9669: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f966d: jae    22f967d
    0x22f966f: mov    rcx,QWORD PTR [rsp]
    0x22f9673: mov    QWORD PTR [rax],rcx
    0x22f9676: add    QWORD PTR [rdi+0x8],0x8
    0x22f967b: pop    rax
    0x22f967c: ret
    0x22f967d: mov    rsi,rsp
    0x22f9680: call   1e8adc0 <void std::__1::vector<GameCore::Definition::RandomEvent_Feature*, std::__1::allocator<GameCore::Definition::RandomEvent_Feature*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Feature*>(GameCore::Definition::RandomEvent_Feature*&&)@plt>
    0x22f9685: pop    rax
    0x22f9686: ret
    */
    xp2::unimplemented(0x22f9660);
}

// XP2 pending 0x231da60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::begin() {
    /* XP2 assembly
    0x231da60: mov    rax,QWORD PTR [rdi]
    0x231da63: ret
    */
    xp2::unimplemented(0x231da60);
}

// XP2 pending 0x231da70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::end() {
    /* XP2 assembly
    0x231da70: mov    rax,QWORD PTR [rdi+0x8]
    0x231da74: ret
    */
    xp2::unimplemented(0x231da70);
}

// XP2 pending 0x29749b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::begin() const {
    /* XP2 assembly
    0x29749b0: mov    rax,QWORD PTR [rdi]
    0x29749b3: ret
    */
    xp2::unimplemented(0x29749b0);
}

// XP2 pending 0x29749c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">>::end() const {
    /* XP2 assembly
    0x29749c0: mov    rax,QWORD PTR [rdi+0x8]
    0x29749c4: ret
    */
    xp2::unimplemented(0x29749c0);
}

// XP2 pending 0x2247250
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247250: xorps  xmm0,xmm0
    0x2247253: movups XMMWORD PTR [rdi],xmm0
    0x2247256: mov    QWORD PTR [rdi+0x10],0x0
    0x224725e: ret
    */
    xp2::unimplemented(0x2247250);
}

// XP2 pending 0x2248370
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248370: push   rbx
    0x2248371: mov    rbx,rdi
    0x2248374: call   1f18ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::clear()@plt>
    0x2248379: mov    rdi,rbx
    0x224837c: pop    rbx
    0x224837d: jmp    1e3f990 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Frequency*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248370);
}

// XP2 pending 0x229cb80
const GameCore::Definition::RandomEvent_Frequency * DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229cb80: push   rbp
    0x229cb81: push   r15
    0x229cb83: push   r14
    0x229cb85: push   rbx
    0x229cb86: push   rax
    0x229cb87: mov    r14d,esi
    0x229cb8a: mov    rbp,QWORD PTR [rdi]
    0x229cb8d: mov    r15,QWORD PTR [rdi+0x8]
    0x229cb91: cmp    rbp,r15
    0x229cb94: je     229cbba
    0x229cb96: cs nop WORD PTR [rax+rax*1+0x0]
    0x229cba0: mov    rbx,QWORD PTR [rbp+0x0]
    0x229cba4: mov    rdi,rbx
    0x229cba7: call   1e34870 <GameCore::Definition::RandomEvent_Frequency::GetDatabaseRowId() const@plt>
    0x229cbac: cmp    eax,r14d
    0x229cbaf: je     229cbbc
    0x229cbb1: add    rbp,0x8
    0x229cbb5: cmp    r15,rbp
    0x229cbb8: jne    229cba0
    0x229cbba: xor    ebx,ebx
    0x229cbbc: mov    rax,rbx
    0x229cbbf: add    rsp,0x8
    0x229cbc3: pop    rbx
    0x229cbc4: pop    r14
    0x229cbc6: pop    r15
    0x229cbc8: pop    rbp
    0x229cbc9: ret
    */
    xp2::unimplemented(0x229cb80);
}

// XP2 pending 0x22a3fc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::clear() {
    /* XP2 assembly
    0x22a3fc0: push   r15
    0x22a3fc2: push   r14
    0x22a3fc4: push   rbx
    0x22a3fc5: mov    r14,rdi
    0x22a3fc8: mov    rbx,QWORD PTR [r14]
    0x22a3fcb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3fcf: cmp    rbx,r15
    0x22a3fd2: je     22a3ff7
    0x22a3fd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3fe0: mov    rdi,QWORD PTR [rbx]
    0x22a3fe3: test   rdi,rdi
    0x22a3fe6: je     22a3fee
    0x22a3fe8: mov    rax,QWORD PTR [rdi]
    0x22a3feb: call   QWORD PTR [rax+0x8]
    0x22a3fee: add    rbx,0x8
    0x22a3ff2: cmp    r15,rbx
    0x22a3ff5: jne    22a3fe0
    0x22a3ff7: mov    rax,QWORD PTR [r14]
    0x22a3ffa: mov    QWORD PTR [r14+0x8],rax
    0x22a3ffe: pop    rbx
    0x22a3fff: pop    r14
    0x22a4001: pop    r15
    0x22a4003: ret
    */
    xp2::unimplemented(0x22a3fc0);
}

// XP2 pending 0x22f9930
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9930: mov    esi,esi
    0x22f9932: jmp    1f47890 <std::__1::vector<GameCore::Definition::RandomEvent_Frequency*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f9930);
}

// XP2 pending 0x22f9950
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::size() const {
    /* XP2 assembly
    0x22f9950: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9954: sub    rax,QWORD PTR [rdi]
    0x22f9957: shr    rax,0x3
    0x22f995b: ret
    */
    xp2::unimplemented(0x22f9950);
}

// XP2 pending 0x22f9960
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::push_back(GameCore::Definition::RandomEvent_Frequency * value) {
    /* XP2 assembly
    0x22f9960: push   rax
    0x22f9961: mov    QWORD PTR [rsp],rsi
    0x22f9965: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9969: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f996d: jae    22f997d
    0x22f996f: mov    rcx,QWORD PTR [rsp]
    0x22f9973: mov    QWORD PTR [rax],rcx
    0x22f9976: add    QWORD PTR [rdi+0x8],0x8
    0x22f997b: pop    rax
    0x22f997c: ret
    0x22f997d: mov    rsi,rsp
    0x22f9980: call   1f4e750 <void std::__1::vector<GameCore::Definition::RandomEvent_Frequency*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Frequency*>(GameCore::Definition::RandomEvent_Frequency*&&)@plt>
    0x22f9985: pop    rax
    0x22f9986: ret
    */
    xp2::unimplemented(0x22f9960);
}

// XP2 pending 0x231da90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::begin() {
    /* XP2 assembly
    0x231da90: mov    rax,QWORD PTR [rdi]
    0x231da93: ret
    */
    xp2::unimplemented(0x231da90);
}

// XP2 pending 0x231daa0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::end() {
    /* XP2 assembly
    0x231daa0: mov    rax,QWORD PTR [rdi+0x8]
    0x231daa4: ret
    */
    xp2::unimplemented(0x231daa0);
}

// XP2 pending 0x2247260
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247260: xorps  xmm0,xmm0
    0x2247263: movups XMMWORD PTR [rdi],xmm0
    0x2247266: mov    QWORD PTR [rdi+0x10],0x0
    0x224726e: ret
    */
    xp2::unimplemented(0x2247260);
}

// XP2 pending 0x2248350
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248350: push   rbx
    0x2248351: mov    rbx,rdi
    0x2248354: call   1fa5540 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::clear()@plt>
    0x2248359: mov    rdi,rbx
    0x224835c: pop    rbx
    0x224835d: jmp    1f66a20 <std::__1::__vector_base<GameCore::Definition::RandomEvent_ImprovementPlacement*, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248350);
}

// XP2 pending 0x22a4030
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::clear() {
    /* XP2 assembly
    0x22a4030: push   r15
    0x22a4032: push   r14
    0x22a4034: push   rbx
    0x22a4035: mov    r14,rdi
    0x22a4038: mov    rbx,QWORD PTR [r14]
    0x22a403b: mov    r15,QWORD PTR [r14+0x8]
    0x22a403f: cmp    rbx,r15
    0x22a4042: je     22a4067
    0x22a4044: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4050: mov    rdi,QWORD PTR [rbx]
    0x22a4053: test   rdi,rdi
    0x22a4056: je     22a405e
    0x22a4058: mov    rax,QWORD PTR [rdi]
    0x22a405b: call   QWORD PTR [rax+0x8]
    0x22a405e: add    rbx,0x8
    0x22a4062: cmp    r15,rbx
    0x22a4065: jne    22a4050
    0x22a4067: mov    rax,QWORD PTR [r14]
    0x22a406a: mov    QWORD PTR [r14+0x8],rax
    0x22a406e: pop    rbx
    0x22a406f: pop    r14
    0x22a4071: pop    r15
    0x22a4073: ret
    */
    xp2::unimplemented(0x22a4030);
}

// XP2 pending 0x22f9c30
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9c30: mov    esi,esi
    0x22f9c32: jmp    1f81580 <std::__1::vector<GameCore::Definition::RandomEvent_ImprovementPlacement*, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f9c30);
}

// XP2 pending 0x22f9c50
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::size() const {
    /* XP2 assembly
    0x22f9c50: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9c54: sub    rax,QWORD PTR [rdi]
    0x22f9c57: shr    rax,0x3
    0x22f9c5b: ret
    */
    xp2::unimplemented(0x22f9c50);
}

// XP2 pending 0x22f9c60
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::push_back(GameCore::Definition::RandomEvent_ImprovementPlacement * value) {
    /* XP2 assembly
    0x22f9c60: push   rax
    0x22f9c61: mov    QWORD PTR [rsp],rsi
    0x22f9c65: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9c69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f9c6d: jae    22f9c7d
    0x22f9c6f: mov    rcx,QWORD PTR [rsp]
    0x22f9c73: mov    QWORD PTR [rax],rcx
    0x22f9c76: add    QWORD PTR [rdi+0x8],0x8
    0x22f9c7b: pop    rax
    0x22f9c7c: ret
    0x22f9c7d: mov    rsi,rsp
    0x22f9c80: call   1fb6ea0 <void std::__1::vector<GameCore::Definition::RandomEvent_ImprovementPlacement*, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_ImprovementPlacement*>(GameCore::Definition::RandomEvent_ImprovementPlacement*&&)@plt>
    0x22f9c85: pop    rax
    0x22f9c86: ret
    */
    xp2::unimplemented(0x22f9c60);
}

// XP2 pending 0x231dac0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::begin() {
    /* XP2 assembly
    0x231dac0: mov    rax,QWORD PTR [rdi]
    0x231dac3: ret
    */
    xp2::unimplemented(0x231dac0);
}

// XP2 pending 0x231dad0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::end() {
    /* XP2 assembly
    0x231dad0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dad4: ret
    */
    xp2::unimplemented(0x231dad0);
}

// XP2 pending 0x2974e20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::begin() const {
    /* XP2 assembly
    0x2974e20: mov    rax,QWORD PTR [rdi]
    0x2974e23: ret
    */
    xp2::unimplemented(0x2974e20);
}

// XP2 pending 0x2974e30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">>::end() const {
    /* XP2 assembly
    0x2974e30: mov    rax,QWORD PTR [rdi+0x8]
    0x2974e34: ret
    */
    xp2::unimplemented(0x2974e30);
}

// XP2 pending 0x2247270
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247270: xorps  xmm0,xmm0
    0x2247273: movups XMMWORD PTR [rdi],xmm0
    0x2247276: mov    QWORD PTR [rdi+0x10],0x0
    0x224727e: ret
    */
    xp2::unimplemented(0x2247270);
}

// XP2 pending 0x2248330
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248330: push   rbx
    0x2248331: mov    rbx,rdi
    0x2248334: call   1e11640 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::clear()@plt>
    0x2248339: mov    rdi,rbx
    0x224833c: pop    rbx
    0x224833d: jmp    1ede500 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Notification*, std::__1::allocator<GameCore::Definition::RandomEvent_Notification*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248330);
}

// XP2 pending 0x22a40a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::clear() {
    /* XP2 assembly
    0x22a40a0: push   r15
    0x22a40a2: push   r14
    0x22a40a4: push   rbx
    0x22a40a5: mov    r14,rdi
    0x22a40a8: mov    rbx,QWORD PTR [r14]
    0x22a40ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a40af: cmp    rbx,r15
    0x22a40b2: je     22a40d7
    0x22a40b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a40c0: mov    rdi,QWORD PTR [rbx]
    0x22a40c3: test   rdi,rdi
    0x22a40c6: je     22a40ce
    0x22a40c8: mov    rax,QWORD PTR [rdi]
    0x22a40cb: call   QWORD PTR [rax+0x8]
    0x22a40ce: add    rbx,0x8
    0x22a40d2: cmp    r15,rbx
    0x22a40d5: jne    22a40c0
    0x22a40d7: mov    rax,QWORD PTR [r14]
    0x22a40da: mov    QWORD PTR [r14+0x8],rax
    0x22a40de: pop    rbx
    0x22a40df: pop    r14
    0x22a40e1: pop    r15
    0x22a40e3: ret
    */
    xp2::unimplemented(0x22a40a0);
}

// XP2 pending 0x22f9f30
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9f30: mov    esi,esi
    0x22f9f32: jmp    1f38080 <std::__1::vector<GameCore::Definition::RandomEvent_Notification*, std::__1::allocator<GameCore::Definition::RandomEvent_Notification*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22f9f30);
}

// XP2 pending 0x22f9f50
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::size() const {
    /* XP2 assembly
    0x22f9f50: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9f54: sub    rax,QWORD PTR [rdi]
    0x22f9f57: shr    rax,0x3
    0x22f9f5b: ret
    */
    xp2::unimplemented(0x22f9f50);
}

// XP2 pending 0x22f9f60
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::push_back(GameCore::Definition::RandomEvent_Notification * value) {
    /* XP2 assembly
    0x22f9f60: push   rax
    0x22f9f61: mov    QWORD PTR [rsp],rsi
    0x22f9f65: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9f69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f9f6d: jae    22f9f7d
    0x22f9f6f: mov    rcx,QWORD PTR [rsp]
    0x22f9f73: mov    QWORD PTR [rax],rcx
    0x22f9f76: add    QWORD PTR [rdi+0x8],0x8
    0x22f9f7b: pop    rax
    0x22f9f7c: ret
    0x22f9f7d: mov    rsi,rsp
    0x22f9f80: call   1e81090 <void std::__1::vector<GameCore::Definition::RandomEvent_Notification*, std::__1::allocator<GameCore::Definition::RandomEvent_Notification*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Notification*>(GameCore::Definition::RandomEvent_Notification*&&)@plt>
    0x22f9f85: pop    rax
    0x22f9f86: ret
    */
    xp2::unimplemented(0x22f9f60);
}

// XP2 pending 0x231daf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::begin() {
    /* XP2 assembly
    0x231daf0: mov    rax,QWORD PTR [rdi]
    0x231daf3: ret
    */
    xp2::unimplemented(0x231daf0);
}

// XP2 pending 0x231db00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::end() {
    /* XP2 assembly
    0x231db00: mov    rax,QWORD PTR [rdi+0x8]
    0x231db04: ret
    */
    xp2::unimplemented(0x231db00);
}

// XP2 pending 0x2974c60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::begin() const {
    /* XP2 assembly
    0x2974c60: mov    rax,QWORD PTR [rdi]
    0x2974c63: ret
    */
    xp2::unimplemented(0x2974c60);
}

// XP2 pending 0x2974c70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">>::end() const {
    /* XP2 assembly
    0x2974c70: mov    rax,QWORD PTR [rdi+0x8]
    0x2974c74: ret
    */
    xp2::unimplemented(0x2974c70);
}

// XP2 pending 0x2247280
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247280: xorps  xmm0,xmm0
    0x2247283: movups XMMWORD PTR [rdi],xmm0
    0x2247286: mov    QWORD PTR [rdi+0x10],0x0
    0x224728e: ret
    */
    xp2::unimplemented(0x2247280);
}

// XP2 pending 0x2248310
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248310: push   rbx
    0x2248311: mov    rbx,rdi
    0x2248314: call   1f19a90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::clear()@plt>
    0x2248319: mov    rdi,rbx
    0x224831c: pop    rbx
    0x224831d: jmp    1f00dd0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedBuilding*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248310);
}

// XP2 pending 0x22a4110
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::clear() {
    /* XP2 assembly
    0x22a4110: push   r15
    0x22a4112: push   r14
    0x22a4114: push   rbx
    0x22a4115: mov    r14,rdi
    0x22a4118: mov    rbx,QWORD PTR [r14]
    0x22a411b: mov    r15,QWORD PTR [r14+0x8]
    0x22a411f: cmp    rbx,r15
    0x22a4122: je     22a4147
    0x22a4124: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4130: mov    rdi,QWORD PTR [rbx]
    0x22a4133: test   rdi,rdi
    0x22a4136: je     22a413e
    0x22a4138: mov    rax,QWORD PTR [rdi]
    0x22a413b: call   QWORD PTR [rax+0x8]
    0x22a413e: add    rbx,0x8
    0x22a4142: cmp    r15,rbx
    0x22a4145: jne    22a4130
    0x22a4147: mov    rax,QWORD PTR [r14]
    0x22a414a: mov    QWORD PTR [r14+0x8],rax
    0x22a414e: pop    rbx
    0x22a414f: pop    r14
    0x22a4151: pop    r15
    0x22a4153: ret
    */
    xp2::unimplemented(0x22a4110);
}

// XP2 pending 0x22fa230
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fa230: mov    esi,esi
    0x22fa232: jmp    1f40c80 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedBuilding*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fa230);
}

// XP2 pending 0x22fa250
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::size() const {
    /* XP2 assembly
    0x22fa250: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa254: sub    rax,QWORD PTR [rdi]
    0x22fa257: shr    rax,0x3
    0x22fa25b: ret
    */
    xp2::unimplemented(0x22fa250);
}

// XP2 pending 0x22fa260
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::push_back(GameCore::Definition::RandomEvent_PillagedBuilding * value) {
    /* XP2 assembly
    0x22fa260: push   rax
    0x22fa261: mov    QWORD PTR [rsp],rsi
    0x22fa265: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa269: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fa26d: jae    22fa27d
    0x22fa26f: mov    rcx,QWORD PTR [rsp]
    0x22fa273: mov    QWORD PTR [rax],rcx
    0x22fa276: add    QWORD PTR [rdi+0x8],0x8
    0x22fa27b: pop    rax
    0x22fa27c: ret
    0x22fa27d: mov    rsi,rsp
    0x22fa280: call   1f8edc0 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedBuilding*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedBuilding*>(GameCore::Definition::RandomEvent_PillagedBuilding*&&)@plt>
    0x22fa285: pop    rax
    0x22fa286: ret
    */
    xp2::unimplemented(0x22fa260);
}

// XP2 pending 0x231db20
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::begin() {
    /* XP2 assembly
    0x231db20: mov    rax,QWORD PTR [rdi]
    0x231db23: ret
    */
    xp2::unimplemented(0x231db20);
}

// XP2 pending 0x231db30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::end() {
    /* XP2 assembly
    0x231db30: mov    rax,QWORD PTR [rdi+0x8]
    0x231db34: ret
    */
    xp2::unimplemented(0x231db30);
}

// XP2 pending 0x2a138f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::begin() const {
    /* XP2 assembly
    0x2a138f0: mov    rax,QWORD PTR [rdi]
    0x2a138f3: ret
    */
    xp2::unimplemented(0x2a138f0);
}

// XP2 pending 0x2a13900
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">>::end() const {
    /* XP2 assembly
    0x2a13900: mov    rax,QWORD PTR [rdi+0x8]
    0x2a13904: ret
    */
    xp2::unimplemented(0x2a13900);
}

// XP2 pending 0x2247290
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247290: xorps  xmm0,xmm0
    0x2247293: movups XMMWORD PTR [rdi],xmm0
    0x2247296: mov    QWORD PTR [rdi+0x10],0x0
    0x224729e: ret
    */
    xp2::unimplemented(0x2247290);
}

// XP2 pending 0x22482f0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22482f0: push   rbx
    0x22482f1: mov    rbx,rdi
    0x22482f4: call   1e10be0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::clear()@plt>
    0x22482f9: mov    rdi,rbx
    0x22482fc: pop    rbx
    0x22482fd: jmp    1f7e7a0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedDistrict*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22482f0);
}

// XP2 pending 0x22a4180
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::clear() {
    /* XP2 assembly
    0x22a4180: push   r15
    0x22a4182: push   r14
    0x22a4184: push   rbx
    0x22a4185: mov    r14,rdi
    0x22a4188: mov    rbx,QWORD PTR [r14]
    0x22a418b: mov    r15,QWORD PTR [r14+0x8]
    0x22a418f: cmp    rbx,r15
    0x22a4192: je     22a41b7
    0x22a4194: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a41a0: mov    rdi,QWORD PTR [rbx]
    0x22a41a3: test   rdi,rdi
    0x22a41a6: je     22a41ae
    0x22a41a8: mov    rax,QWORD PTR [rdi]
    0x22a41ab: call   QWORD PTR [rax+0x8]
    0x22a41ae: add    rbx,0x8
    0x22a41b2: cmp    r15,rbx
    0x22a41b5: jne    22a41a0
    0x22a41b7: mov    rax,QWORD PTR [r14]
    0x22a41ba: mov    QWORD PTR [r14+0x8],rax
    0x22a41be: pop    rbx
    0x22a41bf: pop    r14
    0x22a41c1: pop    r15
    0x22a41c3: ret
    */
    xp2::unimplemented(0x22a4180);
}

// XP2 pending 0x22fa530
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fa530: mov    esi,esi
    0x22fa532: jmp    1ea4040 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedDistrict*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fa530);
}

// XP2 pending 0x22fa550
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::size() const {
    /* XP2 assembly
    0x22fa550: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa554: sub    rax,QWORD PTR [rdi]
    0x22fa557: shr    rax,0x3
    0x22fa55b: ret
    */
    xp2::unimplemented(0x22fa550);
}

// XP2 pending 0x22fa560
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::push_back(GameCore::Definition::RandomEvent_PillagedDistrict * value) {
    /* XP2 assembly
    0x22fa560: push   rax
    0x22fa561: mov    QWORD PTR [rsp],rsi
    0x22fa565: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa569: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fa56d: jae    22fa57d
    0x22fa56f: mov    rcx,QWORD PTR [rsp]
    0x22fa573: mov    QWORD PTR [rax],rcx
    0x22fa576: add    QWORD PTR [rdi+0x8],0x8
    0x22fa57b: pop    rax
    0x22fa57c: ret
    0x22fa57d: mov    rsi,rsp
    0x22fa580: call   1f5f050 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedDistrict*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedDistrict*>(GameCore::Definition::RandomEvent_PillagedDistrict*&&)@plt>
    0x22fa585: pop    rax
    0x22fa586: ret
    */
    xp2::unimplemented(0x22fa560);
}

// XP2 pending 0x231db50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::begin() {
    /* XP2 assembly
    0x231db50: mov    rax,QWORD PTR [rdi]
    0x231db53: ret
    */
    xp2::unimplemented(0x231db50);
}

// XP2 pending 0x231db60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::end() {
    /* XP2 assembly
    0x231db60: mov    rax,QWORD PTR [rdi+0x8]
    0x231db64: ret
    */
    xp2::unimplemented(0x231db60);
}

// XP2 pending 0x2a138b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::begin() const {
    /* XP2 assembly
    0x2a138b0: mov    rax,QWORD PTR [rdi]
    0x2a138b3: ret
    */
    xp2::unimplemented(0x2a138b0);
}

// XP2 pending 0x2a138c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">>::end() const {
    /* XP2 assembly
    0x2a138c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a138c4: ret
    */
    xp2::unimplemented(0x2a138c0);
}

// XP2 pending 0x22472a0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::DefinitionCollection() {
    /* XP2 assembly
    0x22472a0: xorps  xmm0,xmm0
    0x22472a3: movups XMMWORD PTR [rdi],xmm0
    0x22472a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22472ae: ret
    */
    xp2::unimplemented(0x22472a0);
}

// XP2 pending 0x22482d0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22482d0: push   rbx
    0x22482d1: mov    rbx,rdi
    0x22482d4: call   1e5b870 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::clear()@plt>
    0x22482d9: mov    rdi,rbx
    0x22482dc: pop    rbx
    0x22482dd: jmp    1ea29e0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedImprovement*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22482d0);
}

// XP2 pending 0x229cf30
const GameCore::Definition::RandomEvent_PillagedImprovement * DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229cf30: push   rbp
    0x229cf31: push   r15
    0x229cf33: push   r14
    0x229cf35: push   rbx
    0x229cf36: push   rax
    0x229cf37: mov    r14d,esi
    0x229cf3a: mov    rbp,QWORD PTR [rdi]
    0x229cf3d: mov    r15,QWORD PTR [rdi+0x8]
    0x229cf41: cmp    rbp,r15
    0x229cf44: je     229cf6a
    0x229cf46: cs nop WORD PTR [rax+rax*1+0x0]
    0x229cf50: mov    rbx,QWORD PTR [rbp+0x0]
    0x229cf54: mov    rdi,rbx
    0x229cf57: call   1e3e510 <GameCore::Definition::RandomEvent_PillagedImprovement::GetDatabaseRowId() const@plt>
    0x229cf5c: cmp    eax,r14d
    0x229cf5f: je     229cf6c
    0x229cf61: add    rbp,0x8
    0x229cf65: cmp    r15,rbp
    0x229cf68: jne    229cf50
    0x229cf6a: xor    ebx,ebx
    0x229cf6c: mov    rax,rbx
    0x229cf6f: add    rsp,0x8
    0x229cf73: pop    rbx
    0x229cf74: pop    r14
    0x229cf76: pop    r15
    0x229cf78: pop    rbp
    0x229cf79: ret
    */
    xp2::unimplemented(0x229cf30);
}

// XP2 pending 0x22a41f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::clear() {
    /* XP2 assembly
    0x22a41f0: push   r15
    0x22a41f2: push   r14
    0x22a41f4: push   rbx
    0x22a41f5: mov    r14,rdi
    0x22a41f8: mov    rbx,QWORD PTR [r14]
    0x22a41fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a41ff: cmp    rbx,r15
    0x22a4202: je     22a4227
    0x22a4204: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4210: mov    rdi,QWORD PTR [rbx]
    0x22a4213: test   rdi,rdi
    0x22a4216: je     22a421e
    0x22a4218: mov    rax,QWORD PTR [rdi]
    0x22a421b: call   QWORD PTR [rax+0x8]
    0x22a421e: add    rbx,0x8
    0x22a4222: cmp    r15,rbx
    0x22a4225: jne    22a4210
    0x22a4227: mov    rax,QWORD PTR [r14]
    0x22a422a: mov    QWORD PTR [r14+0x8],rax
    0x22a422e: pop    rbx
    0x22a422f: pop    r14
    0x22a4231: pop    r15
    0x22a4233: ret
    */
    xp2::unimplemented(0x22a41f0);
}

// XP2 pending 0x22fa830
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fa830: mov    esi,esi
    0x22fa832: jmp    1e55480 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fa830);
}

// XP2 pending 0x22fa850
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::size() const {
    /* XP2 assembly
    0x22fa850: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa854: sub    rax,QWORD PTR [rdi]
    0x22fa857: shr    rax,0x3
    0x22fa85b: ret
    */
    xp2::unimplemented(0x22fa850);
}

// XP2 pending 0x22fa860
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::push_back(GameCore::Definition::RandomEvent_PillagedImprovement * value) {
    /* XP2 assembly
    0x22fa860: push   rax
    0x22fa861: mov    QWORD PTR [rsp],rsi
    0x22fa865: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa869: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fa86d: jae    22fa87d
    0x22fa86f: mov    rcx,QWORD PTR [rsp]
    0x22fa873: mov    QWORD PTR [rax],rcx
    0x22fa876: add    QWORD PTR [rdi+0x8],0x8
    0x22fa87b: pop    rax
    0x22fa87c: ret
    0x22fa87d: mov    rsi,rsp
    0x22fa880: call   1f7c2b0 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedImprovement*>(GameCore::Definition::RandomEvent_PillagedImprovement*&&)@plt>
    0x22fa885: pop    rax
    0x22fa886: ret
    */
    xp2::unimplemented(0x22fa860);
}

// XP2 pending 0x231db80
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::begin() {
    /* XP2 assembly
    0x231db80: mov    rax,QWORD PTR [rdi]
    0x231db83: ret
    */
    xp2::unimplemented(0x231db80);
}

// XP2 pending 0x231db90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::end() {
    /* XP2 assembly
    0x231db90: mov    rax,QWORD PTR [rdi+0x8]
    0x231db94: ret
    */
    xp2::unimplemented(0x231db90);
}

// XP2 pending 0x22472b0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::DefinitionCollection() {
    /* XP2 assembly
    0x22472b0: xorps  xmm0,xmm0
    0x22472b3: movups XMMWORD PTR [rdi],xmm0
    0x22472b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22472be: ret
    */
    xp2::unimplemented(0x22472b0);
}

// XP2 pending 0x22482b0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22482b0: push   rbx
    0x22482b1: mov    rbx,rdi
    0x22482b4: call   1e0d300 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::clear()@plt>
    0x22482b9: mov    rdi,rbx
    0x22482bc: pop    rbx
    0x22482bd: jmp    1ef0380 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Terrain*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22482b0);
}

// XP2 pending 0x229d2b0
const GameCore::Definition::RandomEvent_Terrain * DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229d2b0: push   rbp
    0x229d2b1: push   r15
    0x229d2b3: push   r14
    0x229d2b5: push   rbx
    0x229d2b6: push   rax
    0x229d2b7: mov    r14d,esi
    0x229d2ba: mov    rbp,QWORD PTR [rdi]
    0x229d2bd: mov    r15,QWORD PTR [rdi+0x8]
    0x229d2c1: cmp    rbp,r15
    0x229d2c4: je     229d2ea
    0x229d2c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x229d2d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x229d2d4: mov    rdi,rbx
    0x229d2d7: call   1eae400 <GameCore::Definition::RandomEvent_Terrain::GetDatabaseRowId() const@plt>
    0x229d2dc: cmp    eax,r14d
    0x229d2df: je     229d2ec
    0x229d2e1: add    rbp,0x8
    0x229d2e5: cmp    r15,rbp
    0x229d2e8: jne    229d2d0
    0x229d2ea: xor    ebx,ebx
    0x229d2ec: mov    rax,rbx
    0x229d2ef: add    rsp,0x8
    0x229d2f3: pop    rbx
    0x229d2f4: pop    r14
    0x229d2f6: pop    r15
    0x229d2f8: pop    rbp
    0x229d2f9: ret
    */
    xp2::unimplemented(0x229d2b0);
}

// XP2 pending 0x22a4260
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::clear() {
    /* XP2 assembly
    0x22a4260: push   r15
    0x22a4262: push   r14
    0x22a4264: push   rbx
    0x22a4265: mov    r14,rdi
    0x22a4268: mov    rbx,QWORD PTR [r14]
    0x22a426b: mov    r15,QWORD PTR [r14+0x8]
    0x22a426f: cmp    rbx,r15
    0x22a4272: je     22a4297
    0x22a4274: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4280: mov    rdi,QWORD PTR [rbx]
    0x22a4283: test   rdi,rdi
    0x22a4286: je     22a428e
    0x22a4288: mov    rax,QWORD PTR [rdi]
    0x22a428b: call   QWORD PTR [rax+0x8]
    0x22a428e: add    rbx,0x8
    0x22a4292: cmp    r15,rbx
    0x22a4295: jne    22a4280
    0x22a4297: mov    rax,QWORD PTR [r14]
    0x22a429a: mov    QWORD PTR [r14+0x8],rax
    0x22a429e: pop    rbx
    0x22a429f: pop    r14
    0x22a42a1: pop    r15
    0x22a42a3: ret
    */
    xp2::unimplemented(0x22a4260);
}

// XP2 pending 0x22fab30
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fab30: mov    esi,esi
    0x22fab32: jmp    1f6b790 <std::__1::vector<GameCore::Definition::RandomEvent_Terrain*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fab30);
}

// XP2 pending 0x22fab50
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::size() const {
    /* XP2 assembly
    0x22fab50: mov    rax,QWORD PTR [rdi+0x8]
    0x22fab54: sub    rax,QWORD PTR [rdi]
    0x22fab57: shr    rax,0x3
    0x22fab5b: ret
    */
    xp2::unimplemented(0x22fab50);
}

// XP2 pending 0x22fab60
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::push_back(GameCore::Definition::RandomEvent_Terrain * value) {
    /* XP2 assembly
    0x22fab60: push   rax
    0x22fab61: mov    QWORD PTR [rsp],rsi
    0x22fab65: mov    rax,QWORD PTR [rdi+0x8]
    0x22fab69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fab6d: jae    22fab7d
    0x22fab6f: mov    rcx,QWORD PTR [rsp]
    0x22fab73: mov    QWORD PTR [rax],rcx
    0x22fab76: add    QWORD PTR [rdi+0x8],0x8
    0x22fab7b: pop    rax
    0x22fab7c: ret
    0x22fab7d: mov    rsi,rsp
    0x22fab80: call   1e96510 <void std::__1::vector<GameCore::Definition::RandomEvent_Terrain*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Terrain*>(GameCore::Definition::RandomEvent_Terrain*&&)@plt>
    0x22fab85: pop    rax
    0x22fab86: ret
    */
    xp2::unimplemented(0x22fab60);
}

// XP2 pending 0x231dbb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::begin() {
    /* XP2 assembly
    0x231dbb0: mov    rax,QWORD PTR [rdi]
    0x231dbb3: ret
    */
    xp2::unimplemented(0x231dbb0);
}

// XP2 pending 0x231dbc0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::end() {
    /* XP2 assembly
    0x231dbc0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dbc4: ret
    */
    xp2::unimplemented(0x231dbc0);
}

// XP2 pending 0x22472c0
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::DefinitionCollection() {
    /* XP2 assembly
    0x22472c0: xorps  xmm0,xmm0
    0x22472c3: movups XMMWORD PTR [rdi],xmm0
    0x22472c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22472ce: ret
    */
    xp2::unimplemented(0x22472c0);
}

// XP2 pending 0x2248290
DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248290: push   rbx
    0x2248291: mov    rbx,rdi
    0x2248294: call   1e26e00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::clear()@plt>
    0x2248299: mov    rdi,rbx
    0x224829c: pop    rbx
    0x224829d: jmp    1ec5b10 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Yield*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248290);
}

// XP2 pending 0x229d630
const GameCore::Definition::RandomEvent_Yield * DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229d630: push   rbp
    0x229d631: push   r15
    0x229d633: push   r14
    0x229d635: push   rbx
    0x229d636: push   rax
    0x229d637: mov    r14d,esi
    0x229d63a: mov    rbp,QWORD PTR [rdi]
    0x229d63d: mov    r15,QWORD PTR [rdi+0x8]
    0x229d641: cmp    rbp,r15
    0x229d644: je     229d66a
    0x229d646: cs nop WORD PTR [rax+rax*1+0x0]
    0x229d650: mov    rbx,QWORD PTR [rbp+0x0]
    0x229d654: mov    rdi,rbx
    0x229d657: call   1f54080 <GameCore::Definition::RandomEvent_Yield::GetDatabaseRowId() const@plt>
    0x229d65c: cmp    eax,r14d
    0x229d65f: je     229d66c
    0x229d661: add    rbp,0x8
    0x229d665: cmp    r15,rbp
    0x229d668: jne    229d650
    0x229d66a: xor    ebx,ebx
    0x229d66c: mov    rax,rbx
    0x229d66f: add    rsp,0x8
    0x229d673: pop    rbx
    0x229d674: pop    r14
    0x229d676: pop    r15
    0x229d678: pop    rbp
    0x229d679: ret
    */
    xp2::unimplemented(0x229d630);
}

// XP2 pending 0x22a42d0
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::clear() {
    /* XP2 assembly
    0x22a42d0: push   r15
    0x22a42d2: push   r14
    0x22a42d4: push   rbx
    0x22a42d5: mov    r14,rdi
    0x22a42d8: mov    rbx,QWORD PTR [r14]
    0x22a42db: mov    r15,QWORD PTR [r14+0x8]
    0x22a42df: cmp    rbx,r15
    0x22a42e2: je     22a4307
    0x22a42e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a42f0: mov    rdi,QWORD PTR [rbx]
    0x22a42f3: test   rdi,rdi
    0x22a42f6: je     22a42fe
    0x22a42f8: mov    rax,QWORD PTR [rdi]
    0x22a42fb: call   QWORD PTR [rax+0x8]
    0x22a42fe: add    rbx,0x8
    0x22a4302: cmp    r15,rbx
    0x22a4305: jne    22a42f0
    0x22a4307: mov    rax,QWORD PTR [r14]
    0x22a430a: mov    QWORD PTR [r14+0x8],rax
    0x22a430e: pop    rbx
    0x22a430f: pop    r14
    0x22a4311: pop    r15
    0x22a4313: ret
    */
    xp2::unimplemented(0x22a42d0);
}

// XP2 pending 0x22fae30
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fae30: mov    esi,esi
    0x22fae32: jmp    1f03c40 <std::__1::vector<GameCore::Definition::RandomEvent_Yield*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fae30);
}

// XP2 pending 0x22fae50
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::size() const {
    /* XP2 assembly
    0x22fae50: mov    rax,QWORD PTR [rdi+0x8]
    0x22fae54: sub    rax,QWORD PTR [rdi]
    0x22fae57: shr    rax,0x3
    0x22fae5b: ret
    */
    xp2::unimplemented(0x22fae50);
}

// XP2 pending 0x22fae60
void DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::push_back(GameCore::Definition::RandomEvent_Yield * value) {
    /* XP2 assembly
    0x22fae60: push   rax
    0x22fae61: mov    QWORD PTR [rsp],rsi
    0x22fae65: mov    rax,QWORD PTR [rdi+0x8]
    0x22fae69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fae6d: jae    22fae7d
    0x22fae6f: mov    rcx,QWORD PTR [rsp]
    0x22fae73: mov    QWORD PTR [rax],rcx
    0x22fae76: add    QWORD PTR [rdi+0x8],0x8
    0x22fae7b: pop    rax
    0x22fae7c: ret
    0x22fae7d: mov    rsi,rsp
    0x22fae80: call   1e03e00 <void std::__1::vector<GameCore::Definition::RandomEvent_Yield*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Yield*>(GameCore::Definition::RandomEvent_Yield*&&)@plt>
    0x22fae85: pop    rax
    0x22fae86: ret
    */
    xp2::unimplemented(0x22fae60);
}

// XP2 pending 0x231dbe0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::begin() {
    /* XP2 assembly
    0x231dbe0: mov    rax,QWORD PTR [rdi]
    0x231dbe3: ret
    */
    xp2::unimplemented(0x231dbe0);
}

// XP2 pending 0x231dbf0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::end() {
    /* XP2 assembly
    0x231dbf0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dbf4: ret
    */
    xp2::unimplemented(0x231dbf0);
}

// XP2 pending 0x2247300
DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247300: xorps  xmm0,xmm0
    0x2247303: movups XMMWORD PTR [rdi],xmm0
    0x2247306: mov    QWORD PTR [rdi+0x10],0x0
    0x224730e: ret
    */
    xp2::unimplemented(0x2247300);
}

// XP2 pending 0x2248210
DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248210: push   rbx
    0x2248211: mov    rbx,rdi
    0x2248214: call   1e4b700 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::clear()@plt>
    0x2248219: mov    rdi,rbx
    0x224821c: pop    rbx
    0x224821d: jmp    1e20080 <std::__1::__vector_base<GameCore::Definition::ResolutionEffect*, std::__1::allocator<GameCore::Definition::ResolutionEffect*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248210);
}

// XP2 pending 0x22a4490
void DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::clear() {
    /* XP2 assembly
    0x22a4490: push   r15
    0x22a4492: push   r14
    0x22a4494: push   rbx
    0x22a4495: mov    r14,rdi
    0x22a4498: mov    rbx,QWORD PTR [r14]
    0x22a449b: mov    r15,QWORD PTR [r14+0x8]
    0x22a449f: cmp    rbx,r15
    0x22a44a2: je     22a44c7
    0x22a44a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a44b0: mov    rdi,QWORD PTR [rbx]
    0x22a44b3: test   rdi,rdi
    0x22a44b6: je     22a44be
    0x22a44b8: mov    rax,QWORD PTR [rdi]
    0x22a44bb: call   QWORD PTR [rax+0x8]
    0x22a44be: add    rbx,0x8
    0x22a44c2: cmp    r15,rbx
    0x22a44c5: jne    22a44b0
    0x22a44c7: mov    rax,QWORD PTR [r14]
    0x22a44ca: mov    QWORD PTR [r14+0x8],rax
    0x22a44ce: pop    rbx
    0x22a44cf: pop    r14
    0x22a44d1: pop    r15
    0x22a44d3: ret
    */
    xp2::unimplemented(0x22a4490);
}

// XP2 pending 0x22fc980
void DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fc980: mov    esi,esi
    0x22fc982: jmp    1e373e0 <std::__1::vector<GameCore::Definition::ResolutionEffect*, std::__1::allocator<GameCore::Definition::ResolutionEffect*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fc980);
}

// XP2 pending 0x22fc9a0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::size() const {
    /* XP2 assembly
    0x22fc9a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22fc9a4: sub    rax,QWORD PTR [rdi]
    0x22fc9a7: shr    rax,0x3
    0x22fc9ab: ret
    */
    xp2::unimplemented(0x22fc9a0);
}

// XP2 pending 0x22fc9b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::push_back(GameCore::Definition::ResolutionEffect * value) {
    /* XP2 assembly
    0x22fc9b0: push   rax
    0x22fc9b1: mov    QWORD PTR [rsp],rsi
    0x22fc9b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22fc9b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fc9bd: jae    22fc9cd
    0x22fc9bf: mov    rcx,QWORD PTR [rsp]
    0x22fc9c3: mov    QWORD PTR [rax],rcx
    0x22fc9c6: add    QWORD PTR [rdi+0x8],0x8
    0x22fc9cb: pop    rax
    0x22fc9cc: ret
    0x22fc9cd: mov    rsi,rsp
    0x22fc9d0: call   1e4a6e0 <void std::__1::vector<GameCore::Definition::ResolutionEffect*, std::__1::allocator<GameCore::Definition::ResolutionEffect*> >::__emplace_back_slow_path<GameCore::Definition::ResolutionEffect*>(GameCore::Definition::ResolutionEffect*&&)@plt>
    0x22fc9d5: pop    rax
    0x22fc9d6: ret
    */
    xp2::unimplemented(0x22fc9b0);
}

// XP2 pending 0x231dd30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::begin() {
    /* XP2 assembly
    0x231dd30: mov    rax,QWORD PTR [rdi]
    0x231dd33: ret
    */
    xp2::unimplemented(0x231dd30);
}

// XP2 pending 0x231dd40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::end() {
    /* XP2 assembly
    0x231dd40: mov    rax,QWORD PTR [rdi+0x8]
    0x231dd44: ret
    */
    xp2::unimplemented(0x231dd40);
}

// XP2 pending 0x231f500
const GameCore::Definition::ResolutionEffect * DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x231f500: push   rbp
    0x231f501: push   r15
    0x231f503: push   r14
    0x231f505: push   rbx
    0x231f506: push   rax
    0x231f507: mov    r14d,esi
    0x231f50a: mov    rbp,QWORD PTR [rdi]
    0x231f50d: mov    r15,QWORD PTR [rdi+0x8]
    0x231f511: cmp    rbp,r15
    0x231f514: je     231f53a
    0x231f516: cs nop WORD PTR [rax+rax*1+0x0]
    0x231f520: mov    rbx,QWORD PTR [rbp+0x0]
    0x231f524: mov    rdi,rbx
    0x231f527: call   1e3d370 <GameCore::Definition::ResolutionEffect::GetDatabaseRowId() const@plt>
    0x231f52c: cmp    eax,r14d
    0x231f52f: je     231f53c
    0x231f531: add    rbp,0x8
    0x231f535: cmp    r15,rbp
    0x231f538: jne    231f520
    0x231f53a: xor    ebx,ebx
    0x231f53c: mov    rax,rbx
    0x231f53f: add    rsp,0x8
    0x231f543: pop    rbx
    0x231f544: pop    r14
    0x231f546: pop    r15
    0x231f548: pop    rbp
    0x231f549: ret
    */
    xp2::unimplemented(0x231f500);
}

// XP2 pending 0x2247340
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247340: xorps  xmm0,xmm0
    0x2247343: movups XMMWORD PTR [rdi],xmm0
    0x2247346: mov    QWORD PTR [rdi+0x10],0x0
    0x224734e: ret
    */
    xp2::unimplemented(0x2247340);
}

// XP2 pending 0x2248190
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248190: push   rbx
    0x2248191: mov    rbx,rdi
    0x2248194: call   1e549d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::clear()@plt>
    0x2248199: mov    rdi,rbx
    0x224819c: pop    rbx
    0x224819d: jmp    1efc850 <std::__1::__vector_base<GameCore::Definition::Resource_Distribution*, std::__1::allocator<GameCore::Definition::Resource_Distribution*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248190);
}

// XP2 pending 0x22a4650
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::clear() {
    /* XP2 assembly
    0x22a4650: push   r15
    0x22a4652: push   r14
    0x22a4654: push   rbx
    0x22a4655: mov    r14,rdi
    0x22a4658: mov    rbx,QWORD PTR [r14]
    0x22a465b: mov    r15,QWORD PTR [r14+0x8]
    0x22a465f: cmp    rbx,r15
    0x22a4662: je     22a4687
    0x22a4664: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4670: mov    rdi,QWORD PTR [rbx]
    0x22a4673: test   rdi,rdi
    0x22a4676: je     22a467e
    0x22a4678: mov    rax,QWORD PTR [rdi]
    0x22a467b: call   QWORD PTR [rax+0x8]
    0x22a467e: add    rbx,0x8
    0x22a4682: cmp    r15,rbx
    0x22a4685: jne    22a4670
    0x22a4687: mov    rax,QWORD PTR [r14]
    0x22a468a: mov    QWORD PTR [r14+0x8],rax
    0x22a468e: pop    rbx
    0x22a468f: pop    r14
    0x22a4691: pop    r15
    0x22a4693: ret
    */
    xp2::unimplemented(0x22a4650);
}

// XP2 pending 0x22fe4e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fe4e0: mov    esi,esi
    0x22fe4e2: jmp    1f2df00 <std::__1::vector<GameCore::Definition::Resource_Distribution*, std::__1::allocator<GameCore::Definition::Resource_Distribution*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fe4e0);
}

// XP2 pending 0x22fe500
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::size() const {
    /* XP2 assembly
    0x22fe500: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe504: sub    rax,QWORD PTR [rdi]
    0x22fe507: shr    rax,0x3
    0x22fe50b: ret
    */
    xp2::unimplemented(0x22fe500);
}

// XP2 pending 0x22fe510
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::push_back(GameCore::Definition::Resource_Distribution * value) {
    /* XP2 assembly
    0x22fe510: push   rax
    0x22fe511: mov    QWORD PTR [rsp],rsi
    0x22fe515: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe519: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fe51d: jae    22fe52d
    0x22fe51f: mov    rcx,QWORD PTR [rsp]
    0x22fe523: mov    QWORD PTR [rax],rcx
    0x22fe526: add    QWORD PTR [rdi+0x8],0x8
    0x22fe52b: pop    rax
    0x22fe52c: ret
    0x22fe52d: mov    rsi,rsp
    0x22fe530: call   1f16a80 <void std::__1::vector<GameCore::Definition::Resource_Distribution*, std::__1::allocator<GameCore::Definition::Resource_Distribution*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Distribution*>(GameCore::Definition::Resource_Distribution*&&)@plt>
    0x22fe535: pop    rax
    0x22fe536: ret
    */
    xp2::unimplemented(0x22fe510);
}

// XP2 pending 0x231de70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::begin() {
    /* XP2 assembly
    0x231de70: mov    rax,QWORD PTR [rdi]
    0x231de73: ret
    */
    xp2::unimplemented(0x231de70);
}

// XP2 pending 0x231de80
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">>::end() {
    /* XP2 assembly
    0x231de80: mov    rax,QWORD PTR [rdi+0x8]
    0x231de84: ret
    */
    xp2::unimplemented(0x231de80);
}

// XP2 pending 0x2247350
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247350: xorps  xmm0,xmm0
    0x2247353: movups XMMWORD PTR [rdi],xmm0
    0x2247356: mov    QWORD PTR [rdi+0x10],0x0
    0x224735e: ret
    */
    xp2::unimplemented(0x2247350);
}

// XP2 pending 0x2248170
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248170: push   rbx
    0x2248171: mov    rbx,rdi
    0x2248174: call   1eff300 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::clear()@plt>
    0x2248179: mov    rdi,rbx
    0x224817c: pop    rbx
    0x224817d: jmp    1f346f0 <std::__1::__vector_base<GameCore::Definition::Resource_Harvest*, std::__1::allocator<GameCore::Definition::Resource_Harvest*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248170);
}

// XP2 pending 0x22a46c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::clear() {
    /* XP2 assembly
    0x22a46c0: push   r15
    0x22a46c2: push   r14
    0x22a46c4: push   rbx
    0x22a46c5: mov    r14,rdi
    0x22a46c8: mov    rbx,QWORD PTR [r14]
    0x22a46cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a46cf: cmp    rbx,r15
    0x22a46d2: je     22a46f7
    0x22a46d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a46e0: mov    rdi,QWORD PTR [rbx]
    0x22a46e3: test   rdi,rdi
    0x22a46e6: je     22a46ee
    0x22a46e8: mov    rax,QWORD PTR [rdi]
    0x22a46eb: call   QWORD PTR [rax+0x8]
    0x22a46ee: add    rbx,0x8
    0x22a46f2: cmp    r15,rbx
    0x22a46f5: jne    22a46e0
    0x22a46f7: mov    rax,QWORD PTR [r14]
    0x22a46fa: mov    QWORD PTR [r14+0x8],rax
    0x22a46fe: pop    rbx
    0x22a46ff: pop    r14
    0x22a4701: pop    r15
    0x22a4703: ret
    */
    xp2::unimplemented(0x22a46c0);
}

// XP2 pending 0x22fe7e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fe7e0: mov    esi,esi
    0x22fe7e2: jmp    1faf970 <std::__1::vector<GameCore::Definition::Resource_Harvest*, std::__1::allocator<GameCore::Definition::Resource_Harvest*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fe7e0);
}

// XP2 pending 0x22fe800
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::size() const {
    /* XP2 assembly
    0x22fe800: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe804: sub    rax,QWORD PTR [rdi]
    0x22fe807: shr    rax,0x3
    0x22fe80b: ret
    */
    xp2::unimplemented(0x22fe800);
}

// XP2 pending 0x22fe810
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::push_back(GameCore::Definition::Resource_Harvest * value) {
    /* XP2 assembly
    0x22fe810: push   rax
    0x22fe811: mov    QWORD PTR [rsp],rsi
    0x22fe815: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe819: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fe81d: jae    22fe82d
    0x22fe81f: mov    rcx,QWORD PTR [rsp]
    0x22fe823: mov    QWORD PTR [rax],rcx
    0x22fe826: add    QWORD PTR [rdi+0x8],0x8
    0x22fe82b: pop    rax
    0x22fe82c: ret
    0x22fe82d: mov    rsi,rsp
    0x22fe830: call   1f3cb40 <void std::__1::vector<GameCore::Definition::Resource_Harvest*, std::__1::allocator<GameCore::Definition::Resource_Harvest*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Harvest*>(GameCore::Definition::Resource_Harvest*&&)@plt>
    0x22fe835: pop    rax
    0x22fe836: ret
    */
    xp2::unimplemented(0x22fe810);
}

// XP2 pending 0x231dea0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::begin() {
    /* XP2 assembly
    0x231dea0: mov    rax,QWORD PTR [rdi]
    0x231dea3: ret
    */
    xp2::unimplemented(0x231dea0);
}

// XP2 pending 0x231deb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::end() {
    /* XP2 assembly
    0x231deb0: mov    rax,QWORD PTR [rdi+0x8]
    0x231deb4: ret
    */
    xp2::unimplemented(0x231deb0);
}

// XP2 pending 0x231f880
const GameCore::Definition::Resource_Harvest * DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x231f880: push   rbp
    0x231f881: push   r15
    0x231f883: push   r14
    0x231f885: push   rbx
    0x231f886: push   rax
    0x231f887: mov    r14d,esi
    0x231f88a: mov    rbp,QWORD PTR [rdi]
    0x231f88d: mov    r15,QWORD PTR [rdi+0x8]
    0x231f891: cmp    rbp,r15
    0x231f894: je     231f8ba
    0x231f896: cs nop WORD PTR [rax+rax*1+0x0]
    0x231f8a0: mov    rbx,QWORD PTR [rbp+0x0]
    0x231f8a4: mov    rdi,rbx
    0x231f8a7: call   1e62500 <GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const@plt>
    0x231f8ac: cmp    eax,r14d
    0x231f8af: je     231f8bc
    0x231f8b1: add    rbp,0x8
    0x231f8b5: cmp    r15,rbp
    0x231f8b8: jne    231f8a0
    0x231f8ba: xor    ebx,ebx
    0x231f8bc: mov    rax,rbx
    0x231f8bf: add    rsp,0x8
    0x231f8c3: pop    rbx
    0x231f8c4: pop    r14
    0x231f8c6: pop    r15
    0x231f8c8: pop    rbp
    0x231f8c9: ret
    */
    xp2::unimplemented(0x231f880);
}

// XP2 pending 0x2247360
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247360: xorps  xmm0,xmm0
    0x2247363: movups XMMWORD PTR [rdi],xmm0
    0x2247366: mov    QWORD PTR [rdi+0x10],0x0
    0x224736e: ret
    */
    xp2::unimplemented(0x2247360);
}

// XP2 pending 0x2248150
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248150: push   rbx
    0x2248151: mov    rbx,rdi
    0x2248154: call   1f96480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::clear()@plt>
    0x2248159: mov    rdi,rbx
    0x224815c: pop    rbx
    0x224815d: jmp    1e8fb50 <std::__1::__vector_base<GameCore::Definition::Resource_SeaLuxury*, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248150);
}

// XP2 pending 0x22a4730
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::clear() {
    /* XP2 assembly
    0x22a4730: push   r15
    0x22a4732: push   r14
    0x22a4734: push   rbx
    0x22a4735: mov    r14,rdi
    0x22a4738: mov    rbx,QWORD PTR [r14]
    0x22a473b: mov    r15,QWORD PTR [r14+0x8]
    0x22a473f: cmp    rbx,r15
    0x22a4742: je     22a4767
    0x22a4744: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4750: mov    rdi,QWORD PTR [rbx]
    0x22a4753: test   rdi,rdi
    0x22a4756: je     22a475e
    0x22a4758: mov    rax,QWORD PTR [rdi]
    0x22a475b: call   QWORD PTR [rax+0x8]
    0x22a475e: add    rbx,0x8
    0x22a4762: cmp    r15,rbx
    0x22a4765: jne    22a4750
    0x22a4767: mov    rax,QWORD PTR [r14]
    0x22a476a: mov    QWORD PTR [r14+0x8],rax
    0x22a476e: pop    rbx
    0x22a476f: pop    r14
    0x22a4771: pop    r15
    0x22a4773: ret
    */
    xp2::unimplemented(0x22a4730);
}

// XP2 pending 0x22feae0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22feae0: mov    esi,esi
    0x22feae2: jmp    1e2c430 <std::__1::vector<GameCore::Definition::Resource_SeaLuxury*, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22feae0);
}

// XP2 pending 0x22feb00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::size() const {
    /* XP2 assembly
    0x22feb00: mov    rax,QWORD PTR [rdi+0x8]
    0x22feb04: sub    rax,QWORD PTR [rdi]
    0x22feb07: shr    rax,0x3
    0x22feb0b: ret
    */
    xp2::unimplemented(0x22feb00);
}

// XP2 pending 0x22feb10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::push_back(GameCore::Definition::Resource_SeaLuxury * value) {
    /* XP2 assembly
    0x22feb10: push   rax
    0x22feb11: mov    QWORD PTR [rsp],rsi
    0x22feb15: mov    rax,QWORD PTR [rdi+0x8]
    0x22feb19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22feb1d: jae    22feb2d
    0x22feb1f: mov    rcx,QWORD PTR [rsp]
    0x22feb23: mov    QWORD PTR [rax],rcx
    0x22feb26: add    QWORD PTR [rdi+0x8],0x8
    0x22feb2b: pop    rax
    0x22feb2c: ret
    0x22feb2d: mov    rsi,rsp
    0x22feb30: call   1e5b150 <void std::__1::vector<GameCore::Definition::Resource_SeaLuxury*, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury*> >::__emplace_back_slow_path<GameCore::Definition::Resource_SeaLuxury*>(GameCore::Definition::Resource_SeaLuxury*&&)@plt>
    0x22feb35: pop    rax
    0x22feb36: ret
    */
    xp2::unimplemented(0x22feb10);
}

// XP2 pending 0x231ded0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::begin() {
    /* XP2 assembly
    0x231ded0: mov    rax,QWORD PTR [rdi]
    0x231ded3: ret
    */
    xp2::unimplemented(0x231ded0);
}

// XP2 pending 0x231dee0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">>::end() {
    /* XP2 assembly
    0x231dee0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dee4: ret
    */
    xp2::unimplemented(0x231dee0);
}

// XP2 pending 0x2247370
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247370: xorps  xmm0,xmm0
    0x2247373: movups XMMWORD PTR [rdi],xmm0
    0x2247376: mov    QWORD PTR [rdi+0x10],0x0
    0x224737e: ret
    */
    xp2::unimplemented(0x2247370);
}

// XP2 pending 0x2248130
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248130: push   rbx
    0x2248131: mov    rbx,rdi
    0x2248134: call   1f6e200 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::clear()@plt>
    0x2248139: mov    rdi,rbx
    0x224813c: pop    rbx
    0x224813d: jmp    1e0d800 <std::__1::__vector_base<GameCore::Definition::Resource_SeaStrategic*, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248130);
}

// XP2 pending 0x22a47a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::clear() {
    /* XP2 assembly
    0x22a47a0: push   r15
    0x22a47a2: push   r14
    0x22a47a4: push   rbx
    0x22a47a5: mov    r14,rdi
    0x22a47a8: mov    rbx,QWORD PTR [r14]
    0x22a47ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a47af: cmp    rbx,r15
    0x22a47b2: je     22a47d7
    0x22a47b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a47c0: mov    rdi,QWORD PTR [rbx]
    0x22a47c3: test   rdi,rdi
    0x22a47c6: je     22a47ce
    0x22a47c8: mov    rax,QWORD PTR [rdi]
    0x22a47cb: call   QWORD PTR [rax+0x8]
    0x22a47ce: add    rbx,0x8
    0x22a47d2: cmp    r15,rbx
    0x22a47d5: jne    22a47c0
    0x22a47d7: mov    rax,QWORD PTR [r14]
    0x22a47da: mov    QWORD PTR [r14+0x8],rax
    0x22a47de: pop    rbx
    0x22a47df: pop    r14
    0x22a47e1: pop    r15
    0x22a47e3: ret
    */
    xp2::unimplemented(0x22a47a0);
}

// XP2 pending 0x22fede0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fede0: mov    esi,esi
    0x22fede2: jmp    1f747b0 <std::__1::vector<GameCore::Definition::Resource_SeaStrategic*, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22fede0);
}

// XP2 pending 0x22fee00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::size() const {
    /* XP2 assembly
    0x22fee00: mov    rax,QWORD PTR [rdi+0x8]
    0x22fee04: sub    rax,QWORD PTR [rdi]
    0x22fee07: shr    rax,0x3
    0x22fee0b: ret
    */
    xp2::unimplemented(0x22fee00);
}

// XP2 pending 0x22fee10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::push_back(GameCore::Definition::Resource_SeaStrategic * value) {
    /* XP2 assembly
    0x22fee10: push   rax
    0x22fee11: mov    QWORD PTR [rsp],rsi
    0x22fee15: mov    rax,QWORD PTR [rdi+0x8]
    0x22fee19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fee1d: jae    22fee2d
    0x22fee1f: mov    rcx,QWORD PTR [rsp]
    0x22fee23: mov    QWORD PTR [rax],rcx
    0x22fee26: add    QWORD PTR [rdi+0x8],0x8
    0x22fee2b: pop    rax
    0x22fee2c: ret
    0x22fee2d: mov    rsi,rsp
    0x22fee30: call   1e79830 <void std::__1::vector<GameCore::Definition::Resource_SeaStrategic*, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic*> >::__emplace_back_slow_path<GameCore::Definition::Resource_SeaStrategic*>(GameCore::Definition::Resource_SeaStrategic*&&)@plt>
    0x22fee35: pop    rax
    0x22fee36: ret
    */
    xp2::unimplemented(0x22fee10);
}

// XP2 pending 0x231df00
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::begin() {
    /* XP2 assembly
    0x231df00: mov    rax,QWORD PTR [rdi]
    0x231df03: ret
    */
    xp2::unimplemented(0x231df00);
}

// XP2 pending 0x231df10
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">>::end() {
    /* XP2 assembly
    0x231df10: mov    rax,QWORD PTR [rdi+0x8]
    0x231df14: ret
    */
    xp2::unimplemented(0x231df10);
}

// XP2 pending 0x2247380
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247380: xorps  xmm0,xmm0
    0x2247383: movups XMMWORD PTR [rdi],xmm0
    0x2247386: mov    QWORD PTR [rdi+0x10],0x0
    0x224738e: ret
    */
    xp2::unimplemented(0x2247380);
}

// XP2 pending 0x2248110
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248110: push   rbx
    0x2248111: mov    rbx,rdi
    0x2248114: call   1e1bf90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::clear()@plt>
    0x2248119: mov    rdi,rbx
    0x224811c: pop    rbx
    0x224811d: jmp    1f47650 <std::__1::__vector_base<GameCore::Definition::Resource_TradeRouteYield*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248110);
}

// XP2 pending 0x22a4810
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::clear() {
    /* XP2 assembly
    0x22a4810: push   r15
    0x22a4812: push   r14
    0x22a4814: push   rbx
    0x22a4815: mov    r14,rdi
    0x22a4818: mov    rbx,QWORD PTR [r14]
    0x22a481b: mov    r15,QWORD PTR [r14+0x8]
    0x22a481f: cmp    rbx,r15
    0x22a4822: je     22a4847
    0x22a4824: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4830: mov    rdi,QWORD PTR [rbx]
    0x22a4833: test   rdi,rdi
    0x22a4836: je     22a483e
    0x22a4838: mov    rax,QWORD PTR [rdi]
    0x22a483b: call   QWORD PTR [rax+0x8]
    0x22a483e: add    rbx,0x8
    0x22a4842: cmp    r15,rbx
    0x22a4845: jne    22a4830
    0x22a4847: mov    rax,QWORD PTR [r14]
    0x22a484a: mov    QWORD PTR [r14+0x8],rax
    0x22a484e: pop    rbx
    0x22a484f: pop    r14
    0x22a4851: pop    r15
    0x22a4853: ret
    */
    xp2::unimplemented(0x22a4810);
}

// XP2 pending 0x22ff0e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff0e0: mov    esi,esi
    0x22ff0e2: jmp    1fa6e20 <std::__1::vector<GameCore::Definition::Resource_TradeRouteYield*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ff0e0);
}

// XP2 pending 0x22ff100
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::size() const {
    /* XP2 assembly
    0x22ff100: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff104: sub    rax,QWORD PTR [rdi]
    0x22ff107: shr    rax,0x3
    0x22ff10b: ret
    */
    xp2::unimplemented(0x22ff100);
}

// XP2 pending 0x22ff110
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::push_back(GameCore::Definition::Resource_TradeRouteYield * value) {
    /* XP2 assembly
    0x22ff110: push   rax
    0x22ff111: mov    QWORD PTR [rsp],rsi
    0x22ff115: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff119: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ff11d: jae    22ff12d
    0x22ff11f: mov    rcx,QWORD PTR [rsp]
    0x22ff123: mov    QWORD PTR [rax],rcx
    0x22ff126: add    QWORD PTR [rdi+0x8],0x8
    0x22ff12b: pop    rax
    0x22ff12c: ret
    0x22ff12d: mov    rsi,rsp
    0x22ff130: call   1f817c0 <void std::__1::vector<GameCore::Definition::Resource_TradeRouteYield*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield*> >::__emplace_back_slow_path<GameCore::Definition::Resource_TradeRouteYield*>(GameCore::Definition::Resource_TradeRouteYield*&&)@plt>
    0x22ff135: pop    rax
    0x22ff136: ret
    */
    xp2::unimplemented(0x22ff110);
}

// XP2 pending 0x231df30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::begin() {
    /* XP2 assembly
    0x231df30: mov    rax,QWORD PTR [rdi]
    0x231df33: ret
    */
    xp2::unimplemented(0x231df30);
}

// XP2 pending 0x231df40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::end() {
    /* XP2 assembly
    0x231df40: mov    rax,QWORD PTR [rdi+0x8]
    0x231df44: ret
    */
    xp2::unimplemented(0x231df40);
}

// XP2 pending 0x231fd50
const GameCore::Definition::Resource_TradeRouteYield * DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x231fd50: push   rbp
    0x231fd51: push   r15
    0x231fd53: push   r14
    0x231fd55: push   rbx
    0x231fd56: push   rax
    0x231fd57: mov    r14d,esi
    0x231fd5a: mov    rbp,QWORD PTR [rdi]
    0x231fd5d: mov    r15,QWORD PTR [rdi+0x8]
    0x231fd61: cmp    rbp,r15
    0x231fd64: je     231fd8a
    0x231fd66: cs nop WORD PTR [rax+rax*1+0x0]
    0x231fd70: mov    rbx,QWORD PTR [rbp+0x0]
    0x231fd74: mov    rdi,rbx
    0x231fd77: call   1f61000 <GameCore::Definition::Resource_TradeRouteYield::GetDatabaseRowId() const@plt>
    0x231fd7c: cmp    eax,r14d
    0x231fd7f: je     231fd8c
    0x231fd81: add    rbp,0x8
    0x231fd85: cmp    r15,rbp
    0x231fd88: jne    231fd70
    0x231fd8a: xor    ebx,ebx
    0x231fd8c: mov    rax,rbx
    0x231fd8f: add    rsp,0x8
    0x231fd93: pop    rbx
    0x231fd94: pop    r14
    0x231fd96: pop    r15
    0x231fd98: pop    rbp
    0x231fd99: ret
    */
    xp2::unimplemented(0x231fd50);
}

// XP2 pending 0x2247390
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247390: xorps  xmm0,xmm0
    0x2247393: movups XMMWORD PTR [rdi],xmm0
    0x2247396: mov    QWORD PTR [rdi+0x10],0x0
    0x224739e: ret
    */
    xp2::unimplemented(0x2247390);
}

// XP2 pending 0x22480f0
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22480f0: push   rbx
    0x22480f1: mov    rbx,rdi
    0x22480f4: call   1f81850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::clear()@plt>
    0x22480f9: mov    rdi,rbx
    0x22480fc: pop    rbx
    0x22480fd: jmp    1f1eb50 <std::__1::__vector_base<GameCore::Definition::Resource_ValidFeature*, std::__1::allocator<GameCore::Definition::Resource_ValidFeature*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22480f0);
}

// XP2 pending 0x22a4880
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::clear() {
    /* XP2 assembly
    0x22a4880: push   r15
    0x22a4882: push   r14
    0x22a4884: push   rbx
    0x22a4885: mov    r14,rdi
    0x22a4888: mov    rbx,QWORD PTR [r14]
    0x22a488b: mov    r15,QWORD PTR [r14+0x8]
    0x22a488f: cmp    rbx,r15
    0x22a4892: je     22a48b7
    0x22a4894: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a48a0: mov    rdi,QWORD PTR [rbx]
    0x22a48a3: test   rdi,rdi
    0x22a48a6: je     22a48ae
    0x22a48a8: mov    rax,QWORD PTR [rdi]
    0x22a48ab: call   QWORD PTR [rax+0x8]
    0x22a48ae: add    rbx,0x8
    0x22a48b2: cmp    r15,rbx
    0x22a48b5: jne    22a48a0
    0x22a48b7: mov    rax,QWORD PTR [r14]
    0x22a48ba: mov    QWORD PTR [r14+0x8],rax
    0x22a48be: pop    rbx
    0x22a48bf: pop    r14
    0x22a48c1: pop    r15
    0x22a48c3: ret
    */
    xp2::unimplemented(0x22a4880);
}

// XP2 pending 0x22ff3e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff3e0: mov    esi,esi
    0x22ff3e2: jmp    1eee3e0 <std::__1::vector<GameCore::Definition::Resource_ValidFeature*, std::__1::allocator<GameCore::Definition::Resource_ValidFeature*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ff3e0);
}

// XP2 pending 0x22ff400
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::size() const {
    /* XP2 assembly
    0x22ff400: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff404: sub    rax,QWORD PTR [rdi]
    0x22ff407: shr    rax,0x3
    0x22ff40b: ret
    */
    xp2::unimplemented(0x22ff400);
}

// XP2 pending 0x22ff410
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::push_back(GameCore::Definition::Resource_ValidFeature * value) {
    /* XP2 assembly
    0x22ff410: push   rax
    0x22ff411: mov    QWORD PTR [rsp],rsi
    0x22ff415: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff419: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ff41d: jae    22ff42d
    0x22ff41f: mov    rcx,QWORD PTR [rsp]
    0x22ff423: mov    QWORD PTR [rax],rcx
    0x22ff426: add    QWORD PTR [rdi+0x8],0x8
    0x22ff42b: pop    rax
    0x22ff42c: ret
    0x22ff42d: mov    rsi,rsp
    0x22ff430: call   1e8f1b0 <void std::__1::vector<GameCore::Definition::Resource_ValidFeature*, std::__1::allocator<GameCore::Definition::Resource_ValidFeature*> >::__emplace_back_slow_path<GameCore::Definition::Resource_ValidFeature*>(GameCore::Definition::Resource_ValidFeature*&&)@plt>
    0x22ff435: pop    rax
    0x22ff436: ret
    */
    xp2::unimplemented(0x22ff410);
}

// XP2 pending 0x231df60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::begin() {
    /* XP2 assembly
    0x231df60: mov    rax,QWORD PTR [rdi]
    0x231df63: ret
    */
    xp2::unimplemented(0x231df60);
}

// XP2 pending 0x231df70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::end() {
    /* XP2 assembly
    0x231df70: mov    rax,QWORD PTR [rdi+0x8]
    0x231df74: ret
    */
    xp2::unimplemented(0x231df70);
}

// XP2 pending 0x2d0cc40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::begin() const {
    /* XP2 assembly
    0x2d0cc40: mov    rax,QWORD PTR [rdi]
    0x2d0cc43: ret
    */
    xp2::unimplemented(0x2d0cc40);
}

// XP2 pending 0x2d0cc50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">>::end() const {
    /* XP2 assembly
    0x2d0cc50: mov    rax,QWORD PTR [rdi+0x8]
    0x2d0cc54: ret
    */
    xp2::unimplemented(0x2d0cc50);
}

// XP2 pending 0x22473a0
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22473a0: xorps  xmm0,xmm0
    0x22473a3: movups XMMWORD PTR [rdi],xmm0
    0x22473a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22473ae: ret
    */
    xp2::unimplemented(0x22473a0);
}

// XP2 pending 0x22480d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22480d0: push   rbx
    0x22480d1: mov    rbx,rdi
    0x22480d4: call   1f217a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::clear()@plt>
    0x22480d9: mov    rdi,rbx
    0x22480dc: pop    rbx
    0x22480dd: jmp    1e54310 <std::__1::__vector_base<GameCore::Definition::Resource_YieldChange*, std::__1::allocator<GameCore::Definition::Resource_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22480d0);
}

// XP2 pending 0x22a48f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::clear() {
    /* XP2 assembly
    0x22a48f0: push   r15
    0x22a48f2: push   r14
    0x22a48f4: push   rbx
    0x22a48f5: mov    r14,rdi
    0x22a48f8: mov    rbx,QWORD PTR [r14]
    0x22a48fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a48ff: cmp    rbx,r15
    0x22a4902: je     22a4927
    0x22a4904: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4910: mov    rdi,QWORD PTR [rbx]
    0x22a4913: test   rdi,rdi
    0x22a4916: je     22a491e
    0x22a4918: mov    rax,QWORD PTR [rdi]
    0x22a491b: call   QWORD PTR [rax+0x8]
    0x22a491e: add    rbx,0x8
    0x22a4922: cmp    r15,rbx
    0x22a4925: jne    22a4910
    0x22a4927: mov    rax,QWORD PTR [r14]
    0x22a492a: mov    QWORD PTR [r14+0x8],rax
    0x22a492e: pop    rbx
    0x22a492f: pop    r14
    0x22a4931: pop    r15
    0x22a4933: ret
    */
    xp2::unimplemented(0x22a48f0);
}

// XP2 pending 0x22ff6e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff6e0: mov    esi,esi
    0x22ff6e2: jmp    1e9c5b0 <std::__1::vector<GameCore::Definition::Resource_YieldChange*, std::__1::allocator<GameCore::Definition::Resource_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x22ff6e0);
}

// XP2 pending 0x22ff700
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::size() const {
    /* XP2 assembly
    0x22ff700: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff704: sub    rax,QWORD PTR [rdi]
    0x22ff707: shr    rax,0x3
    0x22ff70b: ret
    */
    xp2::unimplemented(0x22ff700);
}

// XP2 pending 0x22ff710
void DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::push_back(GameCore::Definition::Resource_YieldChange * value) {
    /* XP2 assembly
    0x22ff710: push   rax
    0x22ff711: mov    QWORD PTR [rsp],rsi
    0x22ff715: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff719: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ff71d: jae    22ff72d
    0x22ff71f: mov    rcx,QWORD PTR [rsp]
    0x22ff723: mov    QWORD PTR [rax],rcx
    0x22ff726: add    QWORD PTR [rdi+0x8],0x8
    0x22ff72b: pop    rax
    0x22ff72c: ret
    0x22ff72d: mov    rsi,rsp
    0x22ff730: call   1e89340 <void std::__1::vector<GameCore::Definition::Resource_YieldChange*, std::__1::allocator<GameCore::Definition::Resource_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Resource_YieldChange*>(GameCore::Definition::Resource_YieldChange*&&)@plt>
    0x22ff735: pop    rax
    0x22ff736: ret
    */
    xp2::unimplemented(0x22ff710);
}

// XP2 pending 0x231df90
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::begin() {
    /* XP2 assembly
    0x231df90: mov    rax,QWORD PTR [rdi]
    0x231df93: ret
    */
    xp2::unimplemented(0x231df90);
}

// XP2 pending 0x231dfa0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::end() {
    /* XP2 assembly
    0x231dfa0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dfa4: ret
    */
    xp2::unimplemented(0x231dfa0);
}

// XP2 pending 0x2320100
const GameCore::Definition::Resource_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2320100: push   rbp
    0x2320101: push   r15
    0x2320103: push   r14
    0x2320105: push   rbx
    0x2320106: push   rax
    0x2320107: mov    r14d,esi
    0x232010a: mov    rbp,QWORD PTR [rdi]
    0x232010d: mov    r15,QWORD PTR [rdi+0x8]
    0x2320111: cmp    rbp,r15
    0x2320114: je     232013a
    0x2320116: cs nop WORD PTR [rax+rax*1+0x0]
    0x2320120: mov    rbx,QWORD PTR [rbp+0x0]
    0x2320124: mov    rdi,rbx
    0x2320127: call   1eedb40 <GameCore::Definition::Resource_YieldChange::GetDatabaseRowId() const@plt>
    0x232012c: cmp    eax,r14d
    0x232012f: je     232013c
    0x2320131: add    rbp,0x8
    0x2320135: cmp    r15,rbp
    0x2320138: jne    2320120
    0x232013a: xor    ebx,ebx
    0x232013c: mov    rax,rbx
    0x232013f: add    rsp,0x8
    0x2320143: pop    rbx
    0x2320144: pop    r14
    0x2320146: pop    r15
    0x2320148: pop    rbp
    0x2320149: ret
    */
    xp2::unimplemented(0x2320100);
}

// XP2 pending 0x22473e0
DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::DefinitionCollection() {
    /* XP2 assembly
    0x22473e0: xorps  xmm0,xmm0
    0x22473e3: movups XMMWORD PTR [rdi],xmm0
    0x22473e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22473ee: ret
    */
    xp2::unimplemented(0x22473e0);
}

// XP2 pending 0x2248050
DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248050: push   rbx
    0x2248051: mov    rbx,rdi
    0x2248054: call   1eeaba0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::clear()@plt>
    0x2248059: mov    rdi,rbx
    0x224805c: pop    rbx
    0x224805d: jmp    1f5b280 <std::__1::__vector_base<GameCore::Definition::Route_ResourceCost*, std::__1::allocator<GameCore::Definition::Route_ResourceCost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248050);
}

// XP2 pending 0x22a4ab0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::clear() {
    /* XP2 assembly
    0x22a4ab0: push   r15
    0x22a4ab2: push   r14
    0x22a4ab4: push   rbx
    0x22a4ab5: mov    r14,rdi
    0x22a4ab8: mov    rbx,QWORD PTR [r14]
    0x22a4abb: mov    r15,QWORD PTR [r14+0x8]
    0x22a4abf: cmp    rbx,r15
    0x22a4ac2: je     22a4ae7
    0x22a4ac4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4ad0: mov    rdi,QWORD PTR [rbx]
    0x22a4ad3: test   rdi,rdi
    0x22a4ad6: je     22a4ade
    0x22a4ad8: mov    rax,QWORD PTR [rdi]
    0x22a4adb: call   QWORD PTR [rax+0x8]
    0x22a4ade: add    rbx,0x8
    0x22a4ae2: cmp    r15,rbx
    0x22a4ae5: jne    22a4ad0
    0x22a4ae7: mov    rax,QWORD PTR [r14]
    0x22a4aea: mov    QWORD PTR [r14+0x8],rax
    0x22a4aee: pop    rbx
    0x22a4aef: pop    r14
    0x22a4af1: pop    r15
    0x22a4af3: ret
    */
    xp2::unimplemented(0x22a4ab0);
}

// XP2 pending 0x2301270
void DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2301270: mov    esi,esi
    0x2301272: jmp    1ebe480 <std::__1::vector<GameCore::Definition::Route_ResourceCost*, std::__1::allocator<GameCore::Definition::Route_ResourceCost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2301270);
}

// XP2 pending 0x2301290
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::size() const {
    /* XP2 assembly
    0x2301290: mov    rax,QWORD PTR [rdi+0x8]
    0x2301294: sub    rax,QWORD PTR [rdi]
    0x2301297: shr    rax,0x3
    0x230129b: ret
    */
    xp2::unimplemented(0x2301290);
}

// XP2 pending 0x23012a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::push_back(GameCore::Definition::Route_ResourceCost * value) {
    /* XP2 assembly
    0x23012a0: push   rax
    0x23012a1: mov    QWORD PTR [rsp],rsi
    0x23012a5: mov    rax,QWORD PTR [rdi+0x8]
    0x23012a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23012ad: jae    23012bd
    0x23012af: mov    rcx,QWORD PTR [rsp]
    0x23012b3: mov    QWORD PTR [rax],rcx
    0x23012b6: add    QWORD PTR [rdi+0x8],0x8
    0x23012bb: pop    rax
    0x23012bc: ret
    0x23012bd: mov    rsi,rsp
    0x23012c0: call   1e7f6f0 <void std::__1::vector<GameCore::Definition::Route_ResourceCost*, std::__1::allocator<GameCore::Definition::Route_ResourceCost*> >::__emplace_back_slow_path<GameCore::Definition::Route_ResourceCost*>(GameCore::Definition::Route_ResourceCost*&&)@plt>
    0x23012c5: pop    rax
    0x23012c6: ret
    */
    xp2::unimplemented(0x23012a0);
}

// XP2 pending 0x231e0e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::begin() {
    /* XP2 assembly
    0x231e0e0: mov    rax,QWORD PTR [rdi]
    0x231e0e3: ret
    */
    xp2::unimplemented(0x231e0e0);
}

// XP2 pending 0x231e0f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::end() {
    /* XP2 assembly
    0x231e0f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e0f4: ret
    */
    xp2::unimplemented(0x231e0f0);
}

// XP2 pending 0x2dc5d50
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::begin() const {
    /* XP2 assembly
    0x2dc5d50: mov    rax,QWORD PTR [rdi]
    0x2dc5d53: ret
    */
    xp2::unimplemented(0x2dc5d50);
}

// XP2 pending 0x2dc5d60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">>::end() const {
    /* XP2 assembly
    0x2dc5d60: mov    rax,QWORD PTR [rdi+0x8]
    0x2dc5d64: ret
    */
    xp2::unimplemented(0x2dc5d60);
}

// XP2 pending 0x22473f0
DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::DefinitionCollection() {
    /* XP2 assembly
    0x22473f0: xorps  xmm0,xmm0
    0x22473f3: movups XMMWORD PTR [rdi],xmm0
    0x22473f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22473fe: ret
    */
    xp2::unimplemented(0x22473f0);
}

// XP2 pending 0x2248030
DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248030: push   rbx
    0x2248031: mov    rbx,rdi
    0x2248034: call   1f6cc30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::clear()@plt>
    0x2248039: mov    rdi,rbx
    0x224803c: pop    rbx
    0x224803d: jmp    1f76410 <std::__1::__vector_base<GameCore::Definition::Route_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2248030);
}

// XP2 pending 0x22a4b20
void DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::clear() {
    /* XP2 assembly
    0x22a4b20: push   r15
    0x22a4b22: push   r14
    0x22a4b24: push   rbx
    0x22a4b25: mov    r14,rdi
    0x22a4b28: mov    rbx,QWORD PTR [r14]
    0x22a4b2b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4b2f: cmp    rbx,r15
    0x22a4b32: je     22a4b57
    0x22a4b34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4b40: mov    rdi,QWORD PTR [rbx]
    0x22a4b43: test   rdi,rdi
    0x22a4b46: je     22a4b4e
    0x22a4b48: mov    rax,QWORD PTR [rdi]
    0x22a4b4b: call   QWORD PTR [rax+0x8]
    0x22a4b4e: add    rbx,0x8
    0x22a4b52: cmp    r15,rbx
    0x22a4b55: jne    22a4b40
    0x22a4b57: mov    rax,QWORD PTR [r14]
    0x22a4b5a: mov    QWORD PTR [r14+0x8],rax
    0x22a4b5e: pop    rbx
    0x22a4b5f: pop    r14
    0x22a4b61: pop    r15
    0x22a4b63: ret
    */
    xp2::unimplemented(0x22a4b20);
}

// XP2 pending 0x2301570
void DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2301570: mov    esi,esi
    0x2301572: jmp    1f51140 <std::__1::vector<GameCore::Definition::Route_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2301570);
}

// XP2 pending 0x2301590
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::size() const {
    /* XP2 assembly
    0x2301590: mov    rax,QWORD PTR [rdi+0x8]
    0x2301594: sub    rax,QWORD PTR [rdi]
    0x2301597: shr    rax,0x3
    0x230159b: ret
    */
    xp2::unimplemented(0x2301590);
}

// XP2 pending 0x23015a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::push_back(GameCore::Definition::Route_ValidBuildUnit * value) {
    /* XP2 assembly
    0x23015a0: push   rax
    0x23015a1: mov    QWORD PTR [rsp],rsi
    0x23015a5: mov    rax,QWORD PTR [rdi+0x8]
    0x23015a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23015ad: jae    23015bd
    0x23015af: mov    rcx,QWORD PTR [rsp]
    0x23015b3: mov    QWORD PTR [rax],rcx
    0x23015b6: add    QWORD PTR [rdi+0x8],0x8
    0x23015bb: pop    rax
    0x23015bc: ret
    0x23015bd: mov    rsi,rsp
    0x23015c0: call   1fa3fb0 <void std::__1::vector<GameCore::Definition::Route_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit*> >::__emplace_back_slow_path<GameCore::Definition::Route_ValidBuildUnit*>(GameCore::Definition::Route_ValidBuildUnit*&&)@plt>
    0x23015c5: pop    rax
    0x23015c6: ret
    */
    xp2::unimplemented(0x23015a0);
}

// XP2 pending 0x231e110
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::begin() {
    /* XP2 assembly
    0x231e110: mov    rax,QWORD PTR [rdi]
    0x231e113: ret
    */
    xp2::unimplemented(0x231e110);
}

// XP2 pending 0x231e120
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::end() {
    /* XP2 assembly
    0x231e120: mov    rax,QWORD PTR [rdi+0x8]
    0x231e124: ret
    */
    xp2::unimplemented(0x231e120);
}

// XP2 pending 0x2320630
const GameCore::Definition::Route_ValidBuildUnit * DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2320630: push   rbp
    0x2320631: push   r15
    0x2320633: push   r14
    0x2320635: push   rbx
    0x2320636: push   rax
    0x2320637: mov    r14d,esi
    0x232063a: mov    rbp,QWORD PTR [rdi]
    0x232063d: mov    r15,QWORD PTR [rdi+0x8]
    0x2320641: cmp    rbp,r15
    0x2320644: je     232066a
    0x2320646: cs nop WORD PTR [rax+rax*1+0x0]
    0x2320650: mov    rbx,QWORD PTR [rbp+0x0]
    0x2320654: mov    rdi,rbx
    0x2320657: call   1f28bc0 <GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const@plt>
    0x232065c: cmp    eax,r14d
    0x232065f: je     232066c
    0x2320661: add    rbp,0x8
    0x2320665: cmp    r15,rbp
    0x2320668: jne    2320650
    0x232066a: xor    ebx,ebx
    0x232066c: mov    rax,rbx
    0x232066f: add    rsp,0x8
    0x2320673: pop    rbx
    0x2320674: pop    r14
    0x2320676: pop    r15
    0x2320678: pop    rbp
    0x2320679: ret
    */
    xp2::unimplemented(0x2320630);
}

// XP2 pending 0x2d99290
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::begin() const {
    /* XP2 assembly
    0x2d99290: mov    rax,QWORD PTR [rdi]
    0x2d99293: ret
    */
    xp2::unimplemented(0x2d99290);
}

// XP2 pending 0x2d992a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::end() const {
    /* XP2 assembly
    0x2d992a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d992a4: ret
    */
    xp2::unimplemented(0x2d992a0);
}

// XP2 pending 0x2247420
DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247420: xorps  xmm0,xmm0
    0x2247423: movups XMMWORD PTR [rdi],xmm0
    0x2247426: mov    QWORD PTR [rdi+0x10],0x0
    0x224742e: ret
    */
    xp2::unimplemented(0x2247420);
}

// XP2 pending 0x2247fd0
DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247fd0: push   rbx
    0x2247fd1: mov    rbx,rdi
    0x2247fd4: call   1e0f380 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::clear()@plt>
    0x2247fd9: mov    rdi,rbx
    0x2247fdc: pop    rbx
    0x2247fdd: jmp    1e4f850 <std::__1::__vector_base<GameCore::Definition::ScenarioSpecificCommand*, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247fd0);
}

// XP2 pending 0x22a4c70
void DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::clear() {
    /* XP2 assembly
    0x22a4c70: push   r15
    0x22a4c72: push   r14
    0x22a4c74: push   rbx
    0x22a4c75: mov    r14,rdi
    0x22a4c78: mov    rbx,QWORD PTR [r14]
    0x22a4c7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4c7f: cmp    rbx,r15
    0x22a4c82: je     22a4ca7
    0x22a4c84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4c90: mov    rdi,QWORD PTR [rbx]
    0x22a4c93: test   rdi,rdi
    0x22a4c96: je     22a4c9e
    0x22a4c98: mov    rax,QWORD PTR [rdi]
    0x22a4c9b: call   QWORD PTR [rax+0x8]
    0x22a4c9e: add    rbx,0x8
    0x22a4ca2: cmp    r15,rbx
    0x22a4ca5: jne    22a4c90
    0x22a4ca7: mov    rax,QWORD PTR [r14]
    0x22a4caa: mov    QWORD PTR [r14+0x8],rax
    0x22a4cae: pop    rbx
    0x22a4caf: pop    r14
    0x22a4cb1: pop    r15
    0x22a4cb3: ret
    */
    xp2::unimplemented(0x22a4c70);
}

// XP2 pending 0x23028c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23028c0: mov    esi,esi
    0x23028c2: jmp    1e758e0 <std::__1::vector<GameCore::Definition::ScenarioSpecificCommand*, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x23028c0);
}

// XP2 pending 0x23028e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::size() const {
    /* XP2 assembly
    0x23028e0: mov    rax,QWORD PTR [rdi+0x8]
    0x23028e4: sub    rax,QWORD PTR [rdi]
    0x23028e7: shr    rax,0x3
    0x23028eb: ret
    */
    xp2::unimplemented(0x23028e0);
}

// XP2 pending 0x23028f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::push_back(GameCore::Definition::ScenarioSpecificCommand * value) {
    /* XP2 assembly
    0x23028f0: push   rax
    0x23028f1: mov    QWORD PTR [rsp],rsi
    0x23028f5: mov    rax,QWORD PTR [rdi+0x8]
    0x23028f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23028fd: jae    230290d
    0x23028ff: mov    rcx,QWORD PTR [rsp]
    0x2302903: mov    QWORD PTR [rax],rcx
    0x2302906: add    QWORD PTR [rdi+0x8],0x8
    0x230290b: pop    rax
    0x230290c: ret
    0x230290d: mov    rsi,rsp
    0x2302910: call   1e266f0 <void std::__1::vector<GameCore::Definition::ScenarioSpecificCommand*, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand*> >::__emplace_back_slow_path<GameCore::Definition::ScenarioSpecificCommand*>(GameCore::Definition::ScenarioSpecificCommand*&&)@plt>
    0x2302915: pop    rax
    0x2302916: ret
    */
    xp2::unimplemented(0x23028f0);
}

// XP2 pending 0x231e200
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::begin() {
    /* XP2 assembly
    0x231e200: mov    rax,QWORD PTR [rdi]
    0x231e203: ret
    */
    xp2::unimplemented(0x231e200);
}

// XP2 pending 0x231e210
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">>::end() {
    /* XP2 assembly
    0x231e210: mov    rax,QWORD PTR [rdi+0x8]
    0x231e214: ret
    */
    xp2::unimplemented(0x231e210);
}

// XP2 pending 0x2247480
DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247480: xorps  xmm0,xmm0
    0x2247483: movups XMMWORD PTR [rdi],xmm0
    0x2247486: mov    QWORD PTR [rdi+0x10],0x0
    0x224748e: ret
    */
    xp2::unimplemented(0x2247480);
}

// XP2 pending 0x2247f10
DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247f10: push   rbx
    0x2247f11: mov    rbx,rdi
    0x2247f14: call   1ed5bc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::clear()@plt>
    0x2247f19: mov    rdi,rbx
    0x2247f1c: pop    rbx
    0x2247f1d: jmp    1f9a160 <std::__1::__vector_base<GameCore::Definition::StartBiasFeature*, std::__1::allocator<GameCore::Definition::StartBiasFeature*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247f10);
}

// XP2 pending 0x228a190
const GameCore::Definition::StartBiasFeature * DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228a190: push   rbp
    0x228a191: push   r15
    0x228a193: push   r14
    0x228a195: push   rbx
    0x228a196: push   rax
    0x228a197: mov    r14d,esi
    0x228a19a: mov    rbp,QWORD PTR [rdi]
    0x228a19d: mov    r15,QWORD PTR [rdi+0x8]
    0x228a1a1: cmp    rbp,r15
    0x228a1a4: je     228a1ca
    0x228a1a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228a1b0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228a1b4: mov    rdi,rbx
    0x228a1b7: call   1f62ab0 <GameCore::Definition::StartBiasFeature::GetDatabaseRowId() const@plt>
    0x228a1bc: cmp    eax,r14d
    0x228a1bf: je     228a1cc
    0x228a1c1: add    rbp,0x8
    0x228a1c5: cmp    r15,rbp
    0x228a1c8: jne    228a1b0
    0x228a1ca: xor    ebx,ebx
    0x228a1cc: mov    rax,rbx
    0x228a1cf: add    rsp,0x8
    0x228a1d3: pop    rbx
    0x228a1d4: pop    r14
    0x228a1d6: pop    r15
    0x228a1d8: pop    rbp
    0x228a1d9: ret
    */
    xp2::unimplemented(0x228a190);
}

// XP2 pending 0x22a4f10
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::clear() {
    /* XP2 assembly
    0x22a4f10: push   r15
    0x22a4f12: push   r14
    0x22a4f14: push   rbx
    0x22a4f15: mov    r14,rdi
    0x22a4f18: mov    rbx,QWORD PTR [r14]
    0x22a4f1b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4f1f: cmp    rbx,r15
    0x22a4f22: je     22a4f47
    0x22a4f24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4f30: mov    rdi,QWORD PTR [rbx]
    0x22a4f33: test   rdi,rdi
    0x22a4f36: je     22a4f3e
    0x22a4f38: mov    rax,QWORD PTR [rdi]
    0x22a4f3b: call   QWORD PTR [rax+0x8]
    0x22a4f3e: add    rbx,0x8
    0x22a4f42: cmp    r15,rbx
    0x22a4f45: jne    22a4f30
    0x22a4f47: mov    rax,QWORD PTR [r14]
    0x22a4f4a: mov    QWORD PTR [r14+0x8],rax
    0x22a4f4e: pop    rbx
    0x22a4f4f: pop    r14
    0x22a4f51: pop    r15
    0x22a4f53: ret
    */
    xp2::unimplemented(0x22a4f10);
}

// XP2 pending 0x2305490
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2305490: mov    esi,esi
    0x2305492: jmp    1e50220 <std::__1::vector<GameCore::Definition::StartBiasFeature*, std::__1::allocator<GameCore::Definition::StartBiasFeature*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2305490);
}

// XP2 pending 0x23054b0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::size() const {
    /* XP2 assembly
    0x23054b0: mov    rax,QWORD PTR [rdi+0x8]
    0x23054b4: sub    rax,QWORD PTR [rdi]
    0x23054b7: shr    rax,0x3
    0x23054bb: ret
    */
    xp2::unimplemented(0x23054b0);
}

// XP2 pending 0x23054c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::push_back(GameCore::Definition::StartBiasFeature * value) {
    /* XP2 assembly
    0x23054c0: push   rax
    0x23054c1: mov    QWORD PTR [rsp],rsi
    0x23054c5: mov    rax,QWORD PTR [rdi+0x8]
    0x23054c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23054cd: jae    23054dd
    0x23054cf: mov    rcx,QWORD PTR [rsp]
    0x23054d3: mov    QWORD PTR [rax],rcx
    0x23054d6: add    QWORD PTR [rdi+0x8],0x8
    0x23054db: pop    rax
    0x23054dc: ret
    0x23054dd: mov    rsi,rsp
    0x23054e0: call   1f9db50 <void std::__1::vector<GameCore::Definition::StartBiasFeature*, std::__1::allocator<GameCore::Definition::StartBiasFeature*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasFeature*>(GameCore::Definition::StartBiasFeature*&&)@plt>
    0x23054e5: pop    rax
    0x23054e6: ret
    */
    xp2::unimplemented(0x23054c0);
}

// XP2 pending 0x231e430
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::begin() {
    /* XP2 assembly
    0x231e430: mov    rax,QWORD PTR [rdi]
    0x231e433: ret
    */
    xp2::unimplemented(0x231e430);
}

// XP2 pending 0x231e440
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::end() {
    /* XP2 assembly
    0x231e440: mov    rax,QWORD PTR [rdi+0x8]
    0x231e444: ret
    */
    xp2::unimplemented(0x231e440);
}

// XP2 pending 0x2247490
DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247490: xorps  xmm0,xmm0
    0x2247493: movups XMMWORD PTR [rdi],xmm0
    0x2247496: mov    QWORD PTR [rdi+0x10],0x0
    0x224749e: ret
    */
    xp2::unimplemented(0x2247490);
}

// XP2 pending 0x2247ef0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247ef0: push   rbx
    0x2247ef1: mov    rbx,rdi
    0x2247ef4: call   1e2e440 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::clear()@plt>
    0x2247ef9: mov    rdi,rbx
    0x2247efc: pop    rbx
    0x2247efd: jmp    1eb2810 <std::__1::__vector_base<GameCore::Definition::StartBiasResource*, std::__1::allocator<GameCore::Definition::StartBiasResource*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247ef0);
}

// XP2 pending 0x228a510
const GameCore::Definition::StartBiasResource * DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228a510: push   rbp
    0x228a511: push   r15
    0x228a513: push   r14
    0x228a515: push   rbx
    0x228a516: push   rax
    0x228a517: mov    r14d,esi
    0x228a51a: mov    rbp,QWORD PTR [rdi]
    0x228a51d: mov    r15,QWORD PTR [rdi+0x8]
    0x228a521: cmp    rbp,r15
    0x228a524: je     228a54a
    0x228a526: cs nop WORD PTR [rax+rax*1+0x0]
    0x228a530: mov    rbx,QWORD PTR [rbp+0x0]
    0x228a534: mov    rdi,rbx
    0x228a537: call   1e531f0 <GameCore::Definition::StartBiasResource::GetDatabaseRowId() const@plt>
    0x228a53c: cmp    eax,r14d
    0x228a53f: je     228a54c
    0x228a541: add    rbp,0x8
    0x228a545: cmp    r15,rbp
    0x228a548: jne    228a530
    0x228a54a: xor    ebx,ebx
    0x228a54c: mov    rax,rbx
    0x228a54f: add    rsp,0x8
    0x228a553: pop    rbx
    0x228a554: pop    r14
    0x228a556: pop    r15
    0x228a558: pop    rbp
    0x228a559: ret
    */
    xp2::unimplemented(0x228a510);
}

// XP2 pending 0x22a4f80
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::clear() {
    /* XP2 assembly
    0x22a4f80: push   r15
    0x22a4f82: push   r14
    0x22a4f84: push   rbx
    0x22a4f85: mov    r14,rdi
    0x22a4f88: mov    rbx,QWORD PTR [r14]
    0x22a4f8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4f8f: cmp    rbx,r15
    0x22a4f92: je     22a4fb7
    0x22a4f94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4fa0: mov    rdi,QWORD PTR [rbx]
    0x22a4fa3: test   rdi,rdi
    0x22a4fa6: je     22a4fae
    0x22a4fa8: mov    rax,QWORD PTR [rdi]
    0x22a4fab: call   QWORD PTR [rax+0x8]
    0x22a4fae: add    rbx,0x8
    0x22a4fb2: cmp    r15,rbx
    0x22a4fb5: jne    22a4fa0
    0x22a4fb7: mov    rax,QWORD PTR [r14]
    0x22a4fba: mov    QWORD PTR [r14+0x8],rax
    0x22a4fbe: pop    rbx
    0x22a4fbf: pop    r14
    0x22a4fc1: pop    r15
    0x22a4fc3: ret
    */
    xp2::unimplemented(0x22a4f80);
}

// XP2 pending 0x2305790
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2305790: mov    esi,esi
    0x2305792: jmp    1f51000 <std::__1::vector<GameCore::Definition::StartBiasResource*, std::__1::allocator<GameCore::Definition::StartBiasResource*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2305790);
}

// XP2 pending 0x23057b0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::size() const {
    /* XP2 assembly
    0x23057b0: mov    rax,QWORD PTR [rdi+0x8]
    0x23057b4: sub    rax,QWORD PTR [rdi]
    0x23057b7: shr    rax,0x3
    0x23057bb: ret
    */
    xp2::unimplemented(0x23057b0);
}

// XP2 pending 0x23057c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::push_back(GameCore::Definition::StartBiasResource * value) {
    /* XP2 assembly
    0x23057c0: push   rax
    0x23057c1: mov    QWORD PTR [rsp],rsi
    0x23057c5: mov    rax,QWORD PTR [rdi+0x8]
    0x23057c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23057cd: jae    23057dd
    0x23057cf: mov    rcx,QWORD PTR [rsp]
    0x23057d3: mov    QWORD PTR [rax],rcx
    0x23057d6: add    QWORD PTR [rdi+0x8],0x8
    0x23057db: pop    rax
    0x23057dc: ret
    0x23057dd: mov    rsi,rsp
    0x23057e0: call   1eb1370 <void std::__1::vector<GameCore::Definition::StartBiasResource*, std::__1::allocator<GameCore::Definition::StartBiasResource*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasResource*>(GameCore::Definition::StartBiasResource*&&)@plt>
    0x23057e5: pop    rax
    0x23057e6: ret
    */
    xp2::unimplemented(0x23057c0);
}

// XP2 pending 0x231e460
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::begin() {
    /* XP2 assembly
    0x231e460: mov    rax,QWORD PTR [rdi]
    0x231e463: ret
    */
    xp2::unimplemented(0x231e460);
}

// XP2 pending 0x231e470
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::end() {
    /* XP2 assembly
    0x231e470: mov    rax,QWORD PTR [rdi+0x8]
    0x231e474: ret
    */
    xp2::unimplemented(0x231e470);
}

// XP2 pending 0x22474b0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::DefinitionCollection() {
    /* XP2 assembly
    0x22474b0: xorps  xmm0,xmm0
    0x22474b3: movups XMMWORD PTR [rdi],xmm0
    0x22474b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22474be: ret
    */
    xp2::unimplemented(0x22474b0);
}

// XP2 pending 0x2247eb0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247eb0: push   rbx
    0x2247eb1: mov    rbx,rdi
    0x2247eb4: call   1e1cf90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::clear()@plt>
    0x2247eb9: mov    rdi,rbx
    0x2247ebc: pop    rbx
    0x2247ebd: jmp    1eb89d0 <std::__1::__vector_base<GameCore::Definition::StartBiasTerrain*, std::__1::allocator<GameCore::Definition::StartBiasTerrain*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247eb0);
}

// XP2 pending 0x228ac10
const GameCore::Definition::StartBiasTerrain * DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228ac10: push   rbp
    0x228ac11: push   r15
    0x228ac13: push   r14
    0x228ac15: push   rbx
    0x228ac16: push   rax
    0x228ac17: mov    r14d,esi
    0x228ac1a: mov    rbp,QWORD PTR [rdi]
    0x228ac1d: mov    r15,QWORD PTR [rdi+0x8]
    0x228ac21: cmp    rbp,r15
    0x228ac24: je     228ac4a
    0x228ac26: cs nop WORD PTR [rax+rax*1+0x0]
    0x228ac30: mov    rbx,QWORD PTR [rbp+0x0]
    0x228ac34: mov    rdi,rbx
    0x228ac37: call   1f07f90 <GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const@plt>
    0x228ac3c: cmp    eax,r14d
    0x228ac3f: je     228ac4c
    0x228ac41: add    rbp,0x8
    0x228ac45: cmp    r15,rbp
    0x228ac48: jne    228ac30
    0x228ac4a: xor    ebx,ebx
    0x228ac4c: mov    rax,rbx
    0x228ac4f: add    rsp,0x8
    0x228ac53: pop    rbx
    0x228ac54: pop    r14
    0x228ac56: pop    r15
    0x228ac58: pop    rbp
    0x228ac59: ret
    */
    xp2::unimplemented(0x228ac10);
}

// XP2 pending 0x22a5060
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::clear() {
    /* XP2 assembly
    0x22a5060: push   r15
    0x22a5062: push   r14
    0x22a5064: push   rbx
    0x22a5065: mov    r14,rdi
    0x22a5068: mov    rbx,QWORD PTR [r14]
    0x22a506b: mov    r15,QWORD PTR [r14+0x8]
    0x22a506f: cmp    rbx,r15
    0x22a5072: je     22a5097
    0x22a5074: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5080: mov    rdi,QWORD PTR [rbx]
    0x22a5083: test   rdi,rdi
    0x22a5086: je     22a508e
    0x22a5088: mov    rax,QWORD PTR [rdi]
    0x22a508b: call   QWORD PTR [rax+0x8]
    0x22a508e: add    rbx,0x8
    0x22a5092: cmp    r15,rbx
    0x22a5095: jne    22a5080
    0x22a5097: mov    rax,QWORD PTR [r14]
    0x22a509a: mov    QWORD PTR [r14+0x8],rax
    0x22a509e: pop    rbx
    0x22a509f: pop    r14
    0x22a50a1: pop    r15
    0x22a50a3: ret
    */
    xp2::unimplemented(0x22a5060);
}

// XP2 pending 0x23062c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23062c0: mov    esi,esi
    0x23062c2: jmp    1e6b450 <std::__1::vector<GameCore::Definition::StartBiasTerrain*, std::__1::allocator<GameCore::Definition::StartBiasTerrain*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x23062c0);
}

// XP2 pending 0x23062e0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::size() const {
    /* XP2 assembly
    0x23062e0: mov    rax,QWORD PTR [rdi+0x8]
    0x23062e4: sub    rax,QWORD PTR [rdi]
    0x23062e7: shr    rax,0x3
    0x23062eb: ret
    */
    xp2::unimplemented(0x23062e0);
}

// XP2 pending 0x23062f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::push_back(GameCore::Definition::StartBiasTerrain * value) {
    /* XP2 assembly
    0x23062f0: push   rax
    0x23062f1: mov    QWORD PTR [rsp],rsi
    0x23062f5: mov    rax,QWORD PTR [rdi+0x8]
    0x23062f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23062fd: jae    230630d
    0x23062ff: mov    rcx,QWORD PTR [rsp]
    0x2306303: mov    QWORD PTR [rax],rcx
    0x2306306: add    QWORD PTR [rdi+0x8],0x8
    0x230630b: pop    rax
    0x230630c: ret
    0x230630d: mov    rsi,rsp
    0x2306310: call   1ed5cb0 <void std::__1::vector<GameCore::Definition::StartBiasTerrain*, std::__1::allocator<GameCore::Definition::StartBiasTerrain*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasTerrain*>(GameCore::Definition::StartBiasTerrain*&&)@plt>
    0x2306315: pop    rax
    0x2306316: ret
    */
    xp2::unimplemented(0x23062f0);
}

// XP2 pending 0x231e4f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::begin() {
    /* XP2 assembly
    0x231e4f0: mov    rax,QWORD PTR [rdi]
    0x231e4f3: ret
    */
    xp2::unimplemented(0x231e4f0);
}

// XP2 pending 0x231e500
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::end() {
    /* XP2 assembly
    0x231e500: mov    rax,QWORD PTR [rdi+0x8]
    0x231e504: ret
    */
    xp2::unimplemented(0x231e500);
}

// XP2 pending 0x22474e0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::DefinitionCollection() {
    /* XP2 assembly
    0x22474e0: xorps  xmm0,xmm0
    0x22474e3: movups XMMWORD PTR [rdi],xmm0
    0x22474e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22474ee: ret
    */
    xp2::unimplemented(0x22474e0);
}

// XP2 pending 0x2247e50
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247e50: push   rbx
    0x2247e51: mov    rbx,rdi
    0x2247e54: call   1f9f470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::clear()@plt>
    0x2247e59: mov    rdi,rbx
    0x2247e5c: pop    rbx
    0x2247e5d: jmp    1e55d20 <std::__1::__vector_base<GameCore::Definition::StartingBoostedCivic*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247e50);
}

// XP2 pending 0x22916b0
const GameCore::Definition::StartingBoostedCivic * DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22916b0: push   rbp
    0x22916b1: push   r15
    0x22916b3: push   r14
    0x22916b5: push   rbx
    0x22916b6: push   rax
    0x22916b7: mov    r14d,esi
    0x22916ba: mov    rbp,QWORD PTR [rdi]
    0x22916bd: mov    r15,QWORD PTR [rdi+0x8]
    0x22916c1: cmp    rbp,r15
    0x22916c4: je     22916ea
    0x22916c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22916d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22916d4: mov    rdi,rbx
    0x22916d7: call   1ee5f70 <GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const@plt>
    0x22916dc: cmp    eax,r14d
    0x22916df: je     22916ec
    0x22916e1: add    rbp,0x8
    0x22916e5: cmp    r15,rbp
    0x22916e8: jne    22916d0
    0x22916ea: xor    ebx,ebx
    0x22916ec: mov    rax,rbx
    0x22916ef: add    rsp,0x8
    0x22916f3: pop    rbx
    0x22916f4: pop    r14
    0x22916f6: pop    r15
    0x22916f8: pop    rbp
    0x22916f9: ret
    */
    xp2::unimplemented(0x22916b0);
}

// XP2 pending 0x22a51b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::clear() {
    /* XP2 assembly
    0x22a51b0: push   r15
    0x22a51b2: push   r14
    0x22a51b4: push   rbx
    0x22a51b5: mov    r14,rdi
    0x22a51b8: mov    rbx,QWORD PTR [r14]
    0x22a51bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a51bf: cmp    rbx,r15
    0x22a51c2: je     22a51e7
    0x22a51c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a51d0: mov    rdi,QWORD PTR [rbx]
    0x22a51d3: test   rdi,rdi
    0x22a51d6: je     22a51de
    0x22a51d8: mov    rax,QWORD PTR [rdi]
    0x22a51db: call   QWORD PTR [rax+0x8]
    0x22a51de: add    rbx,0x8
    0x22a51e2: cmp    r15,rbx
    0x22a51e5: jne    22a51d0
    0x22a51e7: mov    rax,QWORD PTR [r14]
    0x22a51ea: mov    QWORD PTR [r14+0x8],rax
    0x22a51ee: pop    rbx
    0x22a51ef: pop    r14
    0x22a51f1: pop    r15
    0x22a51f3: ret
    */
    xp2::unimplemented(0x22a51b0);
}

// XP2 pending 0x2307620
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307620: mov    esi,esi
    0x2307622: jmp    1e08630 <std::__1::vector<GameCore::Definition::StartingBoostedCivic*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2307620);
}

// XP2 pending 0x2307640
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::size() const {
    /* XP2 assembly
    0x2307640: mov    rax,QWORD PTR [rdi+0x8]
    0x2307644: sub    rax,QWORD PTR [rdi]
    0x2307647: shr    rax,0x3
    0x230764b: ret
    */
    xp2::unimplemented(0x2307640);
}

// XP2 pending 0x2307650
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::push_back(GameCore::Definition::StartingBoostedCivic * value) {
    /* XP2 assembly
    0x2307650: push   rax
    0x2307651: mov    QWORD PTR [rsp],rsi
    0x2307655: mov    rax,QWORD PTR [rdi+0x8]
    0x2307659: cmp    rax,QWORD PTR [rdi+0x10]
    0x230765d: jae    230766d
    0x230765f: mov    rcx,QWORD PTR [rsp]
    0x2307663: mov    QWORD PTR [rax],rcx
    0x2307666: add    QWORD PTR [rdi+0x8],0x8
    0x230766b: pop    rax
    0x230766c: ret
    0x230766d: mov    rsi,rsp
    0x2307670: call   1e9d600 <void std::__1::vector<GameCore::Definition::StartingBoostedCivic*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedCivic*>(GameCore::Definition::StartingBoostedCivic*&&)@plt>
    0x2307675: pop    rax
    0x2307676: ret
    */
    xp2::unimplemented(0x2307650);
}

// XP2 pending 0x231e600
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::begin() {
    /* XP2 assembly
    0x231e600: mov    rax,QWORD PTR [rdi]
    0x231e603: ret
    */
    xp2::unimplemented(0x231e600);
}

// XP2 pending 0x231e610
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::end() {
    /* XP2 assembly
    0x231e610: mov    rax,QWORD PTR [rdi+0x8]
    0x231e614: ret
    */
    xp2::unimplemented(0x231e610);
}

// XP2 pending 0x22474f0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::DefinitionCollection() {
    /* XP2 assembly
    0x22474f0: xorps  xmm0,xmm0
    0x22474f3: movups XMMWORD PTR [rdi],xmm0
    0x22474f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22474fe: ret
    */
    xp2::unimplemented(0x22474f0);
}

// XP2 pending 0x2247e30
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247e30: push   rbx
    0x2247e31: mov    rbx,rdi
    0x2247e34: call   1e66310 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::clear()@plt>
    0x2247e39: mov    rdi,rbx
    0x2247e3c: pop    rbx
    0x2247e3d: jmp    1f06530 <std::__1::__vector_base<GameCore::Definition::StartingBoostedTechnology*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247e30);
}

// XP2 pending 0x2292160
const GameCore::Definition::StartingBoostedTechnology * DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2292160: push   rbp
    0x2292161: push   r15
    0x2292163: push   r14
    0x2292165: push   rbx
    0x2292166: push   rax
    0x2292167: mov    r14d,esi
    0x229216a: mov    rbp,QWORD PTR [rdi]
    0x229216d: mov    r15,QWORD PTR [rdi+0x8]
    0x2292171: cmp    rbp,r15
    0x2292174: je     229219a
    0x2292176: cs nop WORD PTR [rax+rax*1+0x0]
    0x2292180: mov    rbx,QWORD PTR [rbp+0x0]
    0x2292184: mov    rdi,rbx
    0x2292187: call   1f1efb0 <GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const@plt>
    0x229218c: cmp    eax,r14d
    0x229218f: je     229219c
    0x2292191: add    rbp,0x8
    0x2292195: cmp    r15,rbp
    0x2292198: jne    2292180
    0x229219a: xor    ebx,ebx
    0x229219c: mov    rax,rbx
    0x229219f: add    rsp,0x8
    0x22921a3: pop    rbx
    0x22921a4: pop    r14
    0x22921a6: pop    r15
    0x22921a8: pop    rbp
    0x22921a9: ret
    */
    xp2::unimplemented(0x2292160);
}

// XP2 pending 0x22a5220
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::clear() {
    /* XP2 assembly
    0x22a5220: push   r15
    0x22a5222: push   r14
    0x22a5224: push   rbx
    0x22a5225: mov    r14,rdi
    0x22a5228: mov    rbx,QWORD PTR [r14]
    0x22a522b: mov    r15,QWORD PTR [r14+0x8]
    0x22a522f: cmp    rbx,r15
    0x22a5232: je     22a5257
    0x22a5234: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5240: mov    rdi,QWORD PTR [rbx]
    0x22a5243: test   rdi,rdi
    0x22a5246: je     22a524e
    0x22a5248: mov    rax,QWORD PTR [rdi]
    0x22a524b: call   QWORD PTR [rax+0x8]
    0x22a524e: add    rbx,0x8
    0x22a5252: cmp    r15,rbx
    0x22a5255: jne    22a5240
    0x22a5257: mov    rax,QWORD PTR [r14]
    0x22a525a: mov    QWORD PTR [r14+0x8],rax
    0x22a525e: pop    rbx
    0x22a525f: pop    r14
    0x22a5261: pop    r15
    0x22a5263: ret
    */
    xp2::unimplemented(0x22a5220);
}

// XP2 pending 0x2307920
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307920: mov    esi,esi
    0x2307922: jmp    1e23360 <std::__1::vector<GameCore::Definition::StartingBoostedTechnology*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2307920);
}

// XP2 pending 0x2307940
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::size() const {
    /* XP2 assembly
    0x2307940: mov    rax,QWORD PTR [rdi+0x8]
    0x2307944: sub    rax,QWORD PTR [rdi]
    0x2307947: shr    rax,0x3
    0x230794b: ret
    */
    xp2::unimplemented(0x2307940);
}

// XP2 pending 0x2307950
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::push_back(GameCore::Definition::StartingBoostedTechnology * value) {
    /* XP2 assembly
    0x2307950: push   rax
    0x2307951: mov    QWORD PTR [rsp],rsi
    0x2307955: mov    rax,QWORD PTR [rdi+0x8]
    0x2307959: cmp    rax,QWORD PTR [rdi+0x10]
    0x230795d: jae    230796d
    0x230795f: mov    rcx,QWORD PTR [rsp]
    0x2307963: mov    QWORD PTR [rax],rcx
    0x2307966: add    QWORD PTR [rdi+0x8],0x8
    0x230796b: pop    rax
    0x230796c: ret
    0x230796d: mov    rsi,rsp
    0x2307970: call   1ede250 <void std::__1::vector<GameCore::Definition::StartingBoostedTechnology*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedTechnology*>(GameCore::Definition::StartingBoostedTechnology*&&)@plt>
    0x2307975: pop    rax
    0x2307976: ret
    */
    xp2::unimplemented(0x2307950);
}

// XP2 pending 0x231e630
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::begin() {
    /* XP2 assembly
    0x231e630: mov    rax,QWORD PTR [rdi]
    0x231e633: ret
    */
    xp2::unimplemented(0x231e630);
}

// XP2 pending 0x231e640
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::end() {
    /* XP2 assembly
    0x231e640: mov    rax,QWORD PTR [rdi+0x8]
    0x231e644: ret
    */
    xp2::unimplemented(0x231e640);
}

// XP2 pending 0x2247500
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247500: xorps  xmm0,xmm0
    0x2247503: movups XMMWORD PTR [rdi],xmm0
    0x2247506: mov    QWORD PTR [rdi+0x10],0x0
    0x224750e: ret
    */
    xp2::unimplemented(0x2247500);
}

// XP2 pending 0x2247e10
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247e10: push   rbx
    0x2247e11: mov    rbx,rdi
    0x2247e14: call   1ef17e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::clear()@plt>
    0x2247e19: mov    rdi,rbx
    0x2247e1c: pop    rbx
    0x2247e1d: jmp    1f0a030 <std::__1::__vector_base<GameCore::Definition::StartingBuilding*, std::__1::allocator<GameCore::Definition::StartingBuilding*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247e10);
}

// XP2 pending 0x2285f80
const GameCore::Definition::StartingBuilding * DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2285f80: push   rbp
    0x2285f81: push   r15
    0x2285f83: push   r14
    0x2285f85: push   rbx
    0x2285f86: push   rax
    0x2285f87: mov    r14d,esi
    0x2285f8a: mov    rbp,QWORD PTR [rdi]
    0x2285f8d: mov    r15,QWORD PTR [rdi+0x8]
    0x2285f91: cmp    rbp,r15
    0x2285f94: je     2285fba
    0x2285f96: cs nop WORD PTR [rax+rax*1+0x0]
    0x2285fa0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2285fa4: mov    rdi,rbx
    0x2285fa7: call   1f6e370 <GameCore::Definition::StartingBuilding::GetDatabaseRowId() const@plt>
    0x2285fac: cmp    eax,r14d
    0x2285faf: je     2285fbc
    0x2285fb1: add    rbp,0x8
    0x2285fb5: cmp    r15,rbp
    0x2285fb8: jne    2285fa0
    0x2285fba: xor    ebx,ebx
    0x2285fbc: mov    rax,rbx
    0x2285fbf: add    rsp,0x8
    0x2285fc3: pop    rbx
    0x2285fc4: pop    r14
    0x2285fc6: pop    r15
    0x2285fc8: pop    rbp
    0x2285fc9: ret
    */
    xp2::unimplemented(0x2285f80);
}

// XP2 pending 0x22a5290
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::clear() {
    /* XP2 assembly
    0x22a5290: push   r15
    0x22a5292: push   r14
    0x22a5294: push   rbx
    0x22a5295: mov    r14,rdi
    0x22a5298: mov    rbx,QWORD PTR [r14]
    0x22a529b: mov    r15,QWORD PTR [r14+0x8]
    0x22a529f: cmp    rbx,r15
    0x22a52a2: je     22a52c7
    0x22a52a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a52b0: mov    rdi,QWORD PTR [rbx]
    0x22a52b3: test   rdi,rdi
    0x22a52b6: je     22a52be
    0x22a52b8: mov    rax,QWORD PTR [rdi]
    0x22a52bb: call   QWORD PTR [rax+0x8]
    0x22a52be: add    rbx,0x8
    0x22a52c2: cmp    r15,rbx
    0x22a52c5: jne    22a52b0
    0x22a52c7: mov    rax,QWORD PTR [r14]
    0x22a52ca: mov    QWORD PTR [r14+0x8],rax
    0x22a52ce: pop    rbx
    0x22a52cf: pop    r14
    0x22a52d1: pop    r15
    0x22a52d3: ret
    */
    xp2::unimplemented(0x22a5290);
}

// XP2 pending 0x2307c20
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307c20: mov    esi,esi
    0x2307c22: jmp    1f1c530 <std::__1::vector<GameCore::Definition::StartingBuilding*, std::__1::allocator<GameCore::Definition::StartingBuilding*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2307c20);
}

// XP2 pending 0x2307c40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::size() const {
    /* XP2 assembly
    0x2307c40: mov    rax,QWORD PTR [rdi+0x8]
    0x2307c44: sub    rax,QWORD PTR [rdi]
    0x2307c47: shr    rax,0x3
    0x2307c4b: ret
    */
    xp2::unimplemented(0x2307c40);
}

// XP2 pending 0x2307c50
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::push_back(GameCore::Definition::StartingBuilding * value) {
    /* XP2 assembly
    0x2307c50: push   rax
    0x2307c51: mov    QWORD PTR [rsp],rsi
    0x2307c55: mov    rax,QWORD PTR [rdi+0x8]
    0x2307c59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2307c5d: jae    2307c6d
    0x2307c5f: mov    rcx,QWORD PTR [rsp]
    0x2307c63: mov    QWORD PTR [rax],rcx
    0x2307c66: add    QWORD PTR [rdi+0x8],0x8
    0x2307c6b: pop    rax
    0x2307c6c: ret
    0x2307c6d: mov    rsi,rsp
    0x2307c70: call   1f6ab10 <void std::__1::vector<GameCore::Definition::StartingBuilding*, std::__1::allocator<GameCore::Definition::StartingBuilding*> >::__emplace_back_slow_path<GameCore::Definition::StartingBuilding*>(GameCore::Definition::StartingBuilding*&&)@plt>
    0x2307c75: pop    rax
    0x2307c76: ret
    */
    xp2::unimplemented(0x2307c50);
}

// XP2 pending 0x231e660
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::begin() {
    /* XP2 assembly
    0x231e660: mov    rax,QWORD PTR [rdi]
    0x231e663: ret
    */
    xp2::unimplemented(0x231e660);
}

// XP2 pending 0x231e670
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::end() {
    /* XP2 assembly
    0x231e670: mov    rax,QWORD PTR [rdi+0x8]
    0x231e674: ret
    */
    xp2::unimplemented(0x231e670);
}

// XP2 pending 0x2247510
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247510: xorps  xmm0,xmm0
    0x2247513: movups XMMWORD PTR [rdi],xmm0
    0x2247516: mov    QWORD PTR [rdi+0x10],0x0
    0x224751e: ret
    */
    xp2::unimplemented(0x2247510);
}

// XP2 pending 0x2247df0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247df0: push   rbx
    0x2247df1: mov    rbx,rdi
    0x2247df4: call   1e07df0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::clear()@plt>
    0x2247df9: mov    rdi,rbx
    0x2247dfc: pop    rbx
    0x2247dfd: jmp    1e27ae0 <std::__1::__vector_base<GameCore::Definition::StartingCivic*, std::__1::allocator<GameCore::Definition::StartingCivic*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247df0);
}

// XP2 pending 0x2289250
const GameCore::Definition::StartingCivic * DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2289250: push   rbp
    0x2289251: push   r15
    0x2289253: push   r14
    0x2289255: push   rbx
    0x2289256: push   rax
    0x2289257: mov    r14d,esi
    0x228925a: mov    rbp,QWORD PTR [rdi]
    0x228925d: mov    r15,QWORD PTR [rdi+0x8]
    0x2289261: cmp    rbp,r15
    0x2289264: je     228928a
    0x2289266: cs nop WORD PTR [rax+rax*1+0x0]
    0x2289270: mov    rbx,QWORD PTR [rbp+0x0]
    0x2289274: mov    rdi,rbx
    0x2289277: call   1e25430 <GameCore::Definition::StartingCivic::GetDatabaseRowId() const@plt>
    0x228927c: cmp    eax,r14d
    0x228927f: je     228928c
    0x2289281: add    rbp,0x8
    0x2289285: cmp    r15,rbp
    0x2289288: jne    2289270
    0x228928a: xor    ebx,ebx
    0x228928c: mov    rax,rbx
    0x228928f: add    rsp,0x8
    0x2289293: pop    rbx
    0x2289294: pop    r14
    0x2289296: pop    r15
    0x2289298: pop    rbp
    0x2289299: ret
    */
    xp2::unimplemented(0x2289250);
}

// XP2 pending 0x22a5300
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::clear() {
    /* XP2 assembly
    0x22a5300: push   r15
    0x22a5302: push   r14
    0x22a5304: push   rbx
    0x22a5305: mov    r14,rdi
    0x22a5308: mov    rbx,QWORD PTR [r14]
    0x22a530b: mov    r15,QWORD PTR [r14+0x8]
    0x22a530f: cmp    rbx,r15
    0x22a5312: je     22a5337
    0x22a5314: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5320: mov    rdi,QWORD PTR [rbx]
    0x22a5323: test   rdi,rdi
    0x22a5326: je     22a532e
    0x22a5328: mov    rax,QWORD PTR [rdi]
    0x22a532b: call   QWORD PTR [rax+0x8]
    0x22a532e: add    rbx,0x8
    0x22a5332: cmp    r15,rbx
    0x22a5335: jne    22a5320
    0x22a5337: mov    rax,QWORD PTR [r14]
    0x22a533a: mov    QWORD PTR [r14+0x8],rax
    0x22a533e: pop    rbx
    0x22a533f: pop    r14
    0x22a5341: pop    r15
    0x22a5343: ret
    */
    xp2::unimplemented(0x22a5300);
}

// XP2 pending 0x2307f20
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307f20: mov    esi,esi
    0x2307f22: jmp    1f9add0 <std::__1::vector<GameCore::Definition::StartingCivic*, std::__1::allocator<GameCore::Definition::StartingCivic*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2307f20);
}

// XP2 pending 0x2307f40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::size() const {
    /* XP2 assembly
    0x2307f40: mov    rax,QWORD PTR [rdi+0x8]
    0x2307f44: sub    rax,QWORD PTR [rdi]
    0x2307f47: shr    rax,0x3
    0x2307f4b: ret
    */
    xp2::unimplemented(0x2307f40);
}

// XP2 pending 0x2307f50
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::push_back(GameCore::Definition::StartingCivic * value) {
    /* XP2 assembly
    0x2307f50: push   rax
    0x2307f51: mov    QWORD PTR [rsp],rsi
    0x2307f55: mov    rax,QWORD PTR [rdi+0x8]
    0x2307f59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2307f5d: jae    2307f6d
    0x2307f5f: mov    rcx,QWORD PTR [rsp]
    0x2307f63: mov    QWORD PTR [rax],rcx
    0x2307f66: add    QWORD PTR [rdi+0x8],0x8
    0x2307f6b: pop    rax
    0x2307f6c: ret
    0x2307f6d: mov    rsi,rsp
    0x2307f70: call   1eabf20 <void std::__1::vector<GameCore::Definition::StartingCivic*, std::__1::allocator<GameCore::Definition::StartingCivic*> >::__emplace_back_slow_path<GameCore::Definition::StartingCivic*>(GameCore::Definition::StartingCivic*&&)@plt>
    0x2307f75: pop    rax
    0x2307f76: ret
    */
    xp2::unimplemented(0x2307f50);
}

// XP2 pending 0x231e690
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::begin() {
    /* XP2 assembly
    0x231e690: mov    rax,QWORD PTR [rdi]
    0x231e693: ret
    */
    xp2::unimplemented(0x231e690);
}

// XP2 pending 0x231e6a0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::end() {
    /* XP2 assembly
    0x231e6a0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e6a4: ret
    */
    xp2::unimplemented(0x231e6a0);
}

// XP2 pending 0x2247520
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247520: xorps  xmm0,xmm0
    0x2247523: movups XMMWORD PTR [rdi],xmm0
    0x2247526: mov    QWORD PTR [rdi+0x10],0x0
    0x224752e: ret
    */
    xp2::unimplemented(0x2247520);
}

// XP2 pending 0x2247dd0
DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247dd0: push   rbx
    0x2247dd1: mov    rbx,rdi
    0x2247dd4: call   1e20e30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::clear()@plt>
    0x2247dd9: mov    rdi,rbx
    0x2247ddc: pop    rbx
    0x2247ddd: jmp    1f8d310 <std::__1::__vector_base<GameCore::Definition::StartingGovernment*, std::__1::allocator<GameCore::Definition::StartingGovernment*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247dd0);
}

// XP2 pending 0x2291de0
const GameCore::Definition::StartingGovernment * DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2291de0: push   rbp
    0x2291de1: push   r15
    0x2291de3: push   r14
    0x2291de5: push   rbx
    0x2291de6: push   rax
    0x2291de7: mov    r14d,esi
    0x2291dea: mov    rbp,QWORD PTR [rdi]
    0x2291ded: mov    r15,QWORD PTR [rdi+0x8]
    0x2291df1: cmp    rbp,r15
    0x2291df4: je     2291e1a
    0x2291df6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2291e00: mov    rbx,QWORD PTR [rbp+0x0]
    0x2291e04: mov    rdi,rbx
    0x2291e07: call   1e6d5c0 <GameCore::Definition::StartingGovernment::GetDatabaseRowId() const@plt>
    0x2291e0c: cmp    eax,r14d
    0x2291e0f: je     2291e1c
    0x2291e11: add    rbp,0x8
    0x2291e15: cmp    r15,rbp
    0x2291e18: jne    2291e00
    0x2291e1a: xor    ebx,ebx
    0x2291e1c: mov    rax,rbx
    0x2291e1f: add    rsp,0x8
    0x2291e23: pop    rbx
    0x2291e24: pop    r14
    0x2291e26: pop    r15
    0x2291e28: pop    rbp
    0x2291e29: ret
    */
    xp2::unimplemented(0x2291de0);
}

// XP2 pending 0x22a5370
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::clear() {
    /* XP2 assembly
    0x22a5370: push   r15
    0x22a5372: push   r14
    0x22a5374: push   rbx
    0x22a5375: mov    r14,rdi
    0x22a5378: mov    rbx,QWORD PTR [r14]
    0x22a537b: mov    r15,QWORD PTR [r14+0x8]
    0x22a537f: cmp    rbx,r15
    0x22a5382: je     22a53a7
    0x22a5384: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5390: mov    rdi,QWORD PTR [rbx]
    0x22a5393: test   rdi,rdi
    0x22a5396: je     22a539e
    0x22a5398: mov    rax,QWORD PTR [rdi]
    0x22a539b: call   QWORD PTR [rax+0x8]
    0x22a539e: add    rbx,0x8
    0x22a53a2: cmp    r15,rbx
    0x22a53a5: jne    22a5390
    0x22a53a7: mov    rax,QWORD PTR [r14]
    0x22a53aa: mov    QWORD PTR [r14+0x8],rax
    0x22a53ae: pop    rbx
    0x22a53af: pop    r14
    0x22a53b1: pop    r15
    0x22a53b3: ret
    */
    xp2::unimplemented(0x22a5370);
}

// XP2 pending 0x2308220
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2308220: mov    esi,esi
    0x2308222: jmp    1eb16f0 <std::__1::vector<GameCore::Definition::StartingGovernment*, std::__1::allocator<GameCore::Definition::StartingGovernment*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2308220);
}

// XP2 pending 0x2308240
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::size() const {
    /* XP2 assembly
    0x2308240: mov    rax,QWORD PTR [rdi+0x8]
    0x2308244: sub    rax,QWORD PTR [rdi]
    0x2308247: shr    rax,0x3
    0x230824b: ret
    */
    xp2::unimplemented(0x2308240);
}

// XP2 pending 0x2308250
void DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::push_back(GameCore::Definition::StartingGovernment * value) {
    /* XP2 assembly
    0x2308250: push   rax
    0x2308251: mov    QWORD PTR [rsp],rsi
    0x2308255: mov    rax,QWORD PTR [rdi+0x8]
    0x2308259: cmp    rax,QWORD PTR [rdi+0x10]
    0x230825d: jae    230826d
    0x230825f: mov    rcx,QWORD PTR [rsp]
    0x2308263: mov    QWORD PTR [rax],rcx
    0x2308266: add    QWORD PTR [rdi+0x8],0x8
    0x230826b: pop    rax
    0x230826c: ret
    0x230826d: mov    rsi,rsp
    0x2308270: call   1f8db00 <void std::__1::vector<GameCore::Definition::StartingGovernment*, std::__1::allocator<GameCore::Definition::StartingGovernment*> >::__emplace_back_slow_path<GameCore::Definition::StartingGovernment*>(GameCore::Definition::StartingGovernment*&&)@plt>
    0x2308275: pop    rax
    0x2308276: ret
    */
    xp2::unimplemented(0x2308250);
}

// XP2 pending 0x231e6c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::begin() {
    /* XP2 assembly
    0x231e6c0: mov    rax,QWORD PTR [rdi]
    0x231e6c3: ret
    */
    xp2::unimplemented(0x231e6c0);
}

// XP2 pending 0x231e6d0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::end() {
    /* XP2 assembly
    0x231e6d0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e6d4: ret
    */
    xp2::unimplemented(0x231e6d0);
}

// XP2 pending 0x2247560
DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247560: xorps  xmm0,xmm0
    0x2247563: movups XMMWORD PTR [rdi],xmm0
    0x2247566: mov    QWORD PTR [rdi+0x10],0x0
    0x224756e: ret
    */
    xp2::unimplemented(0x2247560);
}

// XP2 pending 0x2247d50
DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247d50: push   rbx
    0x2247d51: mov    rbx,rdi
    0x2247d54: call   1ec19c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::clear()@plt>
    0x2247d59: mov    rdi,rbx
    0x2247d5c: pop    rbx
    0x2247d5d: jmp    1ed6ba0 <std::__1::__vector_base<GameCore::Definition::StrategyCondition*, std::__1::allocator<GameCore::Definition::StrategyCondition*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247d50);
}

// XP2 pending 0x22a5530
void DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::clear() {
    /* XP2 assembly
    0x22a5530: push   r15
    0x22a5532: push   r14
    0x22a5534: push   rbx
    0x22a5535: mov    r14,rdi
    0x22a5538: mov    rbx,QWORD PTR [r14]
    0x22a553b: mov    r15,QWORD PTR [r14+0x8]
    0x22a553f: cmp    rbx,r15
    0x22a5542: je     22a5567
    0x22a5544: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5550: mov    rdi,QWORD PTR [rbx]
    0x22a5553: test   rdi,rdi
    0x22a5556: je     22a555e
    0x22a5558: mov    rax,QWORD PTR [rdi]
    0x22a555b: call   QWORD PTR [rax+0x8]
    0x22a555e: add    rbx,0x8
    0x22a5562: cmp    r15,rbx
    0x22a5565: jne    22a5550
    0x22a5567: mov    rax,QWORD PTR [r14]
    0x22a556a: mov    QWORD PTR [r14+0x8],rax
    0x22a556e: pop    rbx
    0x22a556f: pop    r14
    0x22a5571: pop    r15
    0x22a5573: ret
    */
    xp2::unimplemented(0x22a5530);
}

// XP2 pending 0x2309330
void DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2309330: mov    esi,esi
    0x2309332: jmp    1e55ef0 <std::__1::vector<GameCore::Definition::StrategyCondition*, std::__1::allocator<GameCore::Definition::StrategyCondition*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2309330);
}

// XP2 pending 0x2309350
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::size() const {
    /* XP2 assembly
    0x2309350: mov    rax,QWORD PTR [rdi+0x8]
    0x2309354: sub    rax,QWORD PTR [rdi]
    0x2309357: shr    rax,0x3
    0x230935b: ret
    */
    xp2::unimplemented(0x2309350);
}

// XP2 pending 0x2309360
void DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::push_back(GameCore::Definition::StrategyCondition * value) {
    /* XP2 assembly
    0x2309360: push   rax
    0x2309361: mov    QWORD PTR [rsp],rsi
    0x2309365: mov    rax,QWORD PTR [rdi+0x8]
    0x2309369: cmp    rax,QWORD PTR [rdi+0x10]
    0x230936d: jae    230937d
    0x230936f: mov    rcx,QWORD PTR [rsp]
    0x2309373: mov    QWORD PTR [rax],rcx
    0x2309376: add    QWORD PTR [rdi+0x8],0x8
    0x230937b: pop    rax
    0x230937c: ret
    0x230937d: mov    rsi,rsp
    0x2309380: call   1e48170 <void std::__1::vector<GameCore::Definition::StrategyCondition*, std::__1::allocator<GameCore::Definition::StrategyCondition*> >::__emplace_back_slow_path<GameCore::Definition::StrategyCondition*>(GameCore::Definition::StrategyCondition*&&)@plt>
    0x2309385: pop    rax
    0x2309386: ret
    */
    xp2::unimplemented(0x2309360);
}

// XP2 pending 0x231e7b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::begin() {
    /* XP2 assembly
    0x231e7b0: mov    rax,QWORD PTR [rdi]
    0x231e7b3: ret
    */
    xp2::unimplemented(0x231e7b0);
}

// XP2 pending 0x231e7c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::end() {
    /* XP2 assembly
    0x231e7c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e7c4: ret
    */
    xp2::unimplemented(0x231e7c0);
}

// XP2 pending 0x2321340
const GameCore::Definition::StrategyCondition * DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2321340: push   rbp
    0x2321341: push   r15
    0x2321343: push   r14
    0x2321345: push   rbx
    0x2321346: push   rax
    0x2321347: mov    r14d,esi
    0x232134a: mov    rbp,QWORD PTR [rdi]
    0x232134d: mov    r15,QWORD PTR [rdi+0x8]
    0x2321351: cmp    rbp,r15
    0x2321354: je     232137a
    0x2321356: cs nop WORD PTR [rax+rax*1+0x0]
    0x2321360: mov    rbx,QWORD PTR [rbp+0x0]
    0x2321364: mov    rdi,rbx
    0x2321367: call   1ed7410 <GameCore::Definition::StrategyCondition::GetDatabaseRowId() const@plt>
    0x232136c: cmp    eax,r14d
    0x232136f: je     232137c
    0x2321371: add    rbp,0x8
    0x2321375: cmp    r15,rbp
    0x2321378: jne    2321360
    0x232137a: xor    ebx,ebx
    0x232137c: mov    rax,rbx
    0x232137f: add    rsp,0x8
    0x2321383: pop    rbx
    0x2321384: pop    r14
    0x2321386: pop    r15
    0x2321388: pop    rbp
    0x2321389: ret
    */
    xp2::unimplemented(0x2321340);
}

// XP2 pending 0x2247540
DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247540: xorps  xmm0,xmm0
    0x2247543: movups XMMWORD PTR [rdi],xmm0
    0x2247546: mov    QWORD PTR [rdi+0x10],0x0
    0x224754e: ret
    */
    xp2::unimplemented(0x2247540);
}

// XP2 pending 0x2247d90
DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247d90: push   rbx
    0x2247d91: mov    rbx,rdi
    0x2247d94: call   1e4ebe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::clear()@plt>
    0x2247d99: mov    rdi,rbx
    0x2247d9c: pop    rbx
    0x2247d9d: jmp    1f4dbb0 <std::__1::__vector_base<GameCore::Definition::Strategy_Priority*, std::__1::allocator<GameCore::Definition::Strategy_Priority*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247d90);
}

// XP2 pending 0x22a5450
void DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::clear() {
    /* XP2 assembly
    0x22a5450: push   r15
    0x22a5452: push   r14
    0x22a5454: push   rbx
    0x22a5455: mov    r14,rdi
    0x22a5458: mov    rbx,QWORD PTR [r14]
    0x22a545b: mov    r15,QWORD PTR [r14+0x8]
    0x22a545f: cmp    rbx,r15
    0x22a5462: je     22a5487
    0x22a5464: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5470: mov    rdi,QWORD PTR [rbx]
    0x22a5473: test   rdi,rdi
    0x22a5476: je     22a547e
    0x22a5478: mov    rax,QWORD PTR [rdi]
    0x22a547b: call   QWORD PTR [rax+0x8]
    0x22a547e: add    rbx,0x8
    0x22a5482: cmp    r15,rbx
    0x22a5485: jne    22a5470
    0x22a5487: mov    rax,QWORD PTR [r14]
    0x22a548a: mov    QWORD PTR [r14+0x8],rax
    0x22a548e: pop    rbx
    0x22a548f: pop    r14
    0x22a5491: pop    r15
    0x22a5493: ret
    */
    xp2::unimplemented(0x22a5450);
}

// XP2 pending 0x2308d30
void DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2308d30: mov    esi,esi
    0x2308d32: jmp    1e04b00 <std::__1::vector<GameCore::Definition::Strategy_Priority*, std::__1::allocator<GameCore::Definition::Strategy_Priority*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2308d30);
}

// XP2 pending 0x2308d50
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::size() const {
    /* XP2 assembly
    0x2308d50: mov    rax,QWORD PTR [rdi+0x8]
    0x2308d54: sub    rax,QWORD PTR [rdi]
    0x2308d57: shr    rax,0x3
    0x2308d5b: ret
    */
    xp2::unimplemented(0x2308d50);
}

// XP2 pending 0x2308d60
void DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::push_back(GameCore::Definition::Strategy_Priority * value) {
    /* XP2 assembly
    0x2308d60: push   rax
    0x2308d61: mov    QWORD PTR [rsp],rsi
    0x2308d65: mov    rax,QWORD PTR [rdi+0x8]
    0x2308d69: cmp    rax,QWORD PTR [rdi+0x10]
    0x2308d6d: jae    2308d7d
    0x2308d6f: mov    rcx,QWORD PTR [rsp]
    0x2308d73: mov    QWORD PTR [rax],rcx
    0x2308d76: add    QWORD PTR [rdi+0x8],0x8
    0x2308d7b: pop    rax
    0x2308d7c: ret
    0x2308d7d: mov    rsi,rsp
    0x2308d80: call   1fa3eb0 <void std::__1::vector<GameCore::Definition::Strategy_Priority*, std::__1::allocator<GameCore::Definition::Strategy_Priority*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_Priority*>(GameCore::Definition::Strategy_Priority*&&)@plt>
    0x2308d85: pop    rax
    0x2308d86: ret
    */
    xp2::unimplemented(0x2308d60);
}

// XP2 pending 0x231e750
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::begin() {
    /* XP2 assembly
    0x231e750: mov    rax,QWORD PTR [rdi]
    0x231e753: ret
    */
    xp2::unimplemented(0x231e750);
}

// XP2 pending 0x231e760
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::end() {
    /* XP2 assembly
    0x231e760: mov    rax,QWORD PTR [rdi+0x8]
    0x231e764: ret
    */
    xp2::unimplemented(0x231e760);
}

// XP2 pending 0x23216c0
const GameCore::Definition::Strategy_Priority * DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23216c0: push   rbp
    0x23216c1: push   r15
    0x23216c3: push   r14
    0x23216c5: push   rbx
    0x23216c6: push   rax
    0x23216c7: mov    r14d,esi
    0x23216ca: mov    rbp,QWORD PTR [rdi]
    0x23216cd: mov    r15,QWORD PTR [rdi+0x8]
    0x23216d1: cmp    rbp,r15
    0x23216d4: je     23216fa
    0x23216d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23216e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23216e4: mov    rdi,rbx
    0x23216e7: call   1e7b180 <GameCore::Definition::Strategy_Priority::GetDatabaseRowId() const@plt>
    0x23216ec: cmp    eax,r14d
    0x23216ef: je     23216fc
    0x23216f1: add    rbp,0x8
    0x23216f5: cmp    r15,rbp
    0x23216f8: jne    23216e0
    0x23216fa: xor    ebx,ebx
    0x23216fc: mov    rax,rbx
    0x23216ff: add    rsp,0x8
    0x2321703: pop    rbx
    0x2321704: pop    r14
    0x2321706: pop    r15
    0x2321708: pop    rbp
    0x2321709: ret
    */
    xp2::unimplemented(0x23216c0);
}

// XP2 pending 0x2247550
DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247550: xorps  xmm0,xmm0
    0x2247553: movups XMMWORD PTR [rdi],xmm0
    0x2247556: mov    QWORD PTR [rdi+0x10],0x0
    0x224755e: ret
    */
    xp2::unimplemented(0x2247550);
}

// XP2 pending 0x2247d70
DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247d70: push   rbx
    0x2247d71: mov    rbx,rdi
    0x2247d74: call   1e550d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::clear()@plt>
    0x2247d79: mov    rdi,rbx
    0x2247d7c: pop    rbx
    0x2247d7d: jmp    1f95080 <std::__1::__vector_base<GameCore::Definition::Strategy_YieldPriority*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247d70);
}

// XP2 pending 0x22a54c0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::clear() {
    /* XP2 assembly
    0x22a54c0: push   r15
    0x22a54c2: push   r14
    0x22a54c4: push   rbx
    0x22a54c5: mov    r14,rdi
    0x22a54c8: mov    rbx,QWORD PTR [r14]
    0x22a54cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a54cf: cmp    rbx,r15
    0x22a54d2: je     22a54f7
    0x22a54d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a54e0: mov    rdi,QWORD PTR [rbx]
    0x22a54e3: test   rdi,rdi
    0x22a54e6: je     22a54ee
    0x22a54e8: mov    rax,QWORD PTR [rdi]
    0x22a54eb: call   QWORD PTR [rax+0x8]
    0x22a54ee: add    rbx,0x8
    0x22a54f2: cmp    r15,rbx
    0x22a54f5: jne    22a54e0
    0x22a54f7: mov    rax,QWORD PTR [r14]
    0x22a54fa: mov    QWORD PTR [r14+0x8],rax
    0x22a54fe: pop    rbx
    0x22a54ff: pop    r14
    0x22a5501: pop    r15
    0x22a5503: ret
    */
    xp2::unimplemented(0x22a54c0);
}

// XP2 pending 0x2309030
void DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2309030: mov    esi,esi
    0x2309032: jmp    1e4a2e0 <std::__1::vector<GameCore::Definition::Strategy_YieldPriority*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2309030);
}

// XP2 pending 0x2309050
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::size() const {
    /* XP2 assembly
    0x2309050: mov    rax,QWORD PTR [rdi+0x8]
    0x2309054: sub    rax,QWORD PTR [rdi]
    0x2309057: shr    rax,0x3
    0x230905b: ret
    */
    xp2::unimplemented(0x2309050);
}

// XP2 pending 0x2309060
void DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::push_back(GameCore::Definition::Strategy_YieldPriority * value) {
    /* XP2 assembly
    0x2309060: push   rax
    0x2309061: mov    QWORD PTR [rsp],rsi
    0x2309065: mov    rax,QWORD PTR [rdi+0x8]
    0x2309069: cmp    rax,QWORD PTR [rdi+0x10]
    0x230906d: jae    230907d
    0x230906f: mov    rcx,QWORD PTR [rsp]
    0x2309073: mov    QWORD PTR [rax],rcx
    0x2309076: add    QWORD PTR [rdi+0x8],0x8
    0x230907b: pop    rax
    0x230907c: ret
    0x230907d: mov    rsi,rsp
    0x2309080: call   1eac500 <void std::__1::vector<GameCore::Definition::Strategy_YieldPriority*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_YieldPriority*>(GameCore::Definition::Strategy_YieldPriority*&&)@plt>
    0x2309085: pop    rax
    0x2309086: ret
    */
    xp2::unimplemented(0x2309060);
}

// XP2 pending 0x231e780
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::begin() {
    /* XP2 assembly
    0x231e780: mov    rax,QWORD PTR [rdi]
    0x231e783: ret
    */
    xp2::unimplemented(0x231e780);
}

// XP2 pending 0x231e790
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::end() {
    /* XP2 assembly
    0x231e790: mov    rax,QWORD PTR [rdi+0x8]
    0x231e794: ret
    */
    xp2::unimplemented(0x231e790);
}

// XP2 pending 0x2321ad0
const GameCore::Definition::Strategy_YieldPriority * DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2321ad0: push   rbp
    0x2321ad1: push   r15
    0x2321ad3: push   r14
    0x2321ad5: push   rbx
    0x2321ad6: push   rax
    0x2321ad7: mov    r14d,esi
    0x2321ada: mov    rbp,QWORD PTR [rdi]
    0x2321add: mov    r15,QWORD PTR [rdi+0x8]
    0x2321ae1: cmp    rbp,r15
    0x2321ae4: je     2321b0a
    0x2321ae6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2321af0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2321af4: mov    rdi,rbx
    0x2321af7: call   1e41b80 <GameCore::Definition::Strategy_YieldPriority::GetDatabaseRowId() const@plt>
    0x2321afc: cmp    eax,r14d
    0x2321aff: je     2321b0c
    0x2321b01: add    rbp,0x8
    0x2321b05: cmp    r15,rbp
    0x2321b08: jne    2321af0
    0x2321b0a: xor    ebx,ebx
    0x2321b0c: mov    rax,rbx
    0x2321b0f: add    rsp,0x8
    0x2321b13: pop    rbx
    0x2321b14: pop    r14
    0x2321b16: pop    r15
    0x2321b18: pop    rbp
    0x2321b19: ret
    */
    xp2::unimplemented(0x2321ad0);
}

// XP2 pending 0x22475a0
DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x22475a0: xorps  xmm0,xmm0
    0x22475a3: movups XMMWORD PTR [rdi],xmm0
    0x22475a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22475ae: ret
    */
    xp2::unimplemented(0x22475a0);
}

// XP2 pending 0x2247cd0
DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247cd0: push   rbx
    0x2247cd1: mov    rbx,rdi
    0x2247cd4: call   1e216d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::clear()@plt>
    0x2247cd9: mov    rdi,rbx
    0x2247cdc: pop    rbx
    0x2247cdd: jmp    1f261a0 <std::__1::__vector_base<GameCore::Definition::TechnologyPrereq*, std::__1::allocator<GameCore::Definition::TechnologyPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247cd0);
}

// XP2 pending 0x22a56f0
void DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::clear() {
    /* XP2 assembly
    0x22a56f0: push   r15
    0x22a56f2: push   r14
    0x22a56f4: push   rbx
    0x22a56f5: mov    r14,rdi
    0x22a56f8: mov    rbx,QWORD PTR [r14]
    0x22a56fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a56ff: cmp    rbx,r15
    0x22a5702: je     22a5727
    0x22a5704: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5710: mov    rdi,QWORD PTR [rbx]
    0x22a5713: test   rdi,rdi
    0x22a5716: je     22a571e
    0x22a5718: mov    rax,QWORD PTR [rdi]
    0x22a571b: call   QWORD PTR [rax+0x8]
    0x22a571e: add    rbx,0x8
    0x22a5722: cmp    r15,rbx
    0x22a5725: jne    22a5710
    0x22a5727: mov    rax,QWORD PTR [r14]
    0x22a572a: mov    QWORD PTR [r14+0x8],rax
    0x22a572e: pop    rbx
    0x22a572f: pop    r14
    0x22a5731: pop    r15
    0x22a5733: ret
    */
    xp2::unimplemented(0x22a56f0);
}

// XP2 pending 0x230ae80
void DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230ae80: mov    esi,esi
    0x230ae82: jmp    1eb9550 <std::__1::vector<GameCore::Definition::TechnologyPrereq*, std::__1::allocator<GameCore::Definition::TechnologyPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x230ae80);
}

// XP2 pending 0x230aea0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::size() const {
    /* XP2 assembly
    0x230aea0: mov    rax,QWORD PTR [rdi+0x8]
    0x230aea4: sub    rax,QWORD PTR [rdi]
    0x230aea7: shr    rax,0x3
    0x230aeab: ret
    */
    xp2::unimplemented(0x230aea0);
}

// XP2 pending 0x230aeb0
void DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::push_back(GameCore::Definition::TechnologyPrereq * value) {
    /* XP2 assembly
    0x230aeb0: push   rax
    0x230aeb1: mov    QWORD PTR [rsp],rsi
    0x230aeb5: mov    rax,QWORD PTR [rdi+0x8]
    0x230aeb9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230aebd: jae    230aecd
    0x230aebf: mov    rcx,QWORD PTR [rsp]
    0x230aec3: mov    QWORD PTR [rax],rcx
    0x230aec6: add    QWORD PTR [rdi+0x8],0x8
    0x230aecb: pop    rax
    0x230aecc: ret
    0x230aecd: mov    rsi,rsp
    0x230aed0: call   1f2bb10 <void std::__1::vector<GameCore::Definition::TechnologyPrereq*, std::__1::allocator<GameCore::Definition::TechnologyPrereq*> >::__emplace_back_slow_path<GameCore::Definition::TechnologyPrereq*>(GameCore::Definition::TechnologyPrereq*&&)@plt>
    0x230aed5: pop    rax
    0x230aed6: ret
    */
    xp2::unimplemented(0x230aeb0);
}

// XP2 pending 0x231e900
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::begin() {
    /* XP2 assembly
    0x231e900: mov    rax,QWORD PTR [rdi]
    0x231e903: ret
    */
    xp2::unimplemented(0x231e900);
}

// XP2 pending 0x231e910
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::end() {
    /* XP2 assembly
    0x231e910: mov    rax,QWORD PTR [rdi+0x8]
    0x231e914: ret
    */
    xp2::unimplemented(0x231e910);
}

// XP2 pending 0x23223b0
const GameCore::Definition::TechnologyPrereq * DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23223b0: push   rbp
    0x23223b1: push   r15
    0x23223b3: push   r14
    0x23223b5: push   rbx
    0x23223b6: push   rax
    0x23223b7: mov    r14d,esi
    0x23223ba: mov    rbp,QWORD PTR [rdi]
    0x23223bd: mov    r15,QWORD PTR [rdi+0x8]
    0x23223c1: cmp    rbp,r15
    0x23223c4: je     23223ea
    0x23223c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23223d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23223d4: mov    rdi,rbx
    0x23223d7: call   1f23e10 <GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const@plt>
    0x23223dc: cmp    eax,r14d
    0x23223df: je     23223ec
    0x23223e1: add    rbp,0x8
    0x23223e5: cmp    r15,rbp
    0x23223e8: jne    23223d0
    0x23223ea: xor    ebx,ebx
    0x23223ec: mov    rax,rbx
    0x23223ef: add    rsp,0x8
    0x23223f3: pop    rbx
    0x23223f4: pop    r14
    0x23223f6: pop    r15
    0x23223f8: pop    rbp
    0x23223f9: ret
    */
    xp2::unimplemented(0x23223b0);
}

// XP2 pending 0x22475b0
DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::DefinitionCollection() {
    /* XP2 assembly
    0x22475b0: xorps  xmm0,xmm0
    0x22475b3: movups XMMWORD PTR [rdi],xmm0
    0x22475b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22475be: ret
    */
    xp2::unimplemented(0x22475b0);
}

// XP2 pending 0x2247cb0
DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247cb0: push   rbx
    0x2247cb1: mov    rbx,rdi
    0x2247cb4: call   1e24c60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::clear()@plt>
    0x2247cb9: mov    rdi,rbx
    0x2247cbc: pop    rbx
    0x2247cbd: jmp    1f97690 <std::__1::__vector_base<GameCore::Definition::TechnologyRandomCost*, std::__1::allocator<GameCore::Definition::TechnologyRandomCost*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247cb0);
}

// XP2 pending 0x22a5760
void DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::clear() {
    /* XP2 assembly
    0x22a5760: push   r15
    0x22a5762: push   r14
    0x22a5764: push   rbx
    0x22a5765: mov    r14,rdi
    0x22a5768: mov    rbx,QWORD PTR [r14]
    0x22a576b: mov    r15,QWORD PTR [r14+0x8]
    0x22a576f: cmp    rbx,r15
    0x22a5772: je     22a5797
    0x22a5774: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5780: mov    rdi,QWORD PTR [rbx]
    0x22a5783: test   rdi,rdi
    0x22a5786: je     22a578e
    0x22a5788: mov    rax,QWORD PTR [rdi]
    0x22a578b: call   QWORD PTR [rax+0x8]
    0x22a578e: add    rbx,0x8
    0x22a5792: cmp    r15,rbx
    0x22a5795: jne    22a5780
    0x22a5797: mov    rax,QWORD PTR [r14]
    0x22a579a: mov    QWORD PTR [r14+0x8],rax
    0x22a579e: pop    rbx
    0x22a579f: pop    r14
    0x22a57a1: pop    r15
    0x22a57a3: ret
    */
    xp2::unimplemented(0x22a5760);
}

// XP2 pending 0x230b180
void DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230b180: mov    esi,esi
    0x230b182: jmp    1f2db40 <std::__1::vector<GameCore::Definition::TechnologyRandomCost*, std::__1::allocator<GameCore::Definition::TechnologyRandomCost*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x230b180);
}

// XP2 pending 0x230b1a0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::size() const {
    /* XP2 assembly
    0x230b1a0: mov    rax,QWORD PTR [rdi+0x8]
    0x230b1a4: sub    rax,QWORD PTR [rdi]
    0x230b1a7: shr    rax,0x3
    0x230b1ab: ret
    */
    xp2::unimplemented(0x230b1a0);
}

// XP2 pending 0x230b1b0
void DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::push_back(GameCore::Definition::TechnologyRandomCost * value) {
    /* XP2 assembly
    0x230b1b0: push   rax
    0x230b1b1: mov    QWORD PTR [rsp],rsi
    0x230b1b5: mov    rax,QWORD PTR [rdi+0x8]
    0x230b1b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230b1bd: jae    230b1cd
    0x230b1bf: mov    rcx,QWORD PTR [rsp]
    0x230b1c3: mov    QWORD PTR [rax],rcx
    0x230b1c6: add    QWORD PTR [rdi+0x8],0x8
    0x230b1cb: pop    rax
    0x230b1cc: ret
    0x230b1cd: mov    rsi,rsp
    0x230b1d0: call   1f3d290 <void std::__1::vector<GameCore::Definition::TechnologyRandomCost*, std::__1::allocator<GameCore::Definition::TechnologyRandomCost*> >::__emplace_back_slow_path<GameCore::Definition::TechnologyRandomCost*>(GameCore::Definition::TechnologyRandomCost*&&)@plt>
    0x230b1d5: pop    rax
    0x230b1d6: ret
    */
    xp2::unimplemented(0x230b1b0);
}

// XP2 pending 0x231e930
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::begin() {
    /* XP2 assembly
    0x231e930: mov    rax,QWORD PTR [rdi]
    0x231e933: ret
    */
    xp2::unimplemented(0x231e930);
}

// XP2 pending 0x231e940
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::end() {
    /* XP2 assembly
    0x231e940: mov    rax,QWORD PTR [rdi+0x8]
    0x231e944: ret
    */
    xp2::unimplemented(0x231e940);
}

// XP2 pending 0x2a2e530
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::begin() const {
    /* XP2 assembly
    0x2a2e530: mov    rax,QWORD PTR [rdi]
    0x2a2e533: ret
    */
    xp2::unimplemented(0x2a2e530);
}

// XP2 pending 0x2a2e540
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">>::end() const {
    /* XP2 assembly
    0x2a2e540: mov    rax,QWORD PTR [rdi+0x8]
    0x2a2e544: ret
    */
    xp2::unimplemented(0x2a2e540);
}

// XP2 pending 0x22475d0
DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::DefinitionCollection() {
    /* XP2 assembly
    0x22475d0: xorps  xmm0,xmm0
    0x22475d3: movups XMMWORD PTR [rdi],xmm0
    0x22475d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22475de: ret
    */
    xp2::unimplemented(0x22475d0);
}

// XP2 pending 0x2247c70
DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247c70: push   rbx
    0x2247c71: mov    rbx,rdi
    0x2247c74: call   1eeb750 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::clear()@plt>
    0x2247c79: mov    rdi,rbx
    0x2247c7c: pop    rbx
    0x2247c7d: jmp    1edee80 <std::__1::__vector_base<GameCore::Definition::Terrain_YieldChange*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247c70);
}

// XP2 pending 0x22a5840
void DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::clear() {
    /* XP2 assembly
    0x22a5840: push   r15
    0x22a5842: push   r14
    0x22a5844: push   rbx
    0x22a5845: mov    r14,rdi
    0x22a5848: mov    rbx,QWORD PTR [r14]
    0x22a584b: mov    r15,QWORD PTR [r14+0x8]
    0x22a584f: cmp    rbx,r15
    0x22a5852: je     22a5877
    0x22a5854: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5860: mov    rdi,QWORD PTR [rbx]
    0x22a5863: test   rdi,rdi
    0x22a5866: je     22a586e
    0x22a5868: mov    rax,QWORD PTR [rdi]
    0x22a586b: call   QWORD PTR [rax+0x8]
    0x22a586e: add    rbx,0x8
    0x22a5872: cmp    r15,rbx
    0x22a5875: jne    22a5860
    0x22a5877: mov    rax,QWORD PTR [r14]
    0x22a587a: mov    QWORD PTR [r14+0x8],rax
    0x22a587e: pop    rbx
    0x22a587f: pop    r14
    0x22a5881: pop    r15
    0x22a5883: ret
    */
    xp2::unimplemented(0x22a5840);
}

// XP2 pending 0x230bc90
void DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230bc90: mov    esi,esi
    0x230bc92: jmp    1ea9820 <std::__1::vector<GameCore::Definition::Terrain_YieldChange*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x230bc90);
}

// XP2 pending 0x230bcb0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::size() const {
    /* XP2 assembly
    0x230bcb0: mov    rax,QWORD PTR [rdi+0x8]
    0x230bcb4: sub    rax,QWORD PTR [rdi]
    0x230bcb7: shr    rax,0x3
    0x230bcbb: ret
    */
    xp2::unimplemented(0x230bcb0);
}

// XP2 pending 0x230bcc0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::push_back(GameCore::Definition::Terrain_YieldChange * value) {
    /* XP2 assembly
    0x230bcc0: push   rax
    0x230bcc1: mov    QWORD PTR [rsp],rsi
    0x230bcc5: mov    rax,QWORD PTR [rdi+0x8]
    0x230bcc9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230bccd: jae    230bcdd
    0x230bccf: mov    rcx,QWORD PTR [rsp]
    0x230bcd3: mov    QWORD PTR [rax],rcx
    0x230bcd6: add    QWORD PTR [rdi+0x8],0x8
    0x230bcdb: pop    rax
    0x230bcdc: ret
    0x230bcdd: mov    rsi,rsp
    0x230bce0: call   1ec2550 <void std::__1::vector<GameCore::Definition::Terrain_YieldChange*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Terrain_YieldChange*>(GameCore::Definition::Terrain_YieldChange*&&)@plt>
    0x230bce5: pop    rax
    0x230bce6: ret
    */
    xp2::unimplemented(0x230bcc0);
}

// XP2 pending 0x231e9b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::begin() {
    /* XP2 assembly
    0x231e9b0: mov    rax,QWORD PTR [rdi]
    0x231e9b3: ret
    */
    xp2::unimplemented(0x231e9b0);
}

// XP2 pending 0x231e9c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::end() {
    /* XP2 assembly
    0x231e9c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e9c4: ret
    */
    xp2::unimplemented(0x231e9c0);
}

// XP2 pending 0x23258b0
const GameCore::Definition::Terrain_YieldChange * DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23258b0: push   rbp
    0x23258b1: push   r15
    0x23258b3: push   r14
    0x23258b5: push   rbx
    0x23258b6: push   rax
    0x23258b7: mov    r14d,esi
    0x23258ba: mov    rbp,QWORD PTR [rdi]
    0x23258bd: mov    r15,QWORD PTR [rdi+0x8]
    0x23258c1: cmp    rbp,r15
    0x23258c4: je     23258ea
    0x23258c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23258d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23258d4: mov    rdi,rbx
    0x23258d7: call   1e352c0 <GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const@plt>
    0x23258dc: cmp    eax,r14d
    0x23258df: je     23258ec
    0x23258e1: add    rbp,0x8
    0x23258e5: cmp    r15,rbp
    0x23258e8: jne    23258d0
    0x23258ea: xor    ebx,ebx
    0x23258ec: mov    rax,rbx
    0x23258ef: add    rsp,0x8
    0x23258f3: pop    rbx
    0x23258f4: pop    r14
    0x23258f6: pop    r15
    0x23258f8: pop    rbp
    0x23258f9: ret
    */
    xp2::unimplemented(0x23258b0);
}

// XP2 pending 0x2bf69b0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::begin() const {
    /* XP2 assembly
    0x2bf69b0: mov    rax,QWORD PTR [rdi]
    0x2bf69b3: ret
    */
    xp2::unimplemented(0x2bf69b0);
}

// XP2 pending 0x2bf69c0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::end() const {
    /* XP2 assembly
    0x2bf69c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf69c4: ret
    */
    xp2::unimplemented(0x2bf69c0);
}

// XP2 pending 0x2247600
DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247600: xorps  xmm0,xmm0
    0x2247603: movups XMMWORD PTR [rdi],xmm0
    0x2247606: mov    QWORD PTR [rdi+0x10],0x0
    0x224760e: ret
    */
    xp2::unimplemented(0x2247600);
}

// XP2 pending 0x2247c10
DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247c10: push   rbx
    0x2247c11: mov    rbx,rdi
    0x2247c14: call   1e1e7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::clear()@plt>
    0x2247c19: mov    rdi,rbx
    0x2247c1c: pop    rbx
    0x2247c1d: jmp    1e1bb60 <std::__1::__vector_base<GameCore::Definition::TraitModifier*, std::__1::allocator<GameCore::Definition::TraitModifier*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247c10);
}

// XP2 pending 0x22a5990
void DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::clear() {
    /* XP2 assembly
    0x22a5990: push   r15
    0x22a5992: push   r14
    0x22a5994: push   rbx
    0x22a5995: mov    r14,rdi
    0x22a5998: mov    rbx,QWORD PTR [r14]
    0x22a599b: mov    r15,QWORD PTR [r14+0x8]
    0x22a599f: cmp    rbx,r15
    0x22a59a2: je     22a59c7
    0x22a59a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a59b0: mov    rdi,QWORD PTR [rbx]
    0x22a59b3: test   rdi,rdi
    0x22a59b6: je     22a59be
    0x22a59b8: mov    rax,QWORD PTR [rdi]
    0x22a59bb: call   QWORD PTR [rax+0x8]
    0x22a59be: add    rbx,0x8
    0x22a59c2: cmp    r15,rbx
    0x22a59c5: jne    22a59b0
    0x22a59c7: mov    rax,QWORD PTR [r14]
    0x22a59ca: mov    QWORD PTR [r14+0x8],rax
    0x22a59ce: pop    rbx
    0x22a59cf: pop    r14
    0x22a59d1: pop    r15
    0x22a59d3: ret
    */
    xp2::unimplemented(0x22a5990);
}

// XP2 pending 0x230cff0
void DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230cff0: mov    esi,esi
    0x230cff2: jmp    1e69b10 <std::__1::vector<GameCore::Definition::TraitModifier*, std::__1::allocator<GameCore::Definition::TraitModifier*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x230cff0);
}

// XP2 pending 0x230d010
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::size() const {
    /* XP2 assembly
    0x230d010: mov    rax,QWORD PTR [rdi+0x8]
    0x230d014: sub    rax,QWORD PTR [rdi]
    0x230d017: shr    rax,0x3
    0x230d01b: ret
    */
    xp2::unimplemented(0x230d010);
}

// XP2 pending 0x230d020
void DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::push_back(GameCore::Definition::TraitModifier * value) {
    /* XP2 assembly
    0x230d020: push   rax
    0x230d021: mov    QWORD PTR [rsp],rsi
    0x230d025: mov    rax,QWORD PTR [rdi+0x8]
    0x230d029: cmp    rax,QWORD PTR [rdi+0x10]
    0x230d02d: jae    230d03d
    0x230d02f: mov    rcx,QWORD PTR [rsp]
    0x230d033: mov    QWORD PTR [rax],rcx
    0x230d036: add    QWORD PTR [rdi+0x8],0x8
    0x230d03b: pop    rax
    0x230d03c: ret
    0x230d03d: mov    rsi,rsp
    0x230d040: call   1ef24b0 <void std::__1::vector<GameCore::Definition::TraitModifier*, std::__1::allocator<GameCore::Definition::TraitModifier*> >::__emplace_back_slow_path<GameCore::Definition::TraitModifier*>(GameCore::Definition::TraitModifier*&&)@plt>
    0x230d045: pop    rax
    0x230d046: ret
    */
    xp2::unimplemented(0x230d020);
}

// XP2 pending 0x231eaa0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::begin() {
    /* XP2 assembly
    0x231eaa0: mov    rax,QWORD PTR [rdi]
    0x231eaa3: ret
    */
    xp2::unimplemented(0x231eaa0);
}

// XP2 pending 0x231eab0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::end() {
    /* XP2 assembly
    0x231eab0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eab4: ret
    */
    xp2::unimplemented(0x231eab0);
}

// XP2 pending 0x2323310
const GameCore::Definition::TraitModifier * DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323310: push   rbp
    0x2323311: push   r15
    0x2323313: push   r14
    0x2323315: push   rbx
    0x2323316: push   rax
    0x2323317: mov    r14d,esi
    0x232331a: mov    rbp,QWORD PTR [rdi]
    0x232331d: mov    r15,QWORD PTR [rdi+0x8]
    0x2323321: cmp    rbp,r15
    0x2323324: je     232334a
    0x2323326: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323330: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323334: mov    rdi,rbx
    0x2323337: call   1e03410 <GameCore::Definition::TraitModifier::GetDatabaseRowId() const@plt>
    0x232333c: cmp    eax,r14d
    0x232333f: je     232334c
    0x2323341: add    rbp,0x8
    0x2323345: cmp    r15,rbp
    0x2323348: jne    2323330
    0x232334a: xor    ebx,ebx
    0x232334c: mov    rax,rbx
    0x232334f: add    rsp,0x8
    0x2323353: pop    rbx
    0x2323354: pop    r14
    0x2323356: pop    r15
    0x2323358: pop    rbp
    0x2323359: ret
    */
    xp2::unimplemented(0x2323310);
}

// XP2 pending 0x2247620
DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247620: xorps  xmm0,xmm0
    0x2247623: movups XMMWORD PTR [rdi],xmm0
    0x2247626: mov    QWORD PTR [rdi+0x10],0x0
    0x224762e: ret
    */
    xp2::unimplemented(0x2247620);
}

// XP2 pending 0x2247bd0
DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247bd0: push   rbx
    0x2247bd1: mov    rbx,rdi
    0x2247bd4: call   1e25ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::clear()@plt>
    0x2247bd9: mov    rdi,rbx
    0x2247bdc: pop    rbx
    0x2247bdd: jmp    1f22520 <std::__1::__vector_base<GameCore::Definition::TurnPhase*, std::__1::allocator<GameCore::Definition::TurnPhase*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247bd0);
}

// XP2 pending 0x22a5a70
void DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::clear() {
    /* XP2 assembly
    0x22a5a70: push   r15
    0x22a5a72: push   r14
    0x22a5a74: push   rbx
    0x22a5a75: mov    r14,rdi
    0x22a5a78: mov    rbx,QWORD PTR [r14]
    0x22a5a7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5a7f: cmp    rbx,r15
    0x22a5a82: je     22a5aa7
    0x22a5a84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5a90: mov    rdi,QWORD PTR [rbx]
    0x22a5a93: test   rdi,rdi
    0x22a5a96: je     22a5a9e
    0x22a5a98: mov    rax,QWORD PTR [rdi]
    0x22a5a9b: call   QWORD PTR [rax+0x8]
    0x22a5a9e: add    rbx,0x8
    0x22a5aa2: cmp    r15,rbx
    0x22a5aa5: jne    22a5a90
    0x22a5aa7: mov    rax,QWORD PTR [r14]
    0x22a5aaa: mov    QWORD PTR [r14+0x8],rax
    0x22a5aae: pop    rbx
    0x22a5aaf: pop    r14
    0x22a5ab1: pop    r15
    0x22a5ab3: ret
    */
    xp2::unimplemented(0x22a5a70);
}

// XP2 pending 0x230db20
void DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230db20: mov    esi,esi
    0x230db22: jmp    1e05610 <std::__1::vector<GameCore::Definition::TurnPhase*, std::__1::allocator<GameCore::Definition::TurnPhase*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x230db20);
}

// XP2 pending 0x230db40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::size() const {
    /* XP2 assembly
    0x230db40: mov    rax,QWORD PTR [rdi+0x8]
    0x230db44: sub    rax,QWORD PTR [rdi]
    0x230db47: shr    rax,0x3
    0x230db4b: ret
    */
    xp2::unimplemented(0x230db40);
}

// XP2 pending 0x230db50
void DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::push_back(GameCore::Definition::TurnPhase * value) {
    /* XP2 assembly
    0x230db50: push   rax
    0x230db51: mov    QWORD PTR [rsp],rsi
    0x230db55: mov    rax,QWORD PTR [rdi+0x8]
    0x230db59: cmp    rax,QWORD PTR [rdi+0x10]
    0x230db5d: jae    230db6d
    0x230db5f: mov    rcx,QWORD PTR [rsp]
    0x230db63: mov    QWORD PTR [rax],rcx
    0x230db66: add    QWORD PTR [rdi+0x8],0x8
    0x230db6b: pop    rax
    0x230db6c: ret
    0x230db6d: mov    rsi,rsp
    0x230db70: call   1ece5e0 <void std::__1::vector<GameCore::Definition::TurnPhase*, std::__1::allocator<GameCore::Definition::TurnPhase*> >::__emplace_back_slow_path<GameCore::Definition::TurnPhase*>(GameCore::Definition::TurnPhase*&&)@plt>
    0x230db75: pop    rax
    0x230db76: ret
    */
    xp2::unimplemented(0x230db50);
}

// XP2 pending 0x231eb30
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::begin() {
    /* XP2 assembly
    0x231eb30: mov    rax,QWORD PTR [rdi]
    0x231eb33: ret
    */
    xp2::unimplemented(0x231eb30);
}

// XP2 pending 0x231eb40
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::end() {
    /* XP2 assembly
    0x231eb40: mov    rax,QWORD PTR [rdi+0x8]
    0x231eb44: ret
    */
    xp2::unimplemented(0x231eb40);
}

// XP2 pending 0x2a55cd0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::begin() const {
    /* XP2 assembly
    0x2a55cd0: mov    rax,QWORD PTR [rdi]
    0x2a55cd3: ret
    */
    xp2::unimplemented(0x2a55cd0);
}

// XP2 pending 0x2a55ce0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">>::end() const {
    /* XP2 assembly
    0x2a55ce0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a55ce4: ret
    */
    xp2::unimplemented(0x2a55ce0);
}

// XP2 pending 0x22476d0
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::DefinitionCollection() {
    /* XP2 assembly
    0x22476d0: xorps  xmm0,xmm0
    0x22476d3: movups XMMWORD PTR [rdi],xmm0
    0x22476d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22476de: ret
    */
    xp2::unimplemented(0x22476d0);
}

// XP2 pending 0x2247a70
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247a70: push   rbx
    0x2247a71: mov    rbx,rdi
    0x2247a74: call   1e41df0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::clear()@plt>
    0x2247a79: mov    rdi,rbx
    0x2247a7c: pop    rbx
    0x2247a7d: jmp    1eefdd0 <std::__1::__vector_base<GameCore::Definition::UnitAbilityModifier*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247a70);
}

// XP2 pending 0x22a5f40
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::clear() {
    /* XP2 assembly
    0x22a5f40: push   r15
    0x22a5f42: push   r14
    0x22a5f44: push   rbx
    0x22a5f45: mov    r14,rdi
    0x22a5f48: mov    rbx,QWORD PTR [r14]
    0x22a5f4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5f4f: cmp    rbx,r15
    0x22a5f52: je     22a5f77
    0x22a5f54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5f60: mov    rdi,QWORD PTR [rbx]
    0x22a5f63: test   rdi,rdi
    0x22a5f66: je     22a5f6e
    0x22a5f68: mov    rax,QWORD PTR [rdi]
    0x22a5f6b: call   QWORD PTR [rax+0x8]
    0x22a5f6e: add    rbx,0x8
    0x22a5f72: cmp    r15,rbx
    0x22a5f75: jne    22a5f60
    0x22a5f77: mov    rax,QWORD PTR [r14]
    0x22a5f7a: mov    QWORD PTR [r14+0x8],rax
    0x22a5f7e: pop    rbx
    0x22a5f7f: pop    r14
    0x22a5f81: pop    r15
    0x22a5f83: ret
    */
    xp2::unimplemented(0x22a5f40);
}

// XP2 pending 0x2312560
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2312560: mov    esi,esi
    0x2312562: jmp    1f81c70 <std::__1::vector<GameCore::Definition::UnitAbilityModifier*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2312560);
}

// XP2 pending 0x2312580
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::size() const {
    /* XP2 assembly
    0x2312580: mov    rax,QWORD PTR [rdi+0x8]
    0x2312584: sub    rax,QWORD PTR [rdi]
    0x2312587: shr    rax,0x3
    0x231258b: ret
    */
    xp2::unimplemented(0x2312580);
}

// XP2 pending 0x2312590
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::push_back(GameCore::Definition::UnitAbilityModifier * value) {
    /* XP2 assembly
    0x2312590: push   rax
    0x2312591: mov    QWORD PTR [rsp],rsi
    0x2312595: mov    rax,QWORD PTR [rdi+0x8]
    0x2312599: cmp    rax,QWORD PTR [rdi+0x10]
    0x231259d: jae    23125ad
    0x231259f: mov    rcx,QWORD PTR [rsp]
    0x23125a3: mov    QWORD PTR [rax],rcx
    0x23125a6: add    QWORD PTR [rdi+0x8],0x8
    0x23125ab: pop    rax
    0x23125ac: ret
    0x23125ad: mov    rsi,rsp
    0x23125b0: call   1e96cb0 <void std::__1::vector<GameCore::Definition::UnitAbilityModifier*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier*> >::__emplace_back_slow_path<GameCore::Definition::UnitAbilityModifier*>(GameCore::Definition::UnitAbilityModifier*&&)@plt>
    0x23125b5: pop    rax
    0x23125b6: ret
    */
    xp2::unimplemented(0x2312590);
}

// XP2 pending 0x231eea0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::begin() {
    /* XP2 assembly
    0x231eea0: mov    rax,QWORD PTR [rdi]
    0x231eea3: ret
    */
    xp2::unimplemented(0x231eea0);
}

// XP2 pending 0x231eeb0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::end() {
    /* XP2 assembly
    0x231eeb0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eeb4: ret
    */
    xp2::unimplemented(0x231eeb0);
}

// XP2 pending 0x23249b0
const GameCore::Definition::UnitAbilityModifier * DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23249b0: push   rbp
    0x23249b1: push   r15
    0x23249b3: push   r14
    0x23249b5: push   rbx
    0x23249b6: push   rax
    0x23249b7: mov    r14d,esi
    0x23249ba: mov    rbp,QWORD PTR [rdi]
    0x23249bd: mov    r15,QWORD PTR [rdi+0x8]
    0x23249c1: cmp    rbp,r15
    0x23249c4: je     23249ea
    0x23249c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23249d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23249d4: mov    rdi,rbx
    0x23249d7: call   1e71e80 <GameCore::Definition::UnitAbilityModifier::GetDatabaseRowId() const@plt>
    0x23249dc: cmp    eax,r14d
    0x23249df: je     23249ec
    0x23249e1: add    rbp,0x8
    0x23249e5: cmp    r15,rbp
    0x23249e8: jne    23249d0
    0x23249ea: xor    ebx,ebx
    0x23249ec: mov    rax,rbx
    0x23249ef: add    rsp,0x8
    0x23249f3: pop    rbx
    0x23249f4: pop    r14
    0x23249f6: pop    r15
    0x23249f8: pop    rbp
    0x23249f9: ret
    */
    xp2::unimplemented(0x23249b0);
}

// XP2 pending 0x21c0f60
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::GetCount() const {
    /* XP2 assembly
    0x21c0f60: jmp    1e02c00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::size() const@plt>
    */
    xp2::unimplemented(0x21c0f60);
}

// XP2 pending 0x21c1520
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::size() const {
    /* XP2 assembly
    0x21c1520: mov    rax,QWORD PTR [rdi+0x8]
    0x21c1524: sub    rax,QWORD PTR [rdi]
    0x21c1527: shr    rax,0x3
    0x21c152b: ret
    */
    xp2::unimplemented(0x21c1520);
}

// XP2 pending 0x22476e0
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::DefinitionCollection() {
    /* XP2 assembly
    0x22476e0: xorps  xmm0,xmm0
    0x22476e3: movups XMMWORD PTR [rdi],xmm0
    0x22476e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22476ee: ret
    */
    xp2::unimplemented(0x22476e0);
}

// XP2 pending 0x2247a50
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247a50: push   rbx
    0x2247a51: mov    rbx,rdi
    0x2247a54: call   1f4ec20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::clear()@plt>
    0x2247a59: mov    rdi,rbx
    0x2247a5c: pop    rbx
    0x2247a5d: jmp    1f39e60 <std::__1::__vector_base<GameCore::Definition::UnitAiInfo*, std::__1::allocator<GameCore::Definition::UnitAiInfo*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247a50);
}

// XP2 pending 0x22a5fb0
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::clear() {
    /* XP2 assembly
    0x22a5fb0: push   r15
    0x22a5fb2: push   r14
    0x22a5fb4: push   rbx
    0x22a5fb5: mov    r14,rdi
    0x22a5fb8: mov    rbx,QWORD PTR [r14]
    0x22a5fbb: mov    r15,QWORD PTR [r14+0x8]
    0x22a5fbf: cmp    rbx,r15
    0x22a5fc2: je     22a5fe7
    0x22a5fc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5fd0: mov    rdi,QWORD PTR [rbx]
    0x22a5fd3: test   rdi,rdi
    0x22a5fd6: je     22a5fde
    0x22a5fd8: mov    rax,QWORD PTR [rdi]
    0x22a5fdb: call   QWORD PTR [rax+0x8]
    0x22a5fde: add    rbx,0x8
    0x22a5fe2: cmp    r15,rbx
    0x22a5fe5: jne    22a5fd0
    0x22a5fe7: mov    rax,QWORD PTR [r14]
    0x22a5fea: mov    QWORD PTR [r14+0x8],rax
    0x22a5fee: pop    rbx
    0x22a5fef: pop    r14
    0x22a5ff1: pop    r15
    0x22a5ff3: ret
    */
    xp2::unimplemented(0x22a5fb0);
}

// XP2 pending 0x2312860
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2312860: mov    esi,esi
    0x2312862: jmp    1e71f20 <std::__1::vector<GameCore::Definition::UnitAiInfo*, std::__1::allocator<GameCore::Definition::UnitAiInfo*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2312860);
}

// XP2 pending 0x2312880
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::push_back(GameCore::Definition::UnitAiInfo * value) {
    /* XP2 assembly
    0x2312880: push   rax
    0x2312881: mov    QWORD PTR [rsp],rsi
    0x2312885: mov    rax,QWORD PTR [rdi+0x8]
    0x2312889: cmp    rax,QWORD PTR [rdi+0x10]
    0x231288d: jae    231289d
    0x231288f: mov    rcx,QWORD PTR [rsp]
    0x2312893: mov    QWORD PTR [rax],rcx
    0x2312896: add    QWORD PTR [rdi+0x8],0x8
    0x231289b: pop    rax
    0x231289c: ret
    0x231289d: mov    rsi,rsp
    0x23128a0: call   1f10ba0 <void std::__1::vector<GameCore::Definition::UnitAiInfo*, std::__1::allocator<GameCore::Definition::UnitAiInfo*> >::__emplace_back_slow_path<GameCore::Definition::UnitAiInfo*>(GameCore::Definition::UnitAiInfo*&&)@plt>
    0x23128a5: pop    rax
    0x23128a6: ret
    */
    xp2::unimplemented(0x2312880);
}

// XP2 pending 0x231eed0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::begin() {
    /* XP2 assembly
    0x231eed0: mov    rax,QWORD PTR [rdi]
    0x231eed3: ret
    */
    xp2::unimplemented(0x231eed0);
}

// XP2 pending 0x231eee0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::end() {
    /* XP2 assembly
    0x231eee0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eee4: ret
    */
    xp2::unimplemented(0x231eee0);
}

// XP2 pending 0x2323870
const GameCore::Definition::UnitAiInfo * DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323870: push   rbp
    0x2323871: push   r15
    0x2323873: push   r14
    0x2323875: push   rbx
    0x2323876: push   rax
    0x2323877: mov    r14d,esi
    0x232387a: mov    rbp,QWORD PTR [rdi]
    0x232387d: mov    r15,QWORD PTR [rdi+0x8]
    0x2323881: cmp    rbp,r15
    0x2323884: je     23238aa
    0x2323886: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323890: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323894: mov    rdi,rbx
    0x2323897: call   1f36440 <GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const@plt>
    0x232389c: cmp    eax,r14d
    0x232389f: je     23238ac
    0x23238a1: add    rbp,0x8
    0x23238a5: cmp    r15,rbp
    0x23238a8: jne    2323890
    0x23238aa: xor    ebx,ebx
    0x23238ac: mov    rax,rbx
    0x23238af: add    rsp,0x8
    0x23238b3: pop    rbx
    0x23238b4: pop    r14
    0x23238b6: pop    r15
    0x23238b8: pop    rbp
    0x23238b9: ret
    */
    xp2::unimplemented(0x2323870);
}

// XP2 pending 0x2702bc0
const GameCore::Definition::UnitAiInfo * DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::At(uint32_t index) const {
    /* XP2 assembly
    0x2702bc0: mov    eax,esi
    0x2702bc2: mov    rcx,QWORD PTR [rdi+0x8]
    0x2702bc6: sub    rcx,QWORD PTR [rdi]
    0x2702bc9: sar    rcx,0x3
    0x2702bcd: cmp    rcx,rax
    0x2702bd0: jbe    2702bda
    0x2702bd2: mov    rcx,QWORD PTR [rdi]
    0x2702bd5: mov    rax,QWORD PTR [rcx+rax*8]
    0x2702bd9: ret
    0x2702bda: xor    eax,eax
    0x2702bdc: ret
    */
    xp2::unimplemented(0x2702bc0);
}

// XP2 pending 0x2247700
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247700: xorps  xmm0,xmm0
    0x2247703: movups XMMWORD PTR [rdi],xmm0
    0x2247706: mov    QWORD PTR [rdi+0x10],0x0
    0x224770e: ret
    */
    xp2::unimplemented(0x2247700);
}

// XP2 pending 0x2247a10
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247a10: push   rbx
    0x2247a11: mov    rbx,rdi
    0x2247a14: call   1ec3890 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::clear()@plt>
    0x2247a19: mov    rdi,rbx
    0x2247a1c: pop    rbx
    0x2247a1d: jmp    1f1b140 <std::__1::__vector_base<GameCore::Definition::UnitCapture*, std::__1::allocator<GameCore::Definition::UnitCapture*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247a10);
}

// XP2 pending 0x22a6090
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::clear() {
    /* XP2 assembly
    0x22a6090: push   r15
    0x22a6092: push   r14
    0x22a6094: push   rbx
    0x22a6095: mov    r14,rdi
    0x22a6098: mov    rbx,QWORD PTR [r14]
    0x22a609b: mov    r15,QWORD PTR [r14+0x8]
    0x22a609f: cmp    rbx,r15
    0x22a60a2: je     22a60c7
    0x22a60a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a60b0: mov    rdi,QWORD PTR [rbx]
    0x22a60b3: test   rdi,rdi
    0x22a60b6: je     22a60be
    0x22a60b8: mov    rax,QWORD PTR [rdi]
    0x22a60bb: call   QWORD PTR [rax+0x8]
    0x22a60be: add    rbx,0x8
    0x22a60c2: cmp    r15,rbx
    0x22a60c5: jne    22a60b0
    0x22a60c7: mov    rax,QWORD PTR [r14]
    0x22a60ca: mov    QWORD PTR [r14+0x8],rax
    0x22a60ce: pop    rbx
    0x22a60cf: pop    r14
    0x22a60d1: pop    r15
    0x22a60d3: ret
    */
    xp2::unimplemented(0x22a6090);
}

// XP2 pending 0x2313370
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2313370: mov    esi,esi
    0x2313372: jmp    1f3bed0 <std::__1::vector<GameCore::Definition::UnitCapture*, std::__1::allocator<GameCore::Definition::UnitCapture*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2313370);
}

// XP2 pending 0x2313390
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::size() const {
    /* XP2 assembly
    0x2313390: mov    rax,QWORD PTR [rdi+0x8]
    0x2313394: sub    rax,QWORD PTR [rdi]
    0x2313397: shr    rax,0x3
    0x231339b: ret
    */
    xp2::unimplemented(0x2313390);
}

// XP2 pending 0x23133a0
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::push_back(GameCore::Definition::UnitCapture * value) {
    /* XP2 assembly
    0x23133a0: push   rax
    0x23133a1: mov    QWORD PTR [rsp],rsi
    0x23133a5: mov    rax,QWORD PTR [rdi+0x8]
    0x23133a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23133ad: jae    23133bd
    0x23133af: mov    rcx,QWORD PTR [rsp]
    0x23133b3: mov    QWORD PTR [rax],rcx
    0x23133b6: add    QWORD PTR [rdi+0x8],0x8
    0x23133bb: pop    rax
    0x23133bc: ret
    0x23133bd: mov    rsi,rsp
    0x23133c0: call   1f65150 <void std::__1::vector<GameCore::Definition::UnitCapture*, std::__1::allocator<GameCore::Definition::UnitCapture*> >::__emplace_back_slow_path<GameCore::Definition::UnitCapture*>(GameCore::Definition::UnitCapture*&&)@plt>
    0x23133c5: pop    rax
    0x23133c6: ret
    */
    xp2::unimplemented(0x23133a0);
}

// XP2 pending 0x231ef60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::begin() {
    /* XP2 assembly
    0x231ef60: mov    rax,QWORD PTR [rdi]
    0x231ef63: ret
    */
    xp2::unimplemented(0x231ef60);
}

// XP2 pending 0x231ef70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::end() {
    /* XP2 assembly
    0x231ef70: mov    rax,QWORD PTR [rdi+0x8]
    0x231ef74: ret
    */
    xp2::unimplemented(0x231ef70);
}

// XP2 pending 0x2323fa0
const GameCore::Definition::UnitCapture * DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323fa0: push   rbp
    0x2323fa1: push   r15
    0x2323fa3: push   r14
    0x2323fa5: push   rbx
    0x2323fa6: push   rax
    0x2323fa7: mov    r14d,esi
    0x2323faa: mov    rbp,QWORD PTR [rdi]
    0x2323fad: mov    r15,QWORD PTR [rdi+0x8]
    0x2323fb1: cmp    rbp,r15
    0x2323fb4: je     2323fda
    0x2323fb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323fc0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323fc4: mov    rdi,rbx
    0x2323fc7: call   1e756b0 <GameCore::Definition::UnitCapture::GetDatabaseRowId() const@plt>
    0x2323fcc: cmp    eax,r14d
    0x2323fcf: je     2323fdc
    0x2323fd1: add    rbp,0x8
    0x2323fd5: cmp    r15,rbp
    0x2323fd8: jne    2323fc0
    0x2323fda: xor    ebx,ebx
    0x2323fdc: mov    rax,rbx
    0x2323fdf: add    rsp,0x8
    0x2323fe3: pop    rbx
    0x2323fe4: pop    r14
    0x2323fe6: pop    r15
    0x2323fe8: pop    rbp
    0x2323fe9: ret
    */
    xp2::unimplemented(0x2323fa0);
}

// XP2 pending 0x2247760
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247760: xorps  xmm0,xmm0
    0x2247763: movups XMMWORD PTR [rdi],xmm0
    0x2247766: mov    QWORD PTR [rdi+0x10],0x0
    0x224776e: ret
    */
    xp2::unimplemented(0x2247760);
}

// XP2 pending 0x2247950
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247950: push   rbx
    0x2247951: mov    rbx,rdi
    0x2247954: call   1e036c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::clear()@plt>
    0x2247959: mov    rdi,rbx
    0x224795c: pop    rbx
    0x224795d: jmp    1faa050 <std::__1::__vector_base<GameCore::Definition::UnitPromotionPrereq*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247950);
}

// XP2 pending 0x22a6330
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::clear() {
    /* XP2 assembly
    0x22a6330: push   r15
    0x22a6332: push   r14
    0x22a6334: push   rbx
    0x22a6335: mov    r14,rdi
    0x22a6338: mov    rbx,QWORD PTR [r14]
    0x22a633b: mov    r15,QWORD PTR [r14+0x8]
    0x22a633f: cmp    rbx,r15
    0x22a6342: je     22a6367
    0x22a6344: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6350: mov    rdi,QWORD PTR [rbx]
    0x22a6353: test   rdi,rdi
    0x22a6356: je     22a635e
    0x22a6358: mov    rax,QWORD PTR [rdi]
    0x22a635b: call   QWORD PTR [rax+0x8]
    0x22a635e: add    rbx,0x8
    0x22a6362: cmp    r15,rbx
    0x22a6365: jne    22a6350
    0x22a6367: mov    rax,QWORD PTR [r14]
    0x22a636a: mov    QWORD PTR [r14+0x8],rax
    0x22a636e: pop    rbx
    0x22a636f: pop    r14
    0x22a6371: pop    r15
    0x22a6373: ret
    */
    xp2::unimplemented(0x22a6330);
}

// XP2 pending 0x2315f20
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2315f20: mov    esi,esi
    0x2315f22: jmp    1ec93a0 <std::__1::vector<GameCore::Definition::UnitPromotionPrereq*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2315f20);
}

// XP2 pending 0x2315f40
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::size() const {
    /* XP2 assembly
    0x2315f40: mov    rax,QWORD PTR [rdi+0x8]
    0x2315f44: sub    rax,QWORD PTR [rdi]
    0x2315f47: shr    rax,0x3
    0x2315f4b: ret
    */
    xp2::unimplemented(0x2315f40);
}

// XP2 pending 0x2315f50
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::push_back(GameCore::Definition::UnitPromotionPrereq * value) {
    /* XP2 assembly
    0x2315f50: push   rax
    0x2315f51: mov    QWORD PTR [rsp],rsi
    0x2315f55: mov    rax,QWORD PTR [rdi+0x8]
    0x2315f59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2315f5d: jae    2315f6d
    0x2315f5f: mov    rcx,QWORD PTR [rsp]
    0x2315f63: mov    QWORD PTR [rax],rcx
    0x2315f66: add    QWORD PTR [rdi+0x8],0x8
    0x2315f6b: pop    rax
    0x2315f6c: ret
    0x2315f6d: mov    rsi,rsp
    0x2315f70: call   1f53dc0 <void std::__1::vector<GameCore::Definition::UnitPromotionPrereq*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotionPrereq*>(GameCore::Definition::UnitPromotionPrereq*&&)@plt>
    0x2315f75: pop    rax
    0x2315f76: ret
    */
    xp2::unimplemented(0x2315f50);
}

// XP2 pending 0x231f150
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::begin() {
    /* XP2 assembly
    0x231f150: mov    rax,QWORD PTR [rdi]
    0x231f153: ret
    */
    xp2::unimplemented(0x231f150);
}

// XP2 pending 0x231f160
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::end() {
    /* XP2 assembly
    0x231f160: mov    rax,QWORD PTR [rdi+0x8]
    0x231f164: ret
    */
    xp2::unimplemented(0x231f160);
}

// XP2 pending 0x2324f00
const GameCore::Definition::UnitPromotionPrereq * DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2324f00: push   rbp
    0x2324f01: push   r15
    0x2324f03: push   r14
    0x2324f05: push   rbx
    0x2324f06: push   rax
    0x2324f07: mov    r14d,esi
    0x2324f0a: mov    rbp,QWORD PTR [rdi]
    0x2324f0d: mov    r15,QWORD PTR [rdi+0x8]
    0x2324f11: cmp    rbp,r15
    0x2324f14: je     2324f3a
    0x2324f16: cs nop WORD PTR [rax+rax*1+0x0]
    0x2324f20: mov    rbx,QWORD PTR [rbp+0x0]
    0x2324f24: mov    rdi,rbx
    0x2324f27: call   1fa6fb0 <GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const@plt>
    0x2324f2c: cmp    eax,r14d
    0x2324f2f: je     2324f3c
    0x2324f31: add    rbp,0x8
    0x2324f35: cmp    r15,rbp
    0x2324f38: jne    2324f20
    0x2324f3a: xor    ebx,ebx
    0x2324f3c: mov    rax,rbx
    0x2324f3f: add    rsp,0x8
    0x2324f43: pop    rbx
    0x2324f44: pop    r14
    0x2324f46: pop    r15
    0x2324f48: pop    rbp
    0x2324f49: ret
    */
    xp2::unimplemented(0x2324f00);
}

// XP2 pending 0x2247780
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247780: xorps  xmm0,xmm0
    0x2247783: movups XMMWORD PTR [rdi],xmm0
    0x2247786: mov    QWORD PTR [rdi+0x10],0x0
    0x224778e: ret
    */
    xp2::unimplemented(0x2247780);
}

// XP2 pending 0x2247910
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247910: push   rbx
    0x2247911: mov    rbx,rdi
    0x2247914: call   1f7b640 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::clear()@plt>
    0x2247919: mov    rdi,rbx
    0x224791c: pop    rbx
    0x224791d: jmp    1eb2f50 <std::__1::__vector_base<GameCore::Definition::UnitRetreat_XP1*, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247910);
}

// XP2 pending 0x22a6410
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::clear() {
    /* XP2 assembly
    0x22a6410: push   r15
    0x22a6412: push   r14
    0x22a6414: push   rbx
    0x22a6415: mov    r14,rdi
    0x22a6418: mov    rbx,QWORD PTR [r14]
    0x22a641b: mov    r15,QWORD PTR [r14+0x8]
    0x22a641f: cmp    rbx,r15
    0x22a6422: je     22a6447
    0x22a6424: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6430: mov    rdi,QWORD PTR [rbx]
    0x22a6433: test   rdi,rdi
    0x22a6436: je     22a643e
    0x22a6438: mov    rax,QWORD PTR [rdi]
    0x22a643b: call   QWORD PTR [rax+0x8]
    0x22a643e: add    rbx,0x8
    0x22a6442: cmp    r15,rbx
    0x22a6445: jne    22a6430
    0x22a6447: mov    rax,QWORD PTR [r14]
    0x22a644a: mov    QWORD PTR [r14+0x8],rax
    0x22a644e: pop    rbx
    0x22a644f: pop    r14
    0x22a6451: pop    r15
    0x22a6453: ret
    */
    xp2::unimplemented(0x22a6410);
}

// XP2 pending 0x2316a50
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2316a50: mov    esi,esi
    0x2316a52: jmp    1e49750 <std::__1::vector<GameCore::Definition::UnitRetreat_XP1*, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2316a50);
}

// XP2 pending 0x2316a70
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::size() const {
    /* XP2 assembly
    0x2316a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2316a74: sub    rax,QWORD PTR [rdi]
    0x2316a77: shr    rax,0x3
    0x2316a7b: ret
    */
    xp2::unimplemented(0x2316a70);
}

// XP2 pending 0x2316a80
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::push_back(GameCore::Definition::UnitRetreat_XP1 * value) {
    /* XP2 assembly
    0x2316a80: push   rax
    0x2316a81: mov    QWORD PTR [rsp],rsi
    0x2316a85: mov    rax,QWORD PTR [rdi+0x8]
    0x2316a89: cmp    rax,QWORD PTR [rdi+0x10]
    0x2316a8d: jae    2316a9d
    0x2316a8f: mov    rcx,QWORD PTR [rsp]
    0x2316a93: mov    QWORD PTR [rax],rcx
    0x2316a96: add    QWORD PTR [rdi+0x8],0x8
    0x2316a9b: pop    rax
    0x2316a9c: ret
    0x2316a9d: mov    rsi,rsp
    0x2316aa0: call   1eedc30 <void std::__1::vector<GameCore::Definition::UnitRetreat_XP1*, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1*> >::__emplace_back_slow_path<GameCore::Definition::UnitRetreat_XP1*>(GameCore::Definition::UnitRetreat_XP1*&&)@plt>
    0x2316aa5: pop    rax
    0x2316aa6: ret
    */
    xp2::unimplemented(0x2316a80);
}

// XP2 pending 0x231f1e0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::begin() {
    /* XP2 assembly
    0x231f1e0: mov    rax,QWORD PTR [rdi]
    0x231f1e3: ret
    */
    xp2::unimplemented(0x231f1e0);
}

// XP2 pending 0x231f1f0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::end() {
    /* XP2 assembly
    0x231f1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231f1f4: ret
    */
    xp2::unimplemented(0x231f1f0);
}

// XP2 pending 0x28e0580
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::begin() const {
    /* XP2 assembly
    0x28e0580: mov    rax,QWORD PTR [rdi]
    0x28e0583: ret
    */
    xp2::unimplemented(0x28e0580);
}

// XP2 pending 0x28e0590
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">>::end() const {
    /* XP2 assembly
    0x28e0590: mov    rax,QWORD PTR [rdi+0x8]
    0x28e0594: ret
    */
    xp2::unimplemented(0x28e0590);
}

// XP2 pending 0x2247790
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247790: xorps  xmm0,xmm0
    0x2247793: movups XMMWORD PTR [rdi],xmm0
    0x2247796: mov    QWORD PTR [rdi+0x10],0x0
    0x224779e: ret
    */
    xp2::unimplemented(0x2247790);
}

// XP2 pending 0x22478f0
DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::~DefinitionCollection() {
    /* XP2 assembly
    0x22478f0: push   rbx
    0x22478f1: mov    rbx,rdi
    0x22478f4: call   1f795d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::clear()@plt>
    0x22478f9: mov    rdi,rbx
    0x22478fc: pop    rbx
    0x22478fd: jmp    1f40da0 <std::__1::__vector_base<GameCore::Definition::UnitUpgrade*, std::__1::allocator<GameCore::Definition::UnitUpgrade*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22478f0);
}

// XP2 pending 0x22a6480
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::clear() {
    /* XP2 assembly
    0x22a6480: push   r15
    0x22a6482: push   r14
    0x22a6484: push   rbx
    0x22a6485: mov    r14,rdi
    0x22a6488: mov    rbx,QWORD PTR [r14]
    0x22a648b: mov    r15,QWORD PTR [r14+0x8]
    0x22a648f: cmp    rbx,r15
    0x22a6492: je     22a64b7
    0x22a6494: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a64a0: mov    rdi,QWORD PTR [rbx]
    0x22a64a3: test   rdi,rdi
    0x22a64a6: je     22a64ae
    0x22a64a8: mov    rax,QWORD PTR [rdi]
    0x22a64ab: call   QWORD PTR [rax+0x8]
    0x22a64ae: add    rbx,0x8
    0x22a64b2: cmp    r15,rbx
    0x22a64b5: jne    22a64a0
    0x22a64b7: mov    rax,QWORD PTR [r14]
    0x22a64ba: mov    QWORD PTR [r14+0x8],rax
    0x22a64be: pop    rbx
    0x22a64bf: pop    r14
    0x22a64c1: pop    r15
    0x22a64c3: ret
    */
    xp2::unimplemented(0x22a6480);
}

// XP2 pending 0x2316d50
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2316d50: mov    esi,esi
    0x2316d52: jmp    1f02610 <std::__1::vector<GameCore::Definition::UnitUpgrade*, std::__1::allocator<GameCore::Definition::UnitUpgrade*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x2316d50);
}

// XP2 pending 0x2316d70
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::size() const {
    /* XP2 assembly
    0x2316d70: mov    rax,QWORD PTR [rdi+0x8]
    0x2316d74: sub    rax,QWORD PTR [rdi]
    0x2316d77: shr    rax,0x3
    0x2316d7b: ret
    */
    xp2::unimplemented(0x2316d70);
}

// XP2 pending 0x2316d80
void DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::push_back(GameCore::Definition::UnitUpgrade * value) {
    /* XP2 assembly
    0x2316d80: push   rax
    0x2316d81: mov    QWORD PTR [rsp],rsi
    0x2316d85: mov    rax,QWORD PTR [rdi+0x8]
    0x2316d89: cmp    rax,QWORD PTR [rdi+0x10]
    0x2316d8d: jae    2316d9d
    0x2316d8f: mov    rcx,QWORD PTR [rsp]
    0x2316d93: mov    QWORD PTR [rax],rcx
    0x2316d96: add    QWORD PTR [rdi+0x8],0x8
    0x2316d9b: pop    rax
    0x2316d9c: ret
    0x2316d9d: mov    rsi,rsp
    0x2316da0: call   1f20030 <void std::__1::vector<GameCore::Definition::UnitUpgrade*, std::__1::allocator<GameCore::Definition::UnitUpgrade*> >::__emplace_back_slow_path<GameCore::Definition::UnitUpgrade*>(GameCore::Definition::UnitUpgrade*&&)@plt>
    0x2316da5: pop    rax
    0x2316da6: ret
    */
    xp2::unimplemented(0x2316d80);
}

// XP2 pending 0x231f210
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::begin() {
    /* XP2 assembly
    0x231f210: mov    rax,QWORD PTR [rdi]
    0x231f213: ret
    */
    xp2::unimplemented(0x231f210);
}

// XP2 pending 0x231f220
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::end() {
    /* XP2 assembly
    0x231f220: mov    rax,QWORD PTR [rdi+0x8]
    0x231f224: ret
    */
    xp2::unimplemented(0x231f220);
}

// XP2 pending 0x2323bf0
const GameCore::Definition::UnitUpgrade * DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323bf0: push   rbp
    0x2323bf1: push   r15
    0x2323bf3: push   r14
    0x2323bf5: push   rbx
    0x2323bf6: push   rax
    0x2323bf7: mov    r14d,esi
    0x2323bfa: mov    rbp,QWORD PTR [rdi]
    0x2323bfd: mov    r15,QWORD PTR [rdi+0x8]
    0x2323c01: cmp    rbp,r15
    0x2323c04: je     2323c2a
    0x2323c06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323c10: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323c14: mov    rdi,rbx
    0x2323c17: call   1f17150 <GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const@plt>
    0x2323c1c: cmp    eax,r14d
    0x2323c1f: je     2323c2c
    0x2323c21: add    rbp,0x8
    0x2323c25: cmp    r15,rbp
    0x2323c28: jne    2323c10
    0x2323c2a: xor    ebx,ebx
    0x2323c2c: mov    rax,rbx
    0x2323c2f: add    rsp,0x8
    0x2323c33: pop    rbx
    0x2323c34: pop    r14
    0x2323c36: pop    r15
    0x2323c38: pop    rbp
    0x2323c39: ret
    */
    xp2::unimplemented(0x2323bf0);
}

// XP2 pending 0x2247670
DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247670: xorps  xmm0,xmm0
    0x2247673: movups XMMWORD PTR [rdi],xmm0
    0x2247676: mov    QWORD PTR [rdi+0x10],0x0
    0x224767e: ret
    */
    xp2::unimplemented(0x2247670);
}

// XP2 pending 0x2247b30
DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247b30: push   rbx
    0x2247b31: mov    rbx,rdi
    0x2247b34: call   1f33aa0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::clear()@plt>
    0x2247b39: mov    rdi,rbx
    0x2247b3c: pop    rbx
    0x2247b3d: jmp    1e42a20 <std::__1::__vector_base<GameCore::Definition::Unit_BuildingPrereq*, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247b30);
}

// XP2 pending 0x22a5ca0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::clear() {
    /* XP2 assembly
    0x22a5ca0: push   r15
    0x22a5ca2: push   r14
    0x22a5ca4: push   rbx
    0x22a5ca5: mov    r14,rdi
    0x22a5ca8: mov    rbx,QWORD PTR [r14]
    0x22a5cab: mov    r15,QWORD PTR [r14+0x8]
    0x22a5caf: cmp    rbx,r15
    0x22a5cb2: je     22a5cd7
    0x22a5cb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5cc0: mov    rdi,QWORD PTR [rbx]
    0x22a5cc3: test   rdi,rdi
    0x22a5cc6: je     22a5cce
    0x22a5cc8: mov    rax,QWORD PTR [rdi]
    0x22a5ccb: call   QWORD PTR [rax+0x8]
    0x22a5cce: add    rbx,0x8
    0x22a5cd2: cmp    r15,rbx
    0x22a5cd5: jne    22a5cc0
    0x22a5cd7: mov    rax,QWORD PTR [r14]
    0x22a5cda: mov    QWORD PTR [r14+0x8],rax
    0x22a5cde: pop    rbx
    0x22a5cdf: pop    r14
    0x22a5ce1: pop    r15
    0x22a5ce3: ret
    */
    xp2::unimplemented(0x22a5ca0);
}

// XP2 pending 0x230fec0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230fec0: mov    esi,esi
    0x230fec2: jmp    1f4a160 <std::__1::vector<GameCore::Definition::Unit_BuildingPrereq*, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x230fec0);
}

// XP2 pending 0x230fee0
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::size() const {
    /* XP2 assembly
    0x230fee0: mov    rax,QWORD PTR [rdi+0x8]
    0x230fee4: sub    rax,QWORD PTR [rdi]
    0x230fee7: shr    rax,0x3
    0x230feeb: ret
    */
    xp2::unimplemented(0x230fee0);
}

// XP2 pending 0x230fef0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::push_back(GameCore::Definition::Unit_BuildingPrereq * value) {
    /* XP2 assembly
    0x230fef0: push   rax
    0x230fef1: mov    QWORD PTR [rsp],rsi
    0x230fef5: mov    rax,QWORD PTR [rdi+0x8]
    0x230fef9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230fefd: jae    230ff0d
    0x230feff: mov    rcx,QWORD PTR [rsp]
    0x230ff03: mov    QWORD PTR [rax],rcx
    0x230ff06: add    QWORD PTR [rdi+0x8],0x8
    0x230ff0b: pop    rax
    0x230ff0c: ret
    0x230ff0d: mov    rsi,rsp
    0x230ff10: call   1f2be40 <void std::__1::vector<GameCore::Definition::Unit_BuildingPrereq*, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq*> >::__emplace_back_slow_path<GameCore::Definition::Unit_BuildingPrereq*>(GameCore::Definition::Unit_BuildingPrereq*&&)@plt>
    0x230ff15: pop    rax
    0x230ff16: ret
    */
    xp2::unimplemented(0x230fef0);
}

// XP2 pending 0x231ecd0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::begin() {
    /* XP2 assembly
    0x231ecd0: mov    rax,QWORD PTR [rdi]
    0x231ecd3: ret
    */
    xp2::unimplemented(0x231ecd0);
}

// XP2 pending 0x231ece0
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::end() {
    /* XP2 assembly
    0x231ece0: mov    rax,QWORD PTR [rdi+0x8]
    0x231ece4: ret
    */
    xp2::unimplemented(0x231ece0);
}

// XP2 pending 0x2869250
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::begin() const {
    /* XP2 assembly
    0x2869250: mov    rax,QWORD PTR [rdi]
    0x2869253: ret
    */
    xp2::unimplemented(0x2869250);
}

// XP2 pending 0x2869260
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">>::end() const {
    /* XP2 assembly
    0x2869260: mov    rax,QWORD PTR [rdi+0x8]
    0x2869264: ret
    */
    xp2::unimplemented(0x2869260);
}

// XP2 pending 0x2247690
DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::DefinitionCollection() {
    /* XP2 assembly
    0x2247690: xorps  xmm0,xmm0
    0x2247693: movups XMMWORD PTR [rdi],xmm0
    0x2247696: mov    QWORD PTR [rdi+0x10],0x0
    0x224769e: ret
    */
    xp2::unimplemented(0x2247690);
}

// XP2 pending 0x2247af0
DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247af0: push   rbx
    0x2247af1: mov    rbx,rdi
    0x2247af4: call   1e2edc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::clear()@plt>
    0x2247af9: mov    rdi,rbx
    0x2247afc: pop    rbx
    0x2247afd: jmp    1f93aa0 <std::__1::__vector_base<GameCore::Definition::Unit_RebellionTag*, std::__1::allocator<GameCore::Definition::Unit_RebellionTag*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2247af0);
}

// XP2 pending 0x22a5d80
void DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::clear() {
    /* XP2 assembly
    0x22a5d80: push   r15
    0x22a5d82: push   r14
    0x22a5d84: push   rbx
    0x22a5d85: mov    r14,rdi
    0x22a5d88: mov    rbx,QWORD PTR [r14]
    0x22a5d8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5d8f: cmp    rbx,r15
    0x22a5d92: je     22a5db7
    0x22a5d94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5da0: mov    rdi,QWORD PTR [rbx]
    0x22a5da3: test   rdi,rdi
    0x22a5da6: je     22a5dae
    0x22a5da8: mov    rax,QWORD PTR [rdi]
    0x22a5dab: call   QWORD PTR [rax+0x8]
    0x22a5dae: add    rbx,0x8
    0x22a5db2: cmp    r15,rbx
    0x22a5db5: jne    22a5da0
    0x22a5db7: mov    rax,QWORD PTR [r14]
    0x22a5dba: mov    QWORD PTR [r14+0x8],rax
    0x22a5dbe: pop    rbx
    0x22a5dbf: pop    r14
    0x22a5dc1: pop    r15
    0x22a5dc3: ret
    */
    xp2::unimplemented(0x22a5d80);
}

// XP2 pending 0x23109e0
void DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23109e0: mov    esi,esi
    0x23109e2: jmp    1f2e1d0 <std::__1::vector<GameCore::Definition::Unit_RebellionTag*, std::__1::allocator<GameCore::Definition::Unit_RebellionTag*> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x23109e0);
}

// XP2 pending 0x2310a00
uint32_t DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::size() const {
    /* XP2 assembly
    0x2310a00: mov    rax,QWORD PTR [rdi+0x8]
    0x2310a04: sub    rax,QWORD PTR [rdi]
    0x2310a07: shr    rax,0x3
    0x2310a0b: ret
    */
    xp2::unimplemented(0x2310a00);
}

// XP2 pending 0x2310a10
void DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::push_back(GameCore::Definition::Unit_RebellionTag * value) {
    /* XP2 assembly
    0x2310a10: push   rax
    0x2310a11: mov    QWORD PTR [rsp],rsi
    0x2310a15: mov    rax,QWORD PTR [rdi+0x8]
    0x2310a19: cmp    rax,QWORD PTR [rdi+0x10]
    0x2310a1d: jae    2310a2d
    0x2310a1f: mov    rcx,QWORD PTR [rsp]
    0x2310a23: mov    QWORD PTR [rax],rcx
    0x2310a26: add    QWORD PTR [rdi+0x8],0x8
    0x2310a2b: pop    rax
    0x2310a2c: ret
    0x2310a2d: mov    rsi,rsp
    0x2310a30: call   1ea5100 <void std::__1::vector<GameCore::Definition::Unit_RebellionTag*, std::__1::allocator<GameCore::Definition::Unit_RebellionTag*> >::__emplace_back_slow_path<GameCore::Definition::Unit_RebellionTag*>(GameCore::Definition::Unit_RebellionTag*&&)@plt>
    0x2310a35: pop    rax
    0x2310a36: ret
    */
    xp2::unimplemented(0x2310a10);
}

// XP2 pending 0x231ed60
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::begin() {
    /* XP2 assembly
    0x231ed60: mov    rax,QWORD PTR [rdi]
    0x231ed63: ret
    */
    xp2::unimplemented(0x231ed60);
}

// XP2 pending 0x231ed70
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::end() {
    /* XP2 assembly
    0x231ed70: mov    rax,QWORD PTR [rdi+0x8]
    0x231ed74: ret
    */
    xp2::unimplemented(0x231ed70);
}

// XP2 pending 0x2879330
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::begin() const {
    /* XP2 assembly
    0x2879330: mov    rax,QWORD PTR [rdi]
    0x2879333: ret
    */
    xp2::unimplemented(0x2879330);
}

// XP2 pending 0x2879340
xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator"> DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">>::end() const {
    /* XP2 assembly
    0x2879340: mov    rax,QWORD PTR [rdi+0x8]
    0x2879344: ret
    */
    xp2::unimplemented(0x2879340);
}

} // namespace GameCore::Definition
