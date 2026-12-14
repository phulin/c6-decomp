#include "xp2/GameCore/City/CulturalIdentity.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x20a12f0
const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    /* XP2 assembly
    0x20a12f0: mov    eax,DWORD PTR [rdi+0x208]
    0x20a12f6: ret
    */
    xp2::unimplemented(0x20a12f0);
}

// XP2 pending 0x27132a0
const int CulturalIdentity::GetTurnsToConversion() const {
    /* XP2 assembly
    0x27132a0: mov    eax,DWORD PTR [rdi+0x20c]
    0x27132a6: ret
    */
    xp2::unimplemented(0x27132a0);
}

// XP2 pending 0x2873560
void CulturalIdentity::HandleLogging(String::Basic sEventType) {
    /* XP2 assembly
    0x2873560: push   rbp
    0x2873561: push   r15
    0x2873563: push   r14
    0x2873565: push   r13
    0x2873567: push   r12
    0x2873569: push   rbx
    0x287356a: sub    rsp,0x68
    0x287356e: mov    rbp,rsi
    0x2873571: mov    rbx,rdi
    0x2873574: mov    rdi,QWORD PTR [rbx+0x98]
    0x287357b: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2873580: mov    edi,eax
    0x2873582: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2873587: mov    r15,rax
    0x287358a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x287358f: mov    rcx,QWORD PTR [rax]
    0x2873592: mov    esi,0xa7b17ba7
    0x2873597: mov    rdi,rax
    0x287359a: call   QWORD PTR [rcx+0x48]
    0x287359d: mov    r14,rax
    0x28735a0: test   r14,r14
    0x28735a3: je     287373c
    0x28735a9: mov    rax,QWORD PTR [r14]
    0x28735ac: mov    rdi,r14
    0x28735af: call   QWORD PTR [rax+0x38]
    0x28735b2: test   al,al
    0x28735b4: je     287373c
    0x28735ba: mov    rax,QWORD PTR [r14]
    0x28735bd: mov    r12,QWORD PTR [rax+0x10]
    0x28735c1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28735c6: mov    rdi,rax
    0x28735c9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x28735ce: mov    r13d,eax
    0x28735d1: mov    rdi,rbp
    0x28735d4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28735d9: mov    QWORD PTR [rsp+0x60],rax
    0x28735de: mov    rdi,QWORD PTR [rbx+0x98]
    0x28735e5: mov    rax,QWORD PTR [rdi]
    0x28735e8: call   QWORD PTR [rax+0x30]
    0x28735eb: mov    QWORD PTR [rsp+0x58],rax
    0x28735f0: mov    rdi,QWORD PTR [rbx+0x98]
    0x28735f7: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x28735fc: mov    DWORD PTR [rsp+0x2c],eax
    0x2873600: mov    rdi,r15
    0x2873603: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2873608: mov    r15,rax
    0x287360b: mov    rdi,QWORD PTR [rbx+0x98]
    0x2873612: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2873617: mov    QWORD PTR [rsp+0x50],rax
    0x287361c: lea    rbp,[rsp+0x30]
    0x2873621: xor    edx,edx
    0x2873623: mov    rdi,rbp
    0x2873626: mov    rsi,rbx
    0x2873629: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x287362e: mov    rdi,rbp
    0x2873631: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2873636: mov    rbp,rax
    0x2873639: lea    rdi,[rsp+0x20]
    0x287363e: mov    edx,0x1
    0x2873643: mov    rsi,rbx
    0x2873646: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x287364b: lea    rdi,[rsp+0x20]
    0x2873650: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2873655: mov    QWORD PTR [rsp+0x48],rax
    0x287365a: mov    QWORD PTR [rsp+0x38],rbp
    0x287365f: mov    QWORD PTR [rsp+0x40],r15
    0x2873664: lea    rdi,[rsp+0x18]
    0x2873669: mov    edx,0x2
    0x287366e: mov    rsi,rbx
    0x2873671: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x2873676: mov    ebp,r13d
    0x2873679: lea    rdi,[rsp+0x18]
    0x287367e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2873683: mov    r15,rax
    0x2873686: mov    r13,r12
    0x2873689: lea    rdi,[rsp+0x10]
    0x287368e: mov    edx,0x3
    0x2873693: mov    rsi,rbx
    0x2873696: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x287369b: lea    rdi,[rsp+0x10]
    0x28736a0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28736a5: mov    r12,rax
    0x28736a8: lea    rdi,[rsp+0x8]
    0x28736ad: mov    edx,0x4
    0x28736b2: mov    rsi,rbx
    0x28736b5: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x28736ba: lea    rdi,[rsp+0x8]
    0x28736bf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28736c4: mov    rbx,rax
    0x28736c7: sub    rsp,0x8
    0x28736cb: lea    rsi,[rip+0x6ae48b]        # 2f21b5d <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x2ed>
    0x28736d2: mov    eax,0x0
    0x28736d7: mov    rdi,r14
    0x28736da: mov    edx,ebp
    0x28736dc: mov    rcx,QWORD PTR [rsp+0x68]
    0x28736e1: mov    r8,QWORD PTR [rsp+0x60]
    0x28736e6: mov    r9d,DWORD PTR [rsp+0x34]
    0x28736eb: push   rbx
    0x28736ec: push   r12
    0x28736ee: push   r15
    0x28736f0: push   QWORD PTR [rsp+0x68]
    0x28736f4: push   QWORD PTR [rsp+0x60]
    0x28736f8: push   QWORD PTR [rsp+0x80]
    0x28736ff: push   QWORD PTR [rsp+0x78]
    0x2873703: call   r13
    0x2873706: add    rsp,0x40
    0x287370a: lea    rdi,[rsp+0x8]
    0x287370f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873714: lea    rdi,[rsp+0x10]
    0x2873719: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287371e: lea    rdi,[rsp+0x18]
    0x2873723: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873728: lea    rdi,[rsp+0x20]
    0x287372d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873732: lea    rdi,[rsp+0x30]
    0x2873737: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287373c: add    rsp,0x68
    0x2873740: pop    rbx
    0x2873741: pop    r12
    0x2873743: pop    r13
    0x2873745: pop    r14
    0x2873747: pop    r15
    0x2873749: pop    rbp
    0x287374a: ret
    0x287374b: mov    rbx,rax
    0x287374e: jmp    2873780
    0x2873750: mov    rbx,rax
    0x2873753: jmp    2873780
    0x2873755: mov    rbx,rax
    0x2873758: jmp    287378a
    0x287375a: mov    rbx,rax
    0x287375d: jmp    287378a
    0x287375f: mov    rbx,rax
    0x2873762: jmp    2873794
    0x2873764: mov    rbx,rax
    0x2873767: jmp    2873794
    0x2873769: mov    rbx,rax
    0x287376c: jmp    287379e
    0x287376e: mov    rbx,rax
    0x2873771: jmp    287379e
    0x2873773: mov    rbx,rax
    0x2873776: lea    rdi,[rsp+0x8]
    0x287377b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873780: lea    rdi,[rsp+0x10]
    0x2873785: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287378a: lea    rdi,[rsp+0x18]
    0x287378f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873794: lea    rdi,[rsp+0x20]
    0x2873799: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287379e: lea    rdi,[rsp+0x30]
    0x28737a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x28737a8: mov    rdi,rbx
    0x28737ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2873560);
}

// XP2 pending 0x28777d0
GameCore::FixedPoint CulturalIdentity::GetAccumulatedIdentityPercent(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x28777d0: push   rbp
    0x28777d1: push   r15
    0x28777d3: push   r14
    0x28777d5: push   r13
    0x28777d7: push   r12
    0x28777d9: push   rbx
    0x28777da: sub    rsp,0x38
    0x28777de: mov    r15d,edx
    0x28777e1: mov    rbp,rsi
    0x28777e4: mov    QWORD PTR [rsp+0x20],rdi
    0x28777e9: lea    rdi,[rsp+0x10]
    0x28777ee: xor    esi,esi
    0x28777f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28777f5: lea    rdi,[rsp+0x8]
    0x28777fa: xor    esi,esi
    0x28777fc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2877801: add    rbp,0xe0
    0x2877808: mov    rdi,rbp
    0x287780b: call   1f0ee70 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::begin() const@plt>
    0x2877810: mov    rbx,rax
    0x2877813: mov    rdi,rbp
    0x2877816: call   1f00140 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::end() const@plt>
    0x287781b: mov    rbp,rax
    0x287781e: cmp    rbx,rbp
    0x2877821: je     287786e
    0x2877823: add    rbx,0x4
    0x2877827: lea    r12,[rsp+0x10]
    0x287782c: lea    r13,[rsp+0x8]
    0x2877831: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2877840: lea    r14,[rbx-0x4]
    0x2877844: cmp    DWORD PTR [rbx-0x4],r15d
    0x2877848: jne    2877855
    0x287784a: mov    rdi,r12
    0x287784d: mov    rsi,rbx
    0x2877850: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2877855: lea    rsi,[r14+0x4]
    0x2877859: mov    rdi,r13
    0x287785c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2877861: add    rbx,0xc
    0x2877865: add    r14,0xc
    0x2877869: cmp    r14,rbp
    0x287786c: jne    2877840
    0x287786e: xor    esi,esi
    0x2877870: mov    rbp,QWORD PTR [rsp+0x20]
    0x2877875: mov    rdi,rbp
    0x2877878: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x287787d: lea    rbx,[rsp+0x18]
    0x2877882: xor    esi,esi
    0x2877884: mov    rdi,rbx
    0x2877887: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x287788c: lea    rdi,[rsp+0x8]
    0x2877891: mov    rsi,rbx
    0x2877894: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2877899: test   al,al
    0x287789b: je     28778e4
    0x287789d: lea    r15,[rsp+0x30]
    0x28778a2: lea    rsi,[rsp+0x10]
    0x28778a7: lea    rdx,[rsp+0x8]
    0x28778ac: mov    rdi,r15
    0x28778af: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x28778b4: lea    r14,[rsp+0x28]
    0x28778b9: mov    esi,0x64
    0x28778be: mov    rdi,r14
    0x28778c1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28778c6: lea    rbx,[rsp+0x18]
    0x28778cb: mov    rdi,rbx
    0x28778ce: mov    rsi,r15
    0x28778d1: mov    rdx,r14
    0x28778d4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x28778d9: mov    rdi,rbp
    0x28778dc: mov    rsi,rbx
    0x28778df: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28778e4: mov    rax,rbp
    0x28778e7: add    rsp,0x38
    0x28778eb: pop    rbx
    0x28778ec: pop    r12
    0x28778ee: pop    r13
    0x28778f0: pop    r14
    0x28778f2: pop    r15
    0x28778f4: pop    rbp
    0x28778f5: ret
    */
    xp2::unimplemented(0x28777d0);
}

// XP2 pending 0x2877ee0
String::Basic CulturalIdentity::GetLogIdentity(unsigned int iIndex) {
    /* XP2 assembly
    0x2877ee0: push   rbp
    0x2877ee1: push   r14
    0x2877ee3: push   rbx
    0x2877ee4: mov    ebp,edx
    0x2877ee6: mov    rbx,rsi
    0x2877ee9: mov    r14,rdi
    0x2877eec: lea    rsi,[rip+0x584e5f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2877ef3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2877ef8: add    rbx,0xe0
    0x2877eff: mov    rdi,rbx
    0x2877f02: call   1ed1240 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::size() const@plt>
    0x2877f07: cmp    eax,ebp
    0x2877f09: jbe    2877f37
    0x2877f0b: mov    rdi,rbx
    0x2877f0e: mov    esi,ebp
    0x2877f10: call   1e960a0 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2877f15: mov    ebx,DWORD PTR [rax]
    0x2877f17: lea    rdi,[rax+0x4]
    0x2877f1b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2877f20: mov    ecx,eax
    0x2877f22: lea    rsi,[rip+0x6a9c5f]        # 2f21b88 <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x318>
    0x2877f29: xor    eax,eax
    0x2877f2b: mov    rdi,r14
    0x2877f2e: mov    edx,ebx
    0x2877f30: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2877f35: jmp    2877f46
    0x2877f37: lea    rsi,[rip+0x61e820]        # 2e9675e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102e>
    0x2877f3e: mov    rdi,r14
    0x2877f41: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2877f46: mov    rax,r14
    0x2877f49: pop    rbx
    0x2877f4a: pop    r14
    0x2877f4c: pop    rbp
    0x2877f4d: ret
    0x2877f4e: jmp    2877f50
    0x2877f50: mov    rbx,rax
    0x2877f53: mov    rdi,r14
    0x2877f56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2877f5b: mov    rdi,rbx
    0x2877f5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2877ee0);
}

// XP2 pending 0x2877f70
xp2::Type<"AutoVariableString"> CulturalIdentity::toString() const {
    /* XP2 assembly
    0x2877f70: push   rbx
    0x2877f71: mov    rbx,rdi
    0x2877f74: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2877f79: mov    rax,rbx
    0x2877f7c: pop    rbx
    0x2877f7d: ret
    */
    xp2::unimplemented(0x2877f70);
}

} // namespace xp2::GameCore::City
