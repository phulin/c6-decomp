#include "xp2/GameCore/City/Commands/XP1/Purchase.hpp"

namespace xp2::GameCore::City::Commands::XP1 {

// XP2 pending 0x2820660
void Purchase::Register() {
    /* XP2 assembly
    0x2820660: push   r14
    0x2820662: push   rbx
    0x2820663: push   rax
    0x2820664: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x2820669: mov    rbx,rax
    0x282066c: mov    rax,QWORD PTR [rbx]
    0x282066f: mov    r14,QWORD PTR [rax+0xb0]
    0x2820676: call   1e39cc0 <GameCore::City::Commands::XP1::Purchase::Create()@plt>
    0x282067b: mov    rdi,rbx
    0x282067e: mov    rsi,rax
    0x2820681: mov    rax,r14
    0x2820684: add    rsp,0x8
    0x2820688: pop    rbx
    0x2820689: pop    r14
    0x282068b: jmp    rax
    */
    xp2::unimplemented(0x2820660);
}

// XP2 pending 0x2820690
GameCore::City::Commands::XP1::Purchase * Purchase::Create() {
    /* XP2 assembly
    0x2820690: push   rbp
    0x2820691: push   r14
    0x2820693: push   rbx
    0x2820694: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2820699: mov    ebp,eax
    0x282069b: lea    rdx,[rip+0x6f8536]        # 2f18bd8 <typeinfo name for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x38>
    0x28206a2: mov    edi,0x10
    0x28206a7: mov    ecx,0x26
    0x28206ac: mov    r8d,0x33
    0x28206b2: xor    r9d,r9d
    0x28206b5: mov    esi,ebp
    0x28206b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28206bc: mov    rbx,rax
    0x28206bf: mov    rdi,rbx
    0x28206c2: call   1f07e10 <GameCore::City::Commands::XP1::Purchase::Purchase()@plt>
    0x28206c7: mov    rax,rbx
    0x28206ca: pop    rbx
    0x28206cb: pop    r14
    0x28206cd: pop    rbp
    0x28206ce: ret
    0x28206cf: mov    r14,rax
    0x28206d2: lea    rdx,[rip+0x6f84ff]        # 2f18bd8 <typeinfo name for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x38>
    0x28206d9: mov    ecx,0x26
    0x28206de: mov    r8d,0x33
    0x28206e4: xor    r9d,r9d
    0x28206e7: mov    rdi,rbx
    0x28206ea: mov    esi,ebp
    0x28206ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x28206f1: mov    rdi,r14
    0x28206f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2820690);
}

// XP2 pending 0x2820700
Purchase::Purchase() {
    /* XP2 assembly
    0x2820700: push   rbx
    0x2820701: mov    rbx,rdi
    0x2820704: call   1e10340 <GameCore::City::Commands::Purchase::Purchase()@plt>
    0x2820709: mov    rax,QWORD PTR [rip+0x12f7ed0]        # 3b185e0 <vtable for GameCore::City::Commands::XP1::Purchase+0x5e1e0>
    0x2820710: add    rax,0x10
    0x2820714: mov    QWORD PTR [rbx],rax
    0x2820717: pop    rbx
    0x2820718: ret
    */
    xp2::unimplemented(0x2820700);
}

// XP2 pending 0x2821300
bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x2821300: push   rbp
    0x2821301: push   r15
    0x2821303: push   r14
    0x2821305: push   rbx
    0x2821306: sub    rsp,0x28
    0x282130a: mov    rbx,rsi
    0x282130d: mov    r14d,edi
    0x2821310: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x2821315: mov    rcx,QWORD PTR [rax]
    0x2821318: mov    esi,0x58dbb288
    0x282131d: mov    rdi,rax
    0x2821320: call   QWORD PTR [rcx+0x78]
    0x2821323: mov    rbp,rax
    0x2821326: test   rbp,rbp
    0x2821329: je     2821399
    0x282132b: mov    rdi,rbp
    0x282132e: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x2821333: mov    DWORD PTR [rbx],eax
    0x2821335: mov    rax,QWORD PTR [rbp+0x0]
    0x2821339: mov    r15,rsp
    0x282133c: mov    rdi,r15
    0x282133f: mov    rsi,rbp
    0x2821342: call   QWORD PTR [rax+0x30]
    0x2821345: mov    rax,QWORD PTR [rsp]
    0x2821349: mov    rcx,QWORD PTR [rsp+0x8]
    0x282134e: xorps  xmm0,xmm0
    0x2821351: movaps XMMWORD PTR [rsp],xmm0
    0x2821355: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821359: mov    QWORD PTR [rsp+0x18],rdx
    0x282135e: mov    QWORD PTR [rbx+0x8],rax
    0x2821362: mov    rax,QWORD PTR [rbx+0x10]
    0x2821366: mov    QWORD PTR [rsp+0x20],rax
    0x282136b: mov    QWORD PTR [rbx+0x10],rcx
    0x282136f: lea    rdi,[rsp+0x18]
    0x2821374: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821379: mov    rdi,r15
    0x282137c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821381: mov    rax,QWORD PTR [rbp+0x0]
    0x2821385: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821389: mov    rdi,rbp
    0x282138c: mov    esi,r14d
    0x282138f: call   QWORD PTR [rax+0x80]
    0x2821395: mov    al,0x1
    0x2821397: jmp    282139b
    0x2821399: xor    eax,eax
    0x282139b: add    rsp,0x28
    0x282139f: pop    rbx
    0x28213a0: pop    r14
    0x28213a2: pop    r15
    0x28213a4: pop    rbp
    0x28213a5: ret
    */
    xp2::unimplemented(0x2821300);
}

// XP2 pending 0x28213b0
bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x28213b0: push   rbp
    0x28213b1: push   r15
    0x28213b3: push   r14
    0x28213b5: push   rbx
    0x28213b6: sub    rsp,0x28
    0x28213ba: mov    rbx,rdx
    0x28213bd: mov    r14d,edi
    0x28213c0: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x28213c5: mov    rcx,QWORD PTR [rax]
    0x28213c8: mov    esi,0x58dbb288
    0x28213cd: mov    rdi,rax
    0x28213d0: call   QWORD PTR [rcx+0x78]
    0x28213d3: mov    rbp,rax
    0x28213d6: test   rbp,rbp
    0x28213d9: je     2821449
    0x28213db: mov    rdi,rbp
    0x28213de: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x28213e3: mov    DWORD PTR [rbx],eax
    0x28213e5: mov    rax,QWORD PTR [rbp+0x0]
    0x28213e9: mov    r15,rsp
    0x28213ec: mov    rdi,r15
    0x28213ef: mov    rsi,rbp
    0x28213f2: call   QWORD PTR [rax+0x30]
    0x28213f5: mov    rax,QWORD PTR [rsp]
    0x28213f9: mov    rcx,QWORD PTR [rsp+0x8]
    0x28213fe: xorps  xmm0,xmm0
    0x2821401: movaps XMMWORD PTR [rsp],xmm0
    0x2821405: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821409: mov    QWORD PTR [rsp+0x18],rdx
    0x282140e: mov    QWORD PTR [rbx+0x8],rax
    0x2821412: mov    rax,QWORD PTR [rbx+0x10]
    0x2821416: mov    QWORD PTR [rsp+0x20],rax
    0x282141b: mov    QWORD PTR [rbx+0x10],rcx
    0x282141f: lea    rdi,[rsp+0x18]
    0x2821424: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821429: mov    rdi,r15
    0x282142c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821431: mov    rax,QWORD PTR [rbp+0x0]
    0x2821435: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821439: mov    rdi,rbp
    0x282143c: mov    esi,r14d
    0x282143f: call   QWORD PTR [rax+0x80]
    0x2821445: mov    al,0x1
    0x2821447: jmp    282144b
    0x2821449: xor    eax,eax
    0x282144b: add    rsp,0x28
    0x282144f: pop    rbx
    0x2821450: pop    r14
    0x2821452: pop    r15
    0x2821454: pop    rbp
    0x2821455: ret
    */
    xp2::unimplemented(0x28213b0);
}

// XP2 pending 0x2821540
Purchase::~Purchase() {
    /* XP2 assembly
    0x2821540: push   rbx
    0x2821541: mov    rbx,rdi
    0x2821544: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x2821549: mov    rdi,rbx
    0x282154c: pop    rbx
    0x282154d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2821540);
}

// XP2 pending 0x28209d0
xp2::Type<"AutoVariableString"> Purchase::ClassParameters::toString() const {
    /* XP2 assembly
    0x28209d0: push   rbp
    0x28209d1: push   r15
    0x28209d3: push   r14
    0x28209d5: push   rbx
    0x28209d6: push   rax
    0x28209d7: mov    rbx,rsi
    0x28209da: mov    r14,rdi
    0x28209dd: cmp    DWORD PTR [rbx+0x14],0x2
    0x28209e1: jne    2820a34
    0x28209e3: mov    rdi,r14
    0x28209e6: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28209eb: mov    esi,0x80
    0x28209f0: mov    rdi,r14
    0x28209f3: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28209f8: mov    r15d,DWORD PTR [rbx+0x8]
    0x28209fc: mov    edi,DWORD PTR [rbx+0x18]
    0x28209ff: call   1ec4cb0 <GameCore::Types::GetName(GameCore::DistrictTypes)@plt>
    0x2820a04: mov    rcx,rax
    0x2820a07: mov    r8d,DWORD PTR [rbx+0x18]
    0x2820a0b: mov    r9d,DWORD PTR [rbx+0x20]
    0x2820a0f: mov    ebp,DWORD PTR [rbx+0xc]
    0x2820a12: mov    ebx,DWORD PTR [rbx+0x10]
    0x2820a15: lea    rsi,[rip+0x6f821f]        # 2f18c3b <typeinfo name for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x9b>
    0x2820a1c: mov    eax,0x0
    0x2820a21: mov    rdi,r14
    0x2820a24: mov    edx,r15d
    0x2820a27: push   rbx
    0x2820a28: push   rbp
    0x2820a29: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2820a2e: add    rsp,0x10
    0x2820a32: jmp    2820a3f
    0x2820a34: mov    rdi,r14
    0x2820a37: mov    rsi,rbx
    0x2820a3a: call   1fa2ba0 <GameCore::City::Commands::Purchase::ClassParameters::toString() const@plt>
    0x2820a3f: mov    rax,r14
    0x2820a42: add    rsp,0x8
    0x2820a46: pop    rbx
    0x2820a47: pop    r14
    0x2820a49: pop    r15
    0x2820a4b: pop    rbp
    0x2820a4c: ret
    0x2820a4d: mov    rbx,rax
    0x2820a50: mov    rdi,r14
    0x2820a53: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2820a58: mov    rdi,rbx
    0x2820a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28209d0);
}

// XP2 pending 0x28214b0
Purchase::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x28214b0: push   rbx
    0x28214b1: mov    rbx,rdi
    0x28214b4: call   1e0fe30 <GameCore::City::Commands::Purchase::ClassParameters::ClassParameters()@plt>
    0x28214b9: mov    rax,QWORD PTR [rip+0x12eead8]        # 3b0ff98 <vtable for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x55ae0>
    0x28214c0: add    rax,0x10
    0x28214c4: mov    QWORD PTR [rbx],rax
    0x28214c7: pop    rbx
    0x28214c8: ret
    */
    xp2::unimplemented(0x28214b0);
}

// XP2 pending 0x2821560
Purchase::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2821560: push   rbx
    0x2821561: mov    rbx,rdi
    0x2821564: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2821569: mov    rdi,rbx
    0x282156c: pop    rbx
    0x282156d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2821560);
}

} // namespace xp2::GameCore::City::Commands::XP1
