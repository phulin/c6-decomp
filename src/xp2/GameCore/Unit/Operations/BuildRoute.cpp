#include "xp2/GameCore/Unit/Operations/BuildRoute.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d98c90
void BuildRoute::Register() {
    /* XP2 assembly
    0x2d98c90: push   r14
    0x2d98c92: push   rbx
    0x2d98c93: push   rax
    0x2d98c94: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d98c99: mov    rbx,rax
    0x2d98c9c: mov    rax,QWORD PTR [rbx]
    0x2d98c9f: mov    r14,QWORD PTR [rax+0xb8]
    0x2d98ca6: call   1fb02a0 <GameCore::Unit::Operations::BuildRoute::Create()@plt>
    0x2d98cab: mov    rdi,rbx
    0x2d98cae: mov    rsi,rax
    0x2d98cb1: mov    rax,r14
    0x2d98cb4: add    rsp,0x8
    0x2d98cb8: pop    rbx
    0x2d98cb9: pop    r14
    0x2d98cbb: jmp    rax
    */
    xp2::unimplemented(0x2d98c90);
}

// XP2 pending 0x2d98cc0
GameCore::Unit::Operations::BuildRoute * BuildRoute::Create() {
    /* XP2 assembly
    0x2d98cc0: push   rbx
    0x2d98cc1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d98cc6: lea    rdx,[rip+0x1fc61d]        # 2f952ea <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildImprovement::ClassParameters>+0x5a>
    0x2d98ccd: mov    edi,0x10
    0x2d98cd2: mov    ecx,0x1e
    0x2d98cd7: mov    r8d,0x33
    0x2d98cdd: xor    r9d,r9d
    0x2d98ce0: mov    esi,eax
    0x2d98ce2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d98ce7: mov    rbx,rax
    0x2d98cea: mov    rdi,rbx
    0x2d98ced: call   1e4c8c0 <GameCore::Unit::Operations::BuildRoute::BuildRoute()@plt>
    0x2d98cf2: mov    rax,rbx
    0x2d98cf5: pop    rbx
    0x2d98cf6: ret
    */
    xp2::unimplemented(0x2d98cc0);
}

// XP2 pending 0x2d98d00
GameCore::UnitOperationTypes BuildRoute::GetOperationType() {
    /* XP2 assembly
    0x2d98d00: push   r14
    0x2d98d02: push   rbx
    0x2d98d03: push   rax
    0x2d98d04: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d98d09: mov    rbx,rax
    0x2d98d0c: mov    rax,QWORD PTR [rbx]
    0x2d98d0f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d98d16: call   1e99530 <GameCore::Unit::Operations::BuildRoute::GetOperationHash()@plt>
    0x2d98d1b: mov    rdi,rbx
    0x2d98d1e: mov    esi,eax
    0x2d98d20: mov    rax,r14
    0x2d98d23: add    rsp,0x8
    0x2d98d27: pop    rbx
    0x2d98d28: pop    r14
    0x2d98d2a: jmp    rax
    */
    xp2::unimplemented(0x2d98d00);
}

// XP2 pending 0x2d98e40
BuildRoute::BuildRoute() {
    /* XP2 assembly
    0x2d98e40: push   rbx
    0x2d98e41: mov    rbx,rdi
    0x2d98e44: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2d98e49: mov    rax,QWORD PTR [rip+0xd72f00]        # 3b0bd50 <vtable for GameCore::Unit::Operations::BuildRoute+0xdab0>
    0x2d98e50: add    rax,0x10
    0x2d98e54: mov    QWORD PTR [rbx],rax
    0x2d98e57: call   1e99530 <GameCore::Unit::Operations::BuildRoute::GetOperationHash()@plt>
    0x2d98e5c: mov    DWORD PTR [rbx+0xc],eax
    0x2d98e5f: pop    rbx
    0x2d98e60: ret
    */
    xp2::unimplemented(0x2d98e40);
}

// XP2 pending 0x2d98e70
bool BuildRoute::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d98e70: push   rbp
    0x2d98e71: push   r15
    0x2d98e73: push   r14
    0x2d98e75: push   r13
    0x2d98e77: push   r12
    0x2d98e79: push   rbx
    0x2d98e7a: push   rax
    0x2d98e7b: mov    r15d,r8d
    0x2d98e7e: mov    rbp,rcx
    0x2d98e81: mov    r12,rsi
    0x2d98e84: test   r12,r12
    0x2d98e87: je     2d98fa3
    0x2d98e8d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d98e92: mov    rbx,rax
    0x2d98e95: test   rbx,rbx
    0x2d98e98: je     2d98fa3
    0x2d98e9e: mov    rdi,r12
    0x2d98ea1: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d98ea6: mov    rdi,rax
    0x2d98ea9: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d98eae: test   al,al
    0x2d98eb0: je     2d98fa3
    0x2d98eb6: mov    rdi,rbx
    0x2d98eb9: call   1e31ae0 <GameCore::Map::Instance::GetRouteBuilder() const@plt>
    0x2d98ebe: mov    r14,rax
    0x2d98ec1: mov    rdi,r12
    0x2d98ec4: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d98ec9: mov    rbx,rax
    0x2d98ecc: mov    rdi,r12
    0x2d98ecf: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d98ed4: mov    ecx,0xffffffff
    0x2d98ed9: mov    rdi,r14
    0x2d98edc: mov    rsi,rbx
    0x2d98edf: mov    edx,eax
    0x2d98ee1: call   1ed5390 <GameCore::Map::Route::Builder::GetBestRouteToBuild(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x2d98ee6: mov    ebx,eax
    0x2d98ee8: test   r15b,r15b
    0x2d98eeb: je     2d98f7d
    0x2d98ef1: mov    DWORD PTR [rsp+0x4],ebx
    0x2d98ef5: call   1f0a9e0 <GameCore::Definitions::GetRoute_ValidBuildUnitDefinitions()@plt>
    0x2d98efa: mov    rbx,rax
    0x2d98efd: mov    rdi,rbx
    0x2d98f00: call   1e82050 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::begin() const@plt>
    0x2d98f05: mov    rbp,rax
    0x2d98f08: mov    rdi,rbx
    0x2d98f0b: call   1f8df20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::end() const@plt>
    0x2d98f10: mov    r13,rax
    0x2d98f13: cmp    rbp,r13
    0x2d98f16: je     2d98fa3
    0x2d98f1c: mov    DWORD PTR [rsp],r15d
    0x2d98f20: mov    rbx,QWORD PTR [rbp+0x0]
    0x2d98f24: mov    rdi,rbx
    0x2d98f27: call   1f81740 <GameCore::Definition::Route_ValidBuildUnit::GetUnitReference() const@plt>
    0x2d98f2c: mov    r15,rax
    0x2d98f2f: mov    rdi,rbx
    0x2d98f32: call   1f21770 <GameCore::Definition::Route_ValidBuildUnit::GetRouteReference() const@plt>
    0x2d98f37: mov    r14,rax
    0x2d98f3a: test   r15,r15
    0x2d98f3d: je     2d98f72
    0x2d98f3f: test   r14,r14
    0x2d98f42: je     2d98f72
    0x2d98f44: mov    rdi,r15
    0x2d98f47: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2d98f4c: mov    r15d,eax
    0x2d98f4f: mov    rdi,r14
    0x2d98f52: call   1eb1d70 <GameCore::Definition::Route::GetCollectionIndex() const@plt>
    0x2d98f57: mov    ebx,eax
    0x2d98f59: mov    rdi,r12
    0x2d98f5c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d98f61: cmp    ebx,DWORD PTR [rsp+0x4]
    0x2d98f65: sete   cl
    0x2d98f68: cmp    r15d,eax
    0x2d98f6b: jne    2d98f72
    0x2d98f6d: or     cl,BYTE PTR [rsp]
    0x2d98f70: jne    2d98fb4
    0x2d98f72: add    rbp,0x8
    0x2d98f76: cmp    r13,rbp
    0x2d98f79: jne    2d98f20
    0x2d98f7b: jmp    2d98fa3
    0x2d98f7d: cmp    ebx,0xffffffff
    0x2d98f80: je     2d98fa3
    0x2d98f82: mov    rdi,rbp
    0x2d98f85: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x2d98f8a: cmp    ebx,eax
    0x2d98f8c: je     2d98fa3
    0x2d98f8e: mov    rdi,r14
    0x2d98f91: mov    rsi,rbp
    0x2d98f94: mov    edx,ebx
    0x2d98f96: call   1e56ce0 <GameCore::Map::Route::Builder::CanHaveRoute(GameCore::Map::Plot::Instance const*, GameCore::RouteTypes) const@plt>
    0x2d98f9b: test   al,al
    0x2d98f9d: jne    2d98ef1
    0x2d98fa3: xor    eax,eax
    0x2d98fa5: add    rsp,0x8
    0x2d98fa9: pop    rbx
    0x2d98faa: pop    r12
    0x2d98fac: pop    r13
    0x2d98fae: pop    r14
    0x2d98fb0: pop    r15
    0x2d98fb2: pop    rbp
    0x2d98fb3: ret
    0x2d98fb4: mov    al,0x1
    0x2d98fb6: jmp    2d98fa5
    */
    xp2::unimplemented(0x2d98e70);
}

// XP2 pending 0x2d98fc0
void BuildRoute::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2d98fc0: push   rbp
    0x2d98fc1: push   r15
    0x2d98fc3: push   r14
    0x2d98fc5: push   r13
    0x2d98fc7: push   r12
    0x2d98fc9: push   rbx
    0x2d98fca: sub    rsp,0x38
    0x2d98fce: mov    r14,rcx
    0x2d98fd1: mov    r13,rsi
    0x2d98fd4: mov    r12,rdi
    0x2d98fd7: mov    rdi,r13
    0x2d98fda: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d98fdf: mov    edi,eax
    0x2d98fe1: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2d98fe6: test   al,al
    0x2d98fe8: je     2d99019
    0x2d98fea: lea    rdi,[rsp+0x30]
    0x2d98fef: mov    esi,0xb6b48d9c
    0x2d98ff4: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d98ff9: mov    rdi,r13
    0x2d98ffc: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d99001: mov    ebp,eax
    0x2d99003: mov    rdi,r13
    0x2d99006: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d9900b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d99010: mov    esi,ebp
    0x2d99012: mov    edx,eax
    0x2d99014: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2d99019: mov    rdi,r13
    0x2d9901c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d99021: mov    edi,eax
    0x2d99023: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d99028: mov    QWORD PTR [rsp+0x10],rax
    0x2d9902d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d99032: mov    rdi,rax
    0x2d99035: call   1e31ae0 <GameCore::Map::Instance::GetRouteBuilder() const@plt>
    0x2d9903a: mov    rbp,rax
    0x2d9903d: mov    rdi,r13
    0x2d99040: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d99045: mov    rbx,rax
    0x2d99048: mov    rdi,r13
    0x2d9904b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d99050: mov    ecx,0xffffffff
    0x2d99055: mov    rdi,rbp
    0x2d99058: mov    rsi,rbx
    0x2d9905b: mov    edx,eax
    0x2d9905d: call   1ed5390 <GameCore::Map::Route::Builder::GetBestRouteToBuild(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x2d99062: mov    ebp,eax
    0x2d99064: cmp    ebp,0xffffffff
    0x2d99067: je     2d991ad
    0x2d9906d: mov    QWORD PTR [rsp],r14
    0x2d99071: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d99076: mov    rdi,rax
    0x2d99079: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2d9907e: mov    rbx,rax
    0x2d99081: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d99086: mov    r15,rax
    0x2d99089: mov    rax,QWORD PTR [r15]
    0x2d9908c: mov    r14,QWORD PTR [rax+0x70]
    0x2d99090: mov    rdi,r13
    0x2d99093: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d99098: mov    rdi,r15
    0x2d9909b: mov    rsi,rax
    0x2d9909e: call   r14
    0x2d990a1: mov    ecx,0xffffffff
    0x2d990a6: mov    rdi,rbx
    0x2d990a9: mov    rsi,rax
    0x2d990ac: mov    edx,ebp
    0x2d990ae: call   1f63620 <GameCore::Map::Route::Builder::SetRouteType(GameCore::Map::Plot::Instance*, GameCore::RouteTypes, GameCore::PlayerTypes)@plt>
    0x2d990b3: mov    rax,QWORD PTR [r12]
    0x2d990b7: mov    rdi,r12
    0x2d990ba: call   QWORD PTR [rax+0x10]
    0x2d990bd: lea    rdi,[rsp+0x28]
    0x2d990c2: mov    esi,0x3d4006f2
    0x2d990c7: mov    edx,eax
    0x2d990c9: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d990ce: lea    rbx,[rsp+0x8]
    0x2d990d3: mov    rdi,rbx
    0x2d990d6: mov    rsi,r13
    0x2d990d9: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d990de: mov    rdi,QWORD PTR [rsp+0x28]
    0x2d990e3: mov    rsi,rbx
    0x2d990e6: mov    edx,ebp
    0x2d990e8: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d990ed: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d990f2: mov    rdi,rax
    0x2d990f5: mov    rsi,r13
    0x2d990f8: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x2d990fd: test   al,al
    0x2d990ff: je     2d99132
    0x2d99101: lea    rdi,[rsp+0x20]
    0x2d99106: mov    esi,0x981a9186
    0x2d9910b: mov    edx,0x5b4aebc1
    0x2d99110: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d99115: lea    rbx,[rsp+0x8]
    0x2d9911a: mov    rdi,rbx
    0x2d9911d: mov    rsi,r13
    0x2d99120: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d99125: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d9912a: mov    rsi,rbx
    0x2d9912d: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d99132: mov    esi,0xffffffff
    0x2d99137: mov    rdi,r13
    0x2d9913a: call   1f2c0f0 <GameCore::Unit::Instance::ChangeBuildCharges(int)@plt>
    0x2d9913f: mov    rdi,r13
    0x2d99142: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2d99147: test   eax,eax
    0x2d99149: jg     2d99157
    0x2d9914b: mov    rdi,r13
    0x2d9914e: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d99153: test   al,al
    0x2d99155: je     2d99161
    0x2d99157: mov    rdi,r13
    0x2d9915a: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2d9915f: jmp    2d991a4
    0x2d99161: lea    rdi,[rsp+0x18]
    0x2d99166: mov    esi,0xc1300ee7
    0x2d9916b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d99170: lea    rbx,[rsp+0x8]
    0x2d99175: mov    rdi,rbx
    0x2d99178: mov    rsi,r13
    0x2d9917b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d99180: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d99185: xor    edx,edx
    0x2d99187: mov    rsi,rbx
    0x2d9918a: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d9918f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d99194: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d99199: mov    rdi,rax
    0x2d9919c: mov    rsi,r13
    0x2d9919f: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2d991a4: mov    r14,QWORD PTR [rsp]
    0x2d991a8: mov    BYTE PTR [r14+0x1],0x1
    0x2d991ad: mov    BYTE PTR [r14],0x1
    0x2d991b1: add    rsp,0x38
    0x2d991b5: pop    rbx
    0x2d991b6: pop    r12
    0x2d991b8: pop    r13
    0x2d991ba: pop    r14
    0x2d991bc: pop    r15
    0x2d991be: pop    rbp
    0x2d991bf: ret
    */
    xp2::unimplemented(0x2d98fc0);
}

// XP2 pending 0x2d99380
BuildRoute::~BuildRoute() {
    /* XP2 assembly
    0x2d99380: push   rbx
    0x2d99381: mov    rbx,rdi
    0x2d99384: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d99389: mov    rdi,rbx
    0x2d9938c: pop    rbx
    0x2d9938d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d99380);
}

// XP2 pending 0x2d98de0
xp2::Type<"AutoVariableString"> BuildRoute::ClassParameters::toString() const {
    /* XP2 assembly
    0x2d98de0: push   rbp
    0x2d98de1: push   r14
    0x2d98de3: push   rbx
    0x2d98de4: mov    r14,rsi
    0x2d98de7: mov    rbx,rdi
    0x2d98dea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d98def: mov    esi,0x80
    0x2d98df4: mov    rdi,rbx
    0x2d98df7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d98dfc: mov    ebp,DWORD PTR [r14+0xc]
    0x2d98e00: mov    edi,ebp
    0x2d98e02: call   1f7b870 <GameCore::Types::GetName(GameCore::RouteTypes)@plt>
    0x2d98e07: mov    rcx,rax
    0x2d98e0a: mov    r8d,DWORD PTR [r14+0x8]
    0x2d98e0e: lea    rsi,[rip+0x1fc53b]        # 2f95350 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildImprovement::ClassParameters>+0xc0>
    0x2d98e15: xor    eax,eax
    0x2d98e17: mov    rdi,rbx
    0x2d98e1a: mov    edx,ebp
    0x2d98e1c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d98e21: mov    rax,rbx
    0x2d98e24: pop    rbx
    0x2d98e25: pop    r14
    0x2d98e27: pop    rbp
    0x2d98e28: ret
    0x2d98e29: mov    rbp,rax
    0x2d98e2c: mov    rdi,rbx
    0x2d98e2f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d98e34: mov    rdi,rbp
    0x2d98e37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d98de0);
}

// XP2 pending 0x2d99360
BuildRoute::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d99360: push   rbx
    0x2d99361: mov    rbx,rdi
    0x2d99364: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d99369: mov    rdi,rbx
    0x2d9936c: pop    rbx
    0x2d9936d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d99360);
}

} // namespace xp2::GameCore::Unit::Operations
