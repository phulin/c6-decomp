#include "xp2/GameEffects/functions.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23289e0
GameEffects::ObjectPool * GetObjectPool() {
    /* XP2 assembly
    0x23289e0: lea    rax,[rip+0x18d8af1]        # 3c014d8 <s_ObjectPool>
    0x23289e7: ret
    */
    xp2::unimplemented(0x23289e0);
}

// XP2 pending 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) {
    /* XP2 assembly
    0x23292e0: cmp    edi,0x3
    0x23292e3: ja     23292f4
    0x23292e5: movsxd rax,edi
    0x23292e8: lea    rcx,[rip+0x1746751]        # 3a6fa40 <typeinfo for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18>
    0x23292ef: mov    rax,QWORD PTR [rcx+rax*8]
    0x23292f3: ret
    0x23292f4: xor    eax,eax
    0x23292f6: ret
    */
    xp2::unimplemented(0x23292e0);
}

// XP2 pending 0x23ddac0
GameEffects::ModifierObjectReference GetModifierObject(int instanceId) {
    /* XP2 assembly
    0x23ddac0: push   rbx
    0x23ddac1: mov    eax,esi
    0x23ddac3: mov    rbx,rdi
    0x23ddac6: lea    rsi,[rip+0x1823a0b]        # 3c014d8 <s_ObjectPool>
    0x23ddacd: mov    edx,eax
    0x23ddacf: call   1eb8140 <GameEffects::ObjectPool::FindObject(int)@plt>
    0x23ddad4: mov    rax,rbx
    0x23ddad7: pop    rbx
    0x23ddad8: ret
    */
    xp2::unimplemented(0x23ddac0);
}

// XP2 pending 0x241d5b0
void MakeHash(uint64_t & seed, const int & v, unsigned int args, xp2::Specialization<"int, unsigned int">) {
    /* XP2 assembly
    0x241d5b0: push   rbx
    0x241d5b1: sub    rsp,0x10
    0x241d5b5: mov    rbx,rdi
    0x241d5b8: mov    DWORD PTR [rsp+0xc],edx
    0x241d5bc: lea    rdi,[rsp+0x8]
    0x241d5c1: call   1f678e0 <std::MSVC2012::Detail::_Bitwise_hash<int>::operator()(int const&) const@plt>
    0x241d5c6: mov    rcx,QWORD PTR [rbx]
    0x241d5c9: mov    rdx,rcx
    0x241d5cc: shl    rdx,0x6
    0x241d5d0: add    rdx,rax
    0x241d5d3: mov    rax,rcx
    0x241d5d6: shr    rax,0x2
    0x241d5da: add    rax,rdx
    0x241d5dd: mov    edx,0x9e3779b9
    0x241d5e2: add    rdx,rax
    0x241d5e5: xor    rdx,rcx
    0x241d5e8: mov    QWORD PTR [rbx],rdx
    0x241d5eb: lea    rsi,[rsp+0xc]
    0x241d5f0: mov    rdi,rbx
    0x241d5f3: call   1edf2a0 <void GameEffects::MakeHash<unsigned int>(unsigned long&, unsigned int const&)@plt>
    0x241d5f8: add    rsp,0x10
    0x241d5fc: pop    rbx
    0x241d5fd: ret
    */
    xp2::unimplemented(0x241d5b0);
}

// XP2 pending 0x242e740
bool Index_LessThan(const GameCore::Map::Plot::Instance * a, const GameCore::Map::Plot::Instance * b, xp2::Specialization<"GameCore::Map::Plot::Instance">) {
    /* XP2 assembly
    0x242e740: push   rbp
    0x242e741: push   rbx
    0x242e742: push   rax
    0x242e743: mov    rbx,rsi
    0x242e746: test   rdi,rdi
    0x242e749: je     242e766
    0x242e74b: test   rbx,rbx
    0x242e74e: je     242e766
    0x242e750: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x242e755: mov    ebp,eax
    0x242e757: mov    rdi,rbx
    0x242e75a: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x242e75f: cmp    ebp,eax
    0x242e761: setl   al
    0x242e764: jmp    242e774
    0x242e766: test   rbx,rbx
    0x242e769: setne  cl
    0x242e76c: test   rdi,rdi
    0x242e76f: sete   al
    0x242e772: and    al,cl
    0x242e774: add    rsp,0x8
    0x242e778: pop    rbx
    0x242e779: pop    rbp
    0x242e77a: ret
    */
    xp2::unimplemented(0x242e740);
}

// XP2 pending 0x242e780
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > &)"> method, xp2::Type<"std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > (*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes, const std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > &, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > ">) {
    /* XP2 assembly
    0x242e780: push   rbx
    0x242e781: sub    rsp,0x50
    0x242e785: mov    rbx,rdi
    0x242e788: mov    QWORD PTR [rsp+0x28],rsi
    0x242e78d: mov    QWORD PTR [rsp+0x30],rdx
    0x242e792: mov    QWORD PTR [rsp+0x38],rcx
    0x242e797: mov    QWORD PTR [rsp+0x40],r9
    0x242e79c: mov    QWORD PTR [rsp+0x48],r8
    0x242e7a1: mov    rax,QWORD PTR [rsp+0x48]
    0x242e7a6: mov    QWORD PTR [rsp+0x20],rax
    0x242e7ab: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242e7b0: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242e7b5: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242e7ba: movups XMMWORD PTR [rsp],xmm0
    0x242e7be: call   1ed4610 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > const&, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > >(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > const&), std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > (*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), char const*)::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > const&, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > >(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > const&), std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > (*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), char const*)::{lambda(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)#1})@plt>
    0x242e7c3: mov    rax,rbx
    0x242e7c6: add    rsp,0x50
    0x242e7ca: pop    rbx
    0x242e7cb: ret
    */
    xp2::unimplemented(0x242e780);
}

// XP2 pending 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    /* XP2 assembly
    0x242e7d0: mov    DWORD PTR [rsp-0x10],edx
    0x242e7d4: shl    rsi,0x20
    0x242e7d8: mov    eax,edi
    0x242e7da: or     rax,rsi
    0x242e7dd: mov    QWORD PTR [rsp-0xc],rax
    0x242e7e2: mov    rax,QWORD PTR [rsp-0x10]
    0x242e7e7: mov    edx,DWORD PTR [rsp-0x8]
    0x242e7eb: ret
    */
    xp2::unimplemented(0x242e7d0);
}

// XP2 pending 0x242e9d0
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameEffects::ImprovementReference &)"> method, xp2::Type<"GameEffects::ImprovementReference (*)(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &, const GameEffects::ImprovementReference &, GameEffects::ImprovementReference">) {
    /* XP2 assembly
    0x242e9d0: push   rbx
    0x242e9d1: sub    rsp,0x50
    0x242e9d5: mov    rbx,rdi
    0x242e9d8: mov    QWORD PTR [rsp+0x28],rsi
    0x242e9dd: mov    QWORD PTR [rsp+0x30],rdx
    0x242e9e2: mov    QWORD PTR [rsp+0x38],rcx
    0x242e9e7: mov    QWORD PTR [rsp+0x40],r9
    0x242e9ec: mov    QWORD PTR [rsp+0x48],r8
    0x242e9f1: mov    rax,QWORD PTR [rsp+0x48]
    0x242e9f6: mov    QWORD PTR [rsp+0x20],rax
    0x242e9fb: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242ea00: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242ea05: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242ea0a: movups XMMWORD PTR [rsp],xmm0
    0x242ea0e: call   1e1f360 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&, GameEffects::ImprovementReference const&, GameEffects::ImprovementReference>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameEffects::ImprovementReference const&), GameEffects::ImprovementReference (*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&), char const*)::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&, GameEffects::ImprovementReference const&, GameEffects::ImprovementReference>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameEffects::ImprovementReference const&), GameEffects::ImprovementReference (*)(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&), char const*)::{lambda(GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)#1})@plt>
    0x242ea13: mov    rax,rbx
    0x242ea16: add    rsp,0x50
    0x242ea1a: pop    rbx
    0x242ea1b: ret
    */
    xp2::unimplemented(0x242e9d0);
}

// XP2 pending 0x242eab0
xp2::Type<"std::__1::function<void (GameCore::City::Instance *)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::City::Instance *const &)"> method, xp2::Type<"GameCore::City::Instance *(*)(GameCore::City::Instance *)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::City::Instance *, GameCore::City::Instance *const &, GameCore::City::Instance *">) {
    /* XP2 assembly
    0x242eab0: push   rbx
    0x242eab1: sub    rsp,0x50
    0x242eab5: mov    rbx,rdi
    0x242eab8: mov    QWORD PTR [rsp+0x28],rsi
    0x242eabd: mov    QWORD PTR [rsp+0x30],rdx
    0x242eac2: mov    QWORD PTR [rsp+0x38],rcx
    0x242eac7: mov    QWORD PTR [rsp+0x40],r9
    0x242eacc: mov    QWORD PTR [rsp+0x48],r8
    0x242ead1: mov    rax,QWORD PTR [rsp+0x48]
    0x242ead6: mov    QWORD PTR [rsp+0x20],rax
    0x242eadb: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242eae0: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242eae5: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242eaea: movups XMMWORD PTR [rsp],xmm0
    0x242eaee: call   1ee27f0 <std::__1::function<void (GameCore::City::Instance*)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance*, GameCore::City::Instance* const&, GameCore::City::Instance*>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance* const&), GameCore::City::Instance* (*)(GameCore::City::Instance*), char const*)::{lambda(GameCore::City::Instance*)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::City::Instance*, GameCore::City::Instance* const&, GameCore::City::Instance*>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::City::Instance* const&), GameCore::City::Instance* (*)(GameCore::City::Instance*), char const*)::{lambda(GameCore::City::Instance*)#1})@plt>
    0x242eaf3: mov    rax,rbx
    0x242eaf6: add    rsp,0x50
    0x242eafa: pop    rbx
    0x242eafb: ret
    */
    xp2::unimplemented(0x242eab0);
}

// XP2 pending 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * c) {
    /* XP2 assembly
    0x242eb00: mov    rax,rdi
    0x242eb03: ret
    */
    xp2::unimplemented(0x242eb00);
}

// XP2 pending 0x242ebc0
xp2::Type<"std::__1::function<void (GameCore::District::Instance *)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::District::Instance *const &)"> method, xp2::Type<"GameCore::District::Instance *(*)(GameCore::District::Instance *)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::District::Instance *, GameCore::District::Instance *const &, GameCore::District::Instance *">) {
    /* XP2 assembly
    0x242ebc0: push   rbx
    0x242ebc1: sub    rsp,0x50
    0x242ebc5: mov    rbx,rdi
    0x242ebc8: mov    QWORD PTR [rsp+0x28],rsi
    0x242ebcd: mov    QWORD PTR [rsp+0x30],rdx
    0x242ebd2: mov    QWORD PTR [rsp+0x38],rcx
    0x242ebd7: mov    QWORD PTR [rsp+0x40],r9
    0x242ebdc: mov    QWORD PTR [rsp+0x48],r8
    0x242ebe1: mov    rax,QWORD PTR [rsp+0x48]
    0x242ebe6: mov    QWORD PTR [rsp+0x20],rax
    0x242ebeb: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242ebf0: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242ebf5: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242ebfa: movups XMMWORD PTR [rsp],xmm0
    0x242ebfe: call   1e02e50 <std::__1::function<void (GameCore::District::Instance*)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::District::Instance*, GameCore::District::Instance* const&, GameCore::District::Instance*>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::District::Instance* const&), GameCore::District::Instance* (*)(GameCore::District::Instance*), char const*)::{lambda(GameCore::District::Instance*)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::District::Instance*, GameCore::District::Instance* const&, GameCore::District::Instance*>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameCore::District::Instance* const&), GameCore::District::Instance* (*)(GameCore::District::Instance*), char const*)::{lambda(GameCore::District::Instance*)#1})@plt>
    0x242ec03: mov    rax,rbx
    0x242ec06: add    rsp,0x50
    0x242ec0a: pop    rbx
    0x242ec0b: ret
    */
    xp2::unimplemented(0x242ebc0);
}

// XP2 pending 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * d) {
    /* XP2 assembly
    0x242ec10: mov    rax,rdi
    0x242ec13: ret
    */
    xp2::unimplemented(0x242ec10);
}

// XP2 pending 0x242f2e0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameEffects::UnitGoodyHutReference &)"> method, xp2::Type<"GameEffects::UnitGoodyHutReference (*)(GameCore::Unit::Instance *, GameCore::GoodyHutTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Unit::Instance *, GameCore::GoodyHutTypes, const GameEffects::UnitGoodyHutReference &, GameEffects::UnitGoodyHutReference">) {
    /* XP2 assembly
    0x242f2e0: push   rbx
    0x242f2e1: sub    rsp,0x50
    0x242f2e5: mov    rbx,rdi
    0x242f2e8: mov    QWORD PTR [rsp+0x28],rsi
    0x242f2ed: mov    QWORD PTR [rsp+0x30],rdx
    0x242f2f2: mov    QWORD PTR [rsp+0x38],rcx
    0x242f2f7: mov    QWORD PTR [rsp+0x40],r9
    0x242f2fc: mov    QWORD PTR [rsp+0x48],r8
    0x242f301: mov    rax,QWORD PTR [rsp+0x48]
    0x242f306: mov    QWORD PTR [rsp+0x20],rax
    0x242f30b: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242f310: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242f315: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242f31a: movups XMMWORD PTR [rsp],xmm0
    0x242f31e: call   1f03dc0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance*, GameCore::GoodyHutTypes, GameEffects::UnitGoodyHutReference const&, GameEffects::UnitGoodyHutReference>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameEffects::UnitGoodyHutReference const&), GameEffects::UnitGoodyHutReference (*)(GameCore::Unit::Instance*, GameCore::GoodyHutTypes), char const*)::{lambda(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Unit::Instance*, GameCore::GoodyHutTypes, GameEffects::UnitGoodyHutReference const&, GameEffects::UnitGoodyHutReference>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameEffects::UnitGoodyHutReference const&), GameEffects::UnitGoodyHutReference (*)(GameCore::Unit::Instance*, GameCore::GoodyHutTypes), char const*)::{lambda(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)#1})@plt>
    0x242f323: mov    rax,rbx
    0x242f326: add    rsp,0x50
    0x242f32a: pop    rbx
    0x242f32b: ret
    */
    xp2::unimplemented(0x242f2e0);
}

// XP2 pending 0x242f3c0
xp2::Type<"std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameEffects::PlotGoodyHutReference &)"> method, xp2::Type<"GameEffects::PlotGoodyHutReference (*)(const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes, const GameEffects::PlotGoodyHutReference &, GameEffects::PlotGoodyHutReference">) {
    /* XP2 assembly
    0x242f3c0: push   rbx
    0x242f3c1: sub    rsp,0x50
    0x242f3c5: mov    rbx,rdi
    0x242f3c8: mov    QWORD PTR [rsp+0x28],rsi
    0x242f3cd: mov    QWORD PTR [rsp+0x30],rdx
    0x242f3d2: mov    QWORD PTR [rsp+0x38],rcx
    0x242f3d7: mov    QWORD PTR [rsp+0x40],r9
    0x242f3dc: mov    QWORD PTR [rsp+0x48],r8
    0x242f3e1: mov    rax,QWORD PTR [rsp+0x48]
    0x242f3e6: mov    QWORD PTR [rsp+0x20],rax
    0x242f3eb: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242f3f0: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242f3f5: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242f3fa: movups XMMWORD PTR [rsp],xmm0
    0x242f3fe: call   1ec70c0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes, GameEffects::PlotGoodyHutReference const&, GameEffects::PlotGoodyHutReference>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameEffects::PlotGoodyHutReference const&), GameEffects::PlotGoodyHutReference (*)(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), char const*)::{lambda(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes, GameEffects::PlotGoodyHutReference const&, GameEffects::PlotGoodyHutReference>(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(GameEffects::PlotGoodyHutReference const&), GameEffects::PlotGoodyHutReference (*)(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), char const*)::{lambda(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)#1})@plt>
    0x242f403: mov    rax,rbx
    0x242f406: add    rsp,0x50
    0x242f40a: pop    rbx
    0x242f40b: ret
    */
    xp2::unimplemented(0x242f3c0);
}

// XP2 pending 0x242f560
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> &)"> method, xp2::Type<"std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> (*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes, const std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> &, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> ">) {
    /* XP2 assembly
    0x242f560: push   rbx
    0x242f561: sub    rsp,0x50
    0x242f565: mov    rbx,rdi
    0x242f568: mov    QWORD PTR [rsp+0x28],rsi
    0x242f56d: mov    QWORD PTR [rsp+0x30],rdx
    0x242f572: mov    QWORD PTR [rsp+0x38],rcx
    0x242f577: mov    QWORD PTR [rsp+0x40],r9
    0x242f57c: mov    QWORD PTR [rsp+0x48],r8
    0x242f581: mov    rax,QWORD PTR [rsp+0x48]
    0x242f586: mov    QWORD PTR [rsp+0x20],rax
    0x242f58b: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x242f590: movups xmm1,XMMWORD PTR [rsp+0x38]
    0x242f595: movups XMMWORD PTR [rsp+0x10],xmm1
    0x242f59a: movups XMMWORD PTR [rsp],xmm0
    0x242f59e: call   1f72e90 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::function<GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> const&, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> >(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> const&), std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> (*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), char const*)::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)#1}, void>(GameEffects::Slot<GameEffects::GameEventHandler, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> const&, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> >(GameEffects::GameEventHandler*, void (GameEffects::GameEventHandler::*)(std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> const&), std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> (*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), char const*)::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)#1})@plt>
    0x242f5a3: mov    rax,rbx
    0x242f5a6: add    rsp,0x50
    0x242f5aa: pop    rbx
    0x242f5ab: ret
    */
    xp2::unimplemented(0x242f560);
}

// XP2 pending 0x244c010
void MakeHash(uint64_t & seed, const unsigned int & v, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x244c010: push   rbx
    0x244c011: sub    rsp,0x10
    0x244c015: mov    rbx,rdi
    0x244c018: lea    rdi,[rsp+0x8]
    0x244c01d: call   1e509b0 <std::MSVC2012::Detail::_Bitwise_hash<unsigned int>::operator()(unsigned int const&) const@plt>
    0x244c022: mov    rcx,QWORD PTR [rbx]
    0x244c025: mov    rdx,rcx
    0x244c028: shl    rdx,0x6
    0x244c02c: add    rdx,rax
    0x244c02f: mov    rax,rcx
    0x244c032: shr    rax,0x2
    0x244c036: add    rax,rdx
    0x244c039: mov    edx,0x9e3779b9
    0x244c03e: add    rdx,rax
    0x244c041: xor    rdx,rcx
    0x244c044: mov    QWORD PTR [rbx],rdx
    0x244c047: mov    rdi,rbx
    0x244c04a: call   1f1ff90 <GameEffects::MakeHash(unsigned long&)@plt>
    0x244c04f: add    rsp,0x10
    0x244c053: pop    rbx
    0x244c054: ret
    */
    xp2::unimplemented(0x244c010);
}

} // namespace xp2::GameEffects
