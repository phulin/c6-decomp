#include "xp2/GameCore/Cache/City/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::City::EventStream {

// XP2 pending 0x2717e00
Entry::Entry() {
    /* XP2 assembly
    0x2717e00: push   rbp
    0x2717e01: push   r15
    0x2717e03: push   r14
    0x2717e05: push   r13
    0x2717e07: push   r12
    0x2717e09: push   rbx
    0x2717e0a: push   rax
    0x2717e0b: mov    rbx,rdi
    0x2717e0e: call   1f25180 <GameCore::Cache::City::EventStream::Entry::Common::Common()@plt>
    0x2717e13: lea    rdi,[rbx+0xa0]
    0x2717e1a: call   1f8b5f0 <GameCore::Cache::City::EventStream::Entry::Growth::Growth()@plt>
    0x2717e1f: lea    rdi,[rbx+0x140]
    0x2717e26: call   1e93c10 <GameCore::Cache::City::EventStream::Entry::Culture::Culture()@plt>
    0x2717e2b: lea    rdi,[rbx+0x15c]
    0x2717e32: call   1f53030 <GameCore::Cache::City::EventStream::Entry::Gold::Gold()@plt>
    0x2717e37: lea    r14,[rbx+0x168]
    0x2717e3e: mov    rdi,r14
    0x2717e41: call   1e241b0 <GameCore::Cache::City::EventStream::Entry::Religion::Religion()@plt>
    0x2717e46: lea    rdi,[rbx+0x1c8]
    0x2717e4d: call   1f8e5d0 <GameCore::Cache::City::EventStream::Entry::Districts::Districts()@plt>
    0x2717e52: lea    r15,[rbx+0x1d8]
    0x2717e59: mov    rdi,r15
    0x2717e5c: call   1effcc0 <GameCore::Cache::City::EventStream::Entry::Trade::Trade()@plt>
    0x2717e61: lea    r12,[rbx+0x2a0]
    0x2717e68: mov    rdi,r12
    0x2717e6b: call   1f11be0 <GameCore::Cache::City::EventStream::Entry::CulturalIdentity::CulturalIdentity()@plt>
    0x2717e70: lea    rbp,[rbx+0x388]
    0x2717e77: mov    rdi,rbp
    0x2717e7a: call   1f56c30 <GameCore::Cache::City::EventStream::Entry::Power::Power()@plt>
    0x2717e7f: lea    r13,[rbx+0x420]
    0x2717e86: mov    rdi,r13
    0x2717e89: call   1f46380 <GameCore::Cache::City::EventStream::Entry::CityAi::CityAi()@plt>
    0x2717e8e: lea    rdi,[rbx+0x4d8]
    0x2717e95: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2717e9a: add    rsp,0x8
    0x2717e9e: pop    rbx
    0x2717e9f: pop    r12
    0x2717ea1: pop    r13
    0x2717ea3: pop    r14
    0x2717ea5: pop    r15
    0x2717ea7: pop    rbp
    0x2717ea8: ret
    0x2717ea9: mov    QWORD PTR [rsp],rax
    0x2717ead: mov    rdi,r13
    0x2717eb0: call   1efe0d0 <GameCore::Cache::City::EventStream::Entry::CityAi::~CityAi()@plt>
    0x2717eb5: jmp    2717ebb
    0x2717eb7: mov    QWORD PTR [rsp],rax
    0x2717ebb: mov    rdi,rbp
    0x2717ebe: call   1f1c440 <GameCore::Cache::City::EventStream::Entry::Power::~Power()@plt>
    0x2717ec3: jmp    2717ec9
    0x2717ec5: mov    QWORD PTR [rsp],rax
    0x2717ec9: mov    rdi,r12
    0x2717ecc: call   1e8c1b0 <GameCore::Cache::City::EventStream::Entry::CulturalIdentity::~CulturalIdentity()@plt>
    0x2717ed1: jmp    2717ed7
    0x2717ed3: mov    QWORD PTR [rsp],rax
    0x2717ed7: mov    rdi,r15
    0x2717eda: call   1e808c0 <GameCore::Cache::City::EventStream::Entry::Trade::~Trade()@plt>
    0x2717edf: jmp    2717ee5
    0x2717ee1: mov    QWORD PTR [rsp],rax
    0x2717ee5: mov    rdi,r14
    0x2717ee8: call   1e0e0f0 <GameCore::Cache::City::EventStream::Entry::Religion::~Religion()@plt>
    0x2717eed: jmp    2717ef3
    0x2717eef: mov    QWORD PTR [rsp],rax
    0x2717ef3: mov    rdi,rbx
    0x2717ef6: call   1ee5090 <GameCore::Cache::City::EventStream::Entry::Common::~Common()@plt>
    0x2717efb: mov    rdi,QWORD PTR [rsp]
    0x2717eff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2717e00);
}

// XP2 pending 0x2719130
Entry::~Entry() {
    /* XP2 assembly
    0x2719130: push   rbx
    0x2719131: mov    rbx,rdi
    0x2719134: lea    rdi,[rbx+0x4d8]
    0x271913b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2719140: lea    rdi,[rbx+0x420]
    0x2719147: call   1efe0d0 <GameCore::Cache::City::EventStream::Entry::CityAi::~CityAi()@plt>
    0x271914c: lea    rdi,[rbx+0x388]
    0x2719153: call   1f1c440 <GameCore::Cache::City::EventStream::Entry::Power::~Power()@plt>
    0x2719158: lea    rdi,[rbx+0x2a0]
    0x271915f: call   1e8c1b0 <GameCore::Cache::City::EventStream::Entry::CulturalIdentity::~CulturalIdentity()@plt>
    0x2719164: lea    rdi,[rbx+0x1d8]
    0x271916b: call   1e808c0 <GameCore::Cache::City::EventStream::Entry::Trade::~Trade()@plt>
    0x2719170: lea    rdi,[rbx+0x168]
    0x2719177: call   1e0e0f0 <GameCore::Cache::City::EventStream::Entry::Religion::~Religion()@plt>
    0x271917c: mov    rdi,rbx
    0x271917f: pop    rbx
    0x2719180: jmp    1ee5090 <GameCore::Cache::City::EventStream::Entry::Common::~Common()@plt>
    */
    xp2::unimplemented(0x2719130);
}

// XP2 pending 0x2717fa0
Entry::CityAi::CityAi() {
    /* XP2 assembly
    0x2717fa0: mov    DWORD PTR [rdi],0x0
    0x2717fa6: add    rdi,0x8
    0x2717faa: jmp    1e208d0 <GameCore::Cache::AI::CityBuild::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717fa0);
}

// XP2 pending 0x2717fb0
Entry::CityAi::~CityAi() {
    /* XP2 assembly
    0x2717fb0: add    rdi,0x8
    0x2717fb4: jmp    1e1a930 <GameCore::Cache::AI::CityBuild::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2717fb0);
}

// XP2 pending 0x2717f10
Entry::Common::Common() {
    /* XP2 assembly
    0x2717f10: mov    DWORD PTR [rdi],0x0
    0x2717f16: add    rdi,0x8
    0x2717f1a: jmp    1e7d090 <GameCore::Cache::City::Instance::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f10);
}

// XP2 pending 0x2718000
Entry::Common::~Common() {
    /* XP2 assembly
    0x2718000: add    rdi,0x8
    0x2718004: jmp    1f07560 <GameCore::Cache::City::Instance::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2718000);
}

// XP2 pending 0x2717f80
Entry::CulturalIdentity::CulturalIdentity() {
    /* XP2 assembly
    0x2717f80: mov    DWORD PTR [rdi],0x0
    0x2717f86: add    rdi,0x8
    0x2717f8a: jmp    1e32d00 <GameCore::Cache::City::CulturalIdentity::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f80);
}

// XP2 pending 0x2717fd0
Entry::CulturalIdentity::~CulturalIdentity() {
    /* XP2 assembly
    0x2717fd0: add    rdi,0x8
    0x2717fd4: jmp    1e342c0 <GameCore::Cache::City::CulturalIdentity::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2717fd0);
}

// XP2 pending 0x2717f30
Entry::Culture::Culture() {
    /* XP2 assembly
    0x2717f30: mov    DWORD PTR [rdi],0x0
    0x2717f36: add    rdi,0x4
    0x2717f3a: jmp    1f35380 <GameCore::Cache::City::Culture::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f30);
}

// XP2 pending 0x2717f60
Entry::Districts::Districts() {
    /* XP2 assembly
    0x2717f60: mov    DWORD PTR [rdi],0x0
    0x2717f66: ret
    */
    xp2::unimplemented(0x2717f60);
}

// XP2 pending 0x2717f40
Entry::Gold::Gold() {
    /* XP2 assembly
    0x2717f40: mov    DWORD PTR [rdi],0x0
    0x2717f46: ret
    */
    xp2::unimplemented(0x2717f40);
}

// XP2 pending 0x2717f20
Entry::Growth::Growth() {
    /* XP2 assembly
    0x2717f20: mov    DWORD PTR [rdi],0x0
    0x2717f26: add    rdi,0x4
    0x2717f2a: jmp    1e99350 <GameCore::Cache::City::Growth::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f20);
}

// XP2 pending 0x2717f90
Entry::Power::Power() {
    /* XP2 assembly
    0x2717f90: mov    DWORD PTR [rdi],0x0
    0x2717f96: add    rdi,0x8
    0x2717f9a: jmp    1f7c0b0 <GameCore::Cache::City::Power::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f90);
}

// XP2 pending 0x2717fc0
Entry::Power::~Power() {
    /* XP2 assembly
    0x2717fc0: add    rdi,0x8
    0x2717fc4: jmp    1f58670 <GameCore::Cache::City::Power::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2717fc0);
}

// XP2 pending 0x2717f50
Entry::Religion::Religion() {
    /* XP2 assembly
    0x2717f50: mov    DWORD PTR [rdi],0x0
    0x2717f56: add    rdi,0x8
    0x2717f5a: jmp    1f36db0 <GameCore::Cache::City::Religion::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f50);
}

// XP2 pending 0x2717ff0
Entry::Religion::~Religion() {
    /* XP2 assembly
    0x2717ff0: add    rdi,0x8
    0x2717ff4: jmp    1e435d0 <GameCore::Cache::City::Religion::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2717ff0);
}

// XP2 pending 0x2717f70
Entry::Trade::Trade() {
    /* XP2 assembly
    0x2717f70: mov    DWORD PTR [rdi],0x0
    0x2717f76: add    rdi,0x8
    0x2717f7a: jmp    1e70be0 <GameCore::Cache::City::Trade::Values::Values()@plt>
    */
    xp2::unimplemented(0x2717f70);
}

// XP2 pending 0x2717fe0
Entry::Trade::~Trade() {
    /* XP2 assembly
    0x2717fe0: add    rdi,0x8
    0x2717fe4: jmp    1e09c00 <GameCore::Cache::City::Trade::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2717fe0);
}

} // namespace xp2::GameCore::Cache::City::EventStream
