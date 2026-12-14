#include "xp2/GameCore/City/Buildings.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2863730
Buildings::~Buildings() {
    /* XP2 assembly
    0x2863730: push   r14
    0x2863732: push   rbx
    0x2863733: push   rax
    0x2863734: mov    rbx,rdi
    0x2863737: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x286373c: mov    rdi,rax
    0x286373f: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2863744: test   al,al
    0x2863746: je     286375c
    0x2863748: mov    rdi,rbx
    0x286374b: call   1f05e80 <GameCore::ParentPtr<GameCore::City::Instance>::IsNULL() const@plt>
    0x2863750: test   al,al
    0x2863752: jne    286375c
    0x2863754: mov    rdi,rbx
    0x2863757: call   1ec1db0 <GameCore::City::Buildings::RemoveAllBuildings()@plt>
    0x286375c: lea    rdi,[rbx+0x110]
    0x2863763: call   1f4c1a0 <eastl::vector<GameCore::City::BuildingName, eastl::allocator>::~vector()@plt>
    0x2863768: lea    rdi,[rbx+0xf8]
    0x286376f: call   1e70e80 <Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863774: lea    rdi,[rbx+0xe0]
    0x286377b: call   1e0e690 <Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863780: lea    rdi,[rbx+0xc8]
    0x2863787: call   1f5d0c0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286378c: lea    rdi,[rbx+0xb0]
    0x2863793: call   1ec6160 <Types::Vector<GameCore::City::WonderYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863798: lea    rdi,[rbx+0x98]
    0x286379f: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637a4: mov    rdi,rbx
    0x28637a7: sub    rdi,0xffffffffffffff80
    0x28637ab: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637b0: lea    rdi,[rbx+0x68]
    0x28637b4: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637b9: lea    rdi,[rbx+0x50]
    0x28637bd: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637c2: lea    rdi,[rbx+0x38]
    0x28637c6: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637cb: lea    rdi,[rbx+0x20]
    0x28637cf: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637d4: lea    rdi,[rbx+0x8]
    0x28637d8: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637dd: mov    rdi,rbx
    0x28637e0: add    rsp,0x8
    0x28637e4: pop    rbx
    0x28637e5: pop    r14
    0x28637e7: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x28637ec: mov    r14,rax
    0x28637ef: lea    rdi,[rbx+0x110]
    0x28637f6: call   1f4c1a0 <eastl::vector<GameCore::City::BuildingName, eastl::allocator>::~vector()@plt>
    0x28637fb: lea    rdi,[rbx+0xf8]
    0x2863802: call   1e70e80 <Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863807: lea    rdi,[rbx+0xe0]
    0x286380e: call   1e0e690 <Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863813: lea    rdi,[rbx+0xc8]
    0x286381a: call   1f5d0c0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286381f: lea    rdi,[rbx+0xb0]
    0x2863826: call   1ec6160 <Types::Vector<GameCore::City::WonderYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286382b: lea    rdi,[rbx+0x98]
    0x2863832: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863837: mov    rdi,rbx
    0x286383a: sub    rdi,0xffffffffffffff80
    0x286383e: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863843: lea    rdi,[rbx+0x68]
    0x2863847: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286384c: lea    rdi,[rbx+0x50]
    0x2863850: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863855: lea    rdi,[rbx+0x38]
    0x2863859: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286385e: lea    rdi,[rbx+0x20]
    0x2863862: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863867: lea    rdi,[rbx+0x8]
    0x286386b: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863870: mov    rdi,rbx
    0x2863873: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2863878: mov    rdi,r14
    0x286387b: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2863730);
}

// XP2 pending 0x2863c30
GameCore::City::Buildings & Buildings::operator=(const GameCore::City::Buildings & source) {
    /* XP2 assembly
    0x2863c30: push   rbp
    0x2863c31: push   r15
    0x2863c33: push   r14
    0x2863c35: push   r13
    0x2863c37: push   r12
    0x2863c39: push   rbx
    0x2863c3a: sub    rsp,0x48
    0x2863c3e: mov    rbx,rdi
    0x2863c41: mov    QWORD PTR [rsp+0x8],rsi
    0x2863c46: mov    rdi,rsi
    0x2863c49: call   1e8da00 <GameCore::ParentPtr<GameCore::City::Instance>::get() const@plt>
    0x2863c4e: mov    QWORD PTR [rsp+0x10],rbx
    0x2863c53: mov    rdi,rbx
    0x2863c56: mov    rsi,rax
    0x2863c59: call   1f0cb60 <GameCore::City::Buildings::Initialize(GameCore::City::Instance*)@plt>
    0x2863c5e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2863c63: mov    QWORD PTR [rsp+0x40],rax
    0x2863c68: mov    rdi,rax
    0x2863c6b: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2863c70: test   eax,eax
    0x2863c72: jle    2863d54
    0x2863c78: mov    rcx,QWORD PTR [rsp+0x8]
    0x2863c7d: lea    rax,[rcx+0x8]
    0x2863c81: mov    QWORD PTR [rsp+0x38],rax
    0x2863c86: mov    rax,QWORD PTR [rsp+0x10]
    0x2863c8b: lea    rdx,[rax+0x8]
    0x2863c8f: mov    QWORD PTR [rsp+0x30],rdx
    0x2863c94: lea    rdx,[rcx+0x20]
    0x2863c98: mov    QWORD PTR [rsp+0x28],rdx
    0x2863c9d: lea    rdx,[rax+0x20]
    0x2863ca1: mov    QWORD PTR [rsp+0x20],rdx
    0x2863ca6: lea    rdx,[rcx+0x38]
    0x2863caa: mov    QWORD PTR [rsp+0x18],rdx
    0x2863caf: lea    r12,[rax+0x38]
    0x2863cb3: lea    r13,[rcx+0x50]
    0x2863cb7: lea    r15,[rax+0x50]
    0x2863cbb: xor    ebp,ebp
    0x2863cbd: nop    DWORD PTR [rax]
    0x2863cc0: mov    rdi,QWORD PTR [rsp+0x38]
    0x2863cc5: mov    rsi,rbp
    0x2863cc8: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863ccd: movzx  r14d,WORD PTR [rax]
    0x2863cd1: mov    rdi,QWORD PTR [rsp+0x30]
    0x2863cd6: mov    rsi,rbp
    0x2863cd9: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863cde: mov    WORD PTR [rax],r14w
    0x2863ce2: mov    rdi,QWORD PTR [rsp+0x28]
    0x2863ce7: mov    rsi,rbp
    0x2863cea: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863cef: movzx  ebx,BYTE PTR [rax]
    0x2863cf2: mov    rdi,QWORD PTR [rsp+0x20]
    0x2863cf7: mov    rsi,rbp
    0x2863cfa: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863cff: mov    BYTE PTR [rax],bl
    0x2863d01: mov    rdi,QWORD PTR [rsp+0x18]
    0x2863d06: mov    rsi,rbp
    0x2863d09: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863d0e: movzx  ebx,WORD PTR [rax]
    0x2863d11: mov    rdi,r12
    0x2863d14: mov    rsi,rbp
    0x2863d17: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863d1c: mov    WORD PTR [rax],bx
    0x2863d1f: mov    rdi,r13
    0x2863d22: mov    rsi,rbp
    0x2863d25: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863d2a: movzx  ebx,WORD PTR [rax]
    0x2863d2d: mov    rdi,r15
    0x2863d30: mov    rsi,rbp
    0x2863d33: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863d38: mov    WORD PTR [rax],bx
    0x2863d3b: add    rbp,0x1
    0x2863d3f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2863d44: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2863d49: cdqe
    0x2863d4b: cmp    rbp,rax
    0x2863d4e: jl     2863cc0
    0x2863d54: mov    rbp,QWORD PTR [rsp+0x8]
    0x2863d59: lea    rsi,[rbp+0xc8]
    0x2863d60: mov    rbx,QWORD PTR [rsp+0x10]
    0x2863d65: lea    rdi,[rbx+0xc8]
    0x2863d6c: call   1eea860 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863d71: lea    rsi,[rbp+0xe0]
    0x2863d78: lea    rdi,[rbx+0xe0]
    0x2863d7f: call   1e7fa90 <Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863d84: add    rbp,0x110
    0x2863d8b: lea    rdi,[rbx+0x110]
    0x2863d92: mov    rsi,rbp
    0x2863d95: call   1f08af0 <eastl::vector<GameCore::City::BuildingName, eastl::allocator>::operator=(eastl::vector<GameCore::City::BuildingName, eastl::allocator> const&)@plt>
    0x2863d9a: mov    rax,rbx
    0x2863d9d: add    rsp,0x48
    0x2863da1: pop    rbx
    0x2863da2: pop    r12
    0x2863da4: pop    r13
    0x2863da6: pop    r14
    0x2863da8: pop    r15
    0x2863daa: pop    rbp
    0x2863dab: ret
    */
    xp2::unimplemented(0x2863c30);
}

// XP2 pending 0x2864f30
void Buildings::RestoreVisualState() {
    /* XP2 assembly
    0x2864f30: push   rbp
    0x2864f31: push   r15
    0x2864f33: push   r14
    0x2864f35: push   r13
    0x2864f37: push   r12
    0x2864f39: push   rbx
    0x2864f3a: sub    rsp,0x48
    0x2864f3e: mov    QWORD PTR [rsp+0x10],rdi
    0x2864f43: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x2864f48: mov    rdi,rax
    0x2864f4b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2864f50: mov    QWORD PTR [rsp+0x20],rax
    0x2864f55: lea    rdi,[rip+0x139ebd4]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2864f5c: call   1dfe620 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::capacity() const@plt>
    0x2864f61: cmp    eax,0xe
    0x2864f64: ja     2864f77
    0x2864f66: lea    rdi,[rip+0x139ebc3]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2864f6d: mov    esi,0xf
    0x2864f72: call   1fae1f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::reserve(unsigned int)@plt>
    0x2864f77: mov    rdi,QWORD PTR [rsp+0x10]
    0x2864f7c: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x2864f81: mov    rdi,rax
    0x2864f84: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2864f89: mov    r14,rax
    0x2864f8c: mov    rdi,r14
    0x2864f8f: call   1e04420 <GameCore::City::Districts::Begin() const@plt>
    0x2864f94: mov    rbx,rax
    0x2864f97: mov    rdi,r14
    0x2864f9a: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x2864f9f: cmp    rbx,rax
    0x2864fa2: je     2865249
    0x2864fa8: mov    rax,QWORD PTR [rsp+0x10]
    0x2864fad: lea    rax,[rax+0x8]
    0x2864fb1: mov    QWORD PTR [rsp+0x18],rax
    0x2864fb6: lea    r15,[rip+0x139eb73]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2864fbd: mov    QWORD PTR [rsp+0x28],r14
    0x2864fc2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2864fd0: mov    QWORD PTR [rsp+0x38],rbx
    0x2864fd5: mov    esi,DWORD PTR [rbx]
    0x2864fd7: mov    rdi,r14
    0x2864fda: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x2864fdf: mov    rbp,rax
    0x2864fe2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2864fe7: mov    rbx,rax
    0x2864fea: mov    QWORD PTR [rsp+0x30],rbp
    0x2864fef: mov    rdi,rbp
    0x2864ff2: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2864ff7: mov    rdi,rbx
    0x2864ffa: mov    rsi,rax
    0x2864ffd: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2865002: mov    ebp,eax
    0x2865004: mov    rdi,r15
    0x2865007: call   1f4ad20 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::clear()@plt>
    0x286500c: mov    rbx,QWORD PTR [rsp+0x18]
    0x2865011: mov    rdi,rbx
    0x2865014: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2865019: mov    r12,rax
    0x286501c: mov    rdi,rbx
    0x286501f: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2865024: cmp    r12,rax
    0x2865027: je     2865177
    0x286502d: xor    r14d,r14d
    0x2865030: movsx  ebx,WORD PTR [r12]
    0x2865035: mov    rdi,QWORD PTR [rsp+0x20]
    0x286503a: mov    esi,r14d
    0x286503d: call   1e40a10 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x2865042: mov    DWORD PTR [rsp+0xc],eax
    0x2865046: cmp    ebp,ebx
    0x2865048: je     2865054
    0x286504a: cmp    DWORD PTR [rsp+0xc],ebp
    0x286504e: jne    286515c
    0x2865054: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2865059: mov    rdi,rax
    0x286505c: mov    esi,r14d
    0x286505f: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2865064: mov    rdi,rax
    0x2865067: call   1eaa200 <GameCore::Definition::Building::GetMutuallyExclusiveBuildingReference() const@plt>
    0x286506c: mov    r15d,ebp
    0x286506f: mov    rbp,rax
    0x2865072: mov    rdi,rbp
    0x2865075: call   1ee9330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::begin() const@plt>
    0x286507a: mov    rbx,rax
    0x286507d: mov    rdi,rbp
    0x2865080: mov    ebp,r15d
    0x2865083: call   1e7ae10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::end() const@plt>
    0x2865088: cmp    rbx,rax
    0x286508b: je     2865100
    0x286508d: nop    DWORD PTR [rax]
    0x2865090: mov    rdi,QWORD PTR [rbx]
    0x2865093: test   rdi,rdi
    0x2865096: jne    28650a3
    0x2865098: add    rbx,0x8
    0x286509c: cmp    rax,rbx
    0x286509f: jne    2865090
    0x28650a1: jmp    2865100
    0x28650a3: call   1f5ae70 <GameCore::Definition::MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const@plt>
    0x28650a8: mov    rdi,rax
    0x28650ab: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x28650b0: mov    r13d,eax
    0x28650b3: lea    rbp,[rip+0x139ea76]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x28650ba: mov    rdi,rbp
    0x28650bd: call   1f788c0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::begin()@plt>
    0x28650c2: mov    rbx,rax
    0x28650c5: mov    rdi,rbp
    0x28650c8: mov    ebp,r15d
    0x28650cb: call   1fa2bd0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::end()@plt>
    0x28650d0: cmp    rbx,rax
    0x28650d3: je     2865100
    0x28650d5: add    rbx,0x10
    0x28650d9: xor    ecx,ecx
    0x28650db: nop    DWORD PTR [rax+rax*1+0x0]
    0x28650e0: lea    rsi,[rbx+0x10]
    0x28650e4: cmp    DWORD PTR [rbx-0x10],r13d
    0x28650e8: mov    dl,0x1
    0x28650ea: je     28650ee
    0x28650ec: mov    edx,ecx
    0x28650ee: je     28650fa
    0x28650f0: cmp    rax,rbx
    0x28650f3: mov    rbx,rsi
    0x28650f6: mov    ecx,edx
    0x28650f8: jne    28650e0
    0x28650fa: test   dl,0x1
    0x28650fd: jne    286515c
    0x28650ff: nop
    0x2865100: lea    rbx,[rip+0x139ea29]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2865107: mov    rdi,rbx
    0x286510a: call   1f44810 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::push_back_uninitialized()@plt>
    0x286510f: mov    rdi,rbx
    0x2865112: call   1ecf7f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::back()@plt>
    0x2865117: mov    rbx,rax
    0x286511a: mov    DWORD PTR [rbx],r14d
    0x286511d: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x2865122: je     2865133
    0x2865124: mov    rdi,QWORD PTR [rsp+0x20]
    0x2865129: mov    esi,r14d
    0x286512c: call   1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x2865131: jmp    2865138
    0x2865133: mov    eax,0x64
    0x2865138: mov    DWORD PTR [rbx+0x8],eax
    0x286513b: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2865140: mov    rdi,rax
    0x2865143: mov    esi,ebp
    0x2865145: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x286514a: mov    DWORD PTR [rbx+0x4],eax
    0x286514d: mov    esi,DWORD PTR [rbx]
    0x286514f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2865154: call   1fb8f40 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x2865159: mov    BYTE PTR [rbx+0xc],al
    0x286515c: add    r12,0x2
    0x2865160: add    r14d,0x1
    0x2865164: mov    rdi,QWORD PTR [rsp+0x18]
    0x2865169: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x286516e: cmp    r12,rax
    0x2865171: jne    2865030
    0x2865177: lea    r15,[rip+0x139e9b2]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x286517e: mov    rdi,r15
    0x2865181: call   1fb42f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::size() const@plt>
    0x2865186: test   eax,eax
    0x2865188: je     286522a
    0x286518e: lea    rbx,[rsp+0x40]
    0x2865193: mov    rdi,rbx
    0x2865196: mov    rsi,QWORD PTR [rsp+0x30]
    0x286519b: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x28651a0: mov    esi,0xf343dc5a
    0x28651a5: mov    ecx,0x400
    0x28651aa: mov    r8d,0x1000000
    0x28651b0: lea    r14,[rip+0x139e999]        # 3c03b50 <GameCore::City::ms_VisualStateRestore>
    0x28651b7: mov    rdi,r14
    0x28651ba: mov    rdx,rbx
    0x28651bd: call   1e1f6d0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Player::DistrictID>(unsigned int, GameCore::Player::DistrictID const&, Data::VariantValueType, unsigned int)@plt>
    0x28651c2: mov    rdi,QWORD PTR [rsp+0x10]
    0x28651c7: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x28651cc: mov    rdi,rbx
    0x28651cf: mov    rsi,rax
    0x28651d2: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28651d7: mov    esi,0x23739f42
    0x28651dc: mov    ecx,0x400
    0x28651e1: mov    r8d,0x1000000
    0x28651e7: mov    rdi,r14
    0x28651ea: mov    rdx,rbx
    0x28651ed: call   1f8eab0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Player::CityID>(unsigned int, GameCore::Player::CityID const&, Data::VariantValueType, unsigned int)@plt>
    0x28651f2: mov    rdi,r15
    0x28651f5: call   1e75010 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::data()@plt>
    0x28651fa: mov    rbx,rax
    0x28651fd: mov    rdi,r15
    0x2865200: call   1fb42f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::size() const@plt>
    0x2865205: mov    esi,0xc1641d80
    0x286520a: xor    r8d,r8d
    0x286520d: xor    r9d,r9d
    0x2865210: mov    rdi,r14
    0x2865213: mov    rdx,rbx
    0x2865216: mov    ecx,eax
    0x2865218: call   1e172c0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Events::BuildingEvent::BuildingVisState1>(unsigned int, GameCore::Events::BuildingEvent::BuildingVisState1 const*, unsigned int, Data::VariantValueType, unsigned int)@plt>
    0x286521d: mov    edi,0xd4d926b0
    0x2865222: mov    rsi,r14
    0x2865225: call   1ec7440 <GameCore::Reporting::Event::Send(unsigned int, Data::TypedVariantMap const&)@plt>
    0x286522a: mov    rbx,QWORD PTR [rsp+0x38]
    0x286522f: add    rbx,0x4
    0x2865233: mov    r14,QWORD PTR [rsp+0x28]
    0x2865238: mov    rdi,r14
    0x286523b: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x2865240: cmp    rbx,rax
    0x2865243: jne    2864fd0
    0x2865249: add    rsp,0x48
    0x286524d: pop    rbx
    0x286524e: pop    r12
    0x2865250: pop    r13
    0x2865252: pop    r14
    0x2865254: pop    r15
    0x2865256: pop    rbp
    0x2865257: ret
    */
    xp2::unimplemented(0x2864f30);
}

// XP2 pending 0x2865260
void Buildings::RestoreVisibility() {
    /* XP2 assembly
    0x2865260: push   rbp
    0x2865261: push   r15
    0x2865263: push   r14
    0x2865265: push   r13
    0x2865267: push   r12
    0x2865269: push   rbx
    0x286526a: sub    rsp,0x18
    0x286526e: mov    r15,rdi
    0x2865271: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x2865276: mov    rdi,rax
    0x2865279: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x286527e: mov    r14,rax
    0x2865281: add    r15,0x8
    0x2865285: mov    rdi,r15
    0x2865288: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x286528d: mov    rbx,rax
    0x2865290: mov    rdi,r15
    0x2865293: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2865298: cmp    rbx,rax
    0x286529b: je     286533d
    0x28652a1: xor    ebp,ebp
    0x28652a3: lea    r12,[rsp+0x10]
    0x28652a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x28652b0: mov    rdi,r14
    0x28652b3: mov    esi,ebp
    0x28652b5: call   1e40a10 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x28652ba: mov    r13d,eax
    0x28652bd: cmp    r13d,0xffffffff
    0x28652c1: jne    28652cd
    0x28652c3: movsx  r13d,WORD PTR [rbx]
    0x28652c7: cmp    r13d,0xffffffff
    0x28652cb: je     2865325
    0x28652cd: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28652d2: mov    rdi,r12
    0x28652d5: mov    rsi,rax
    0x28652d8: mov    edx,r13d
    0x28652db: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x28652e0: mov    rdi,r12
    0x28652e3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x28652e8: test   al,al
    0x28652ea: je     2865325
    0x28652ec: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x28652f1: mov    rdi,rax
    0x28652f4: mov    rsi,r12
    0x28652f7: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x28652fc: mov    r13d,eax
    0x28652ff: test   r13d,r13d
    0x2865302: je     2865325
    0x2865304: mov    esi,0x37a1bee
    0x2865309: lea    rdi,[rsp+0x8]
    0x286530e: mov    edx,ebp
    0x2865310: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2865315: mov    rdi,QWORD PTR [rsp+0x8]
    0x286531a: mov    rsi,r12
    0x286531d: mov    edx,r13d
    0x2865320: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2865325: add    rbx,0x2
    0x2865329: add    ebp,0x1
    0x286532c: mov    rdi,r15
    0x286532f: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2865334: cmp    rbx,rax
    0x2865337: jne    28652b0
    0x286533d: add    rsp,0x18
    0x2865341: pop    rbx
    0x2865342: pop    r12
    0x2865344: pop    r13
    0x2865346: pop    r14
    0x2865348: pop    r15
    0x286534a: pop    rbp
    0x286534b: ret
    */
    xp2::unimplemented(0x2865260);
}

// XP2 pending 0x2865ee0
bool Buildings::CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const {
    /* XP2 assembly
    0x2865ee0: push   rbp
    0x2865ee1: push   r15
    0x2865ee3: push   r14
    0x2865ee5: push   r13
    0x2865ee7: push   r12
    0x2865ee9: push   rbx
    0x2865eea: sub    rsp,0x18
    0x2865eee: mov    DWORD PTR [rsp+0x4],edx
    0x2865ef2: mov    ebp,esi
    0x2865ef4: mov    rbx,rdi
    0x2865ef7: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2865efc: mov    QWORD PTR [rsp+0x10],rax
    0x2865f01: add    rbx,0xc8
    0x2865f08: mov    rdi,rbx
    0x2865f0b: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2865f10: mov    r13,rax
    0x2865f13: mov    rdi,rbx
    0x2865f16: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2865f1b: mov    QWORD PTR [rsp+0x8],rax
    0x2865f20: cmp    r13,rax
    0x2865f23: je     2865fbe
    0x2865f29: nop    DWORD PTR [rax+0x0]
    0x2865f30: lea    r14,[r13+0x8]
    0x2865f34: mov    rdi,r14
    0x2865f37: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2865f3c: mov    rbx,rax
    0x2865f3f: mov    rdi,r14
    0x2865f42: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2865f47: mov    r12,rax
    0x2865f4a: cmp    rbx,r12
    0x2865f4d: je     2865faf
    0x2865f4f: nop
    0x2865f50: cmp    DWORD PTR [rbx+0x4],ebp
    0x2865f53: jne    2865fa6
    0x2865f55: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2865f5a: mov    r14,rax
    0x2865f5d: mov    rdi,r14
    0x2865f60: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2865f65: mov    rdi,rax
    0x2865f68: mov    esi,DWORD PTR [rsp+0x4]
    0x2865f6c: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2865f71: mov    esi,DWORD PTR [rax]
    0x2865f73: cmp    esi,0xffffffff
    0x2865f76: je     2865fa6
    0x2865f78: mov    r15d,DWORD PTR [rbx]
    0x2865f7b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2865f80: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2865f85: mov    rdi,rax
    0x2865f88: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2865f8d: mov    rdi,rax
    0x2865f90: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x2865f95: mov    rdi,r14
    0x2865f98: mov    esi,r15d
    0x2865f9b: mov    edx,eax
    0x2865f9d: call   1e904b0 <GameCore::Game::Culture::IsValidObjectForSlot(GameCore::GreatWorkSlotTypes, GameCore::GreatWorkObjectTypes) const@plt>
    0x2865fa2: test   al,al
    0x2865fa4: jne    2865fc2
    0x2865fa6: add    rbx,0x8
    0x2865faa: cmp    r12,rbx
    0x2865fad: jne    2865f50
    0x2865faf: add    r13,0x20
    0x2865fb3: cmp    r13,QWORD PTR [rsp+0x8]
    0x2865fb8: jne    2865f30
    0x2865fbe: xor    eax,eax
    0x2865fc0: jmp    2865fc4
    0x2865fc2: mov    al,0x1
    0x2865fc4: add    rsp,0x18
    0x2865fc8: pop    rbx
    0x2865fc9: pop    r12
    0x2865fcb: pop    r13
    0x2865fcd: pop    r14
    0x2865fcf: pop    r15
    0x2865fd1: pop    rbp
    0x2865fd2: ret
    */
    xp2::unimplemented(0x2865ee0);
}

// XP2 pending 0x28682c0
xp2::Type<"AutoVariableString"> Buildings::toString() const {
    /* XP2 assembly
    0x28682c0: push   r14
    0x28682c2: push   rbx
    0x28682c3: push   rax
    0x28682c4: mov    r14,rsi
    0x28682c7: mov    rbx,rdi
    0x28682ca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28682cf: lea    rsi,[rip+0x6b9001]        # 2f212d7 <Serialization::CurrentVersion+0xe7>
    0x28682d6: mov    rdi,rbx
    0x28682d9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x28682de: lea    rsi,[r14+0x8]
    0x28682e2: mov    rdi,rbx
    0x28682e5: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28682ea: lea    rsi,[rip+0x6b8ff7]        # 2f212e8 <Serialization::CurrentVersion+0xf8>
    0x28682f1: mov    rdi,rbx
    0x28682f4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x28682f9: lea    rsi,[r14+0x20]
    0x28682fd: mov    rdi,rbx
    0x2868300: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2868305: lea    rsi,[rip+0x6b8fec]        # 2f212f8 <Serialization::CurrentVersion+0x108>
    0x286830c: mov    rdi,rbx
    0x286830f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2868314: lea    rsi,[r14+0x38]
    0x2868318: mov    rdi,rbx
    0x286831b: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2868320: lea    rsi,[rip+0x6b8fe3]        # 2f2130a <Serialization::CurrentVersion+0x11a>
    0x2868327: mov    rdi,rbx
    0x286832a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286832f: lea    rsi,[r14+0x68]
    0x2868333: mov    rdi,rbx
    0x2868336: call   1ec85e0 <AutoVariableString& operator<< <GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286833b: lea    rsi,[rip+0x6b8fdd]        # 2f2131f <Serialization::CurrentVersion+0x12f>
    0x2868342: mov    rdi,rbx
    0x2868345: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286834a: mov    rsi,r14
    0x286834d: sub    rsi,0xffffffffffffff80
    0x2868351: mov    rdi,rbx
    0x2868354: call   1ec85e0 <AutoVariableString& operator<< <GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2868359: lea    rsi,[rip+0x6b8fd2]        # 2f21332 <Serialization::CurrentVersion+0x142>
    0x2868360: mov    rdi,rbx
    0x2868363: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2868368: add    r14,0x98
    0x286836f: mov    rdi,rbx
    0x2868372: mov    rsi,r14
    0x2868375: call   1ec85e0 <AutoVariableString& operator<< <GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286837a: mov    rax,rbx
    0x286837d: add    rsp,0x8
    0x2868381: pop    rbx
    0x2868382: pop    r14
    0x2868384: ret
    0x2868385: mov    r14,rax
    0x2868388: mov    rdi,rbx
    0x286838b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2868390: mov    rdi,r14
    0x2868393: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28682c0);
}

// XP2 pending 0x28683a0
bool Buildings::HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const {
    /* XP2 assembly
    0x28683a0: push   rbp
    0x28683a1: push   r15
    0x28683a3: push   r14
    0x28683a5: push   r13
    0x28683a7: push   r12
    0x28683a9: push   rbx
    0x28683aa: sub    rsp,0x28
    0x28683ae: mov    r14,rdx
    0x28683b1: mov    ebx,esi
    0x28683b3: mov    r15,rdi
    0x28683b6: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x28683bb: mov    QWORD PTR [rsp+0x20],rax
    0x28683c0: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x28683c5: mov    QWORD PTR [rsp+0x18],rax
    0x28683ca: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x28683cf: mov    rbp,rax
    0x28683d2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28683d7: mov    rdi,rax
    0x28683da: mov    rsi,r14
    0x28683dd: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x28683e2: mov    DWORD PTR [rsp+0x4],eax
    0x28683e6: mov    QWORD PTR [rsp+0x10],r15
    0x28683eb: lea    r15,[r15+0xc8]
    0x28683f2: mov    rdi,r15
    0x28683f5: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28683fa: mov    r14,rax
    0x28683fd: mov    rdi,r15
    0x2868400: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2868405: mov    QWORD PTR [rsp+0x8],rax
    0x286840a: cmp    r14,rax
    0x286840d: je     28684e8
    0x2868413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2868420: mov    esi,DWORD PTR [r14]
    0x2868423: mov    rdi,QWORD PTR [rsp+0x10]
    0x2868428: call   1fb93c8 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x286842d: cmp    eax,DWORD PTR [rsp+0x4]
    0x2868431: jne    28684d9
    0x2868437: mov    r12d,ebx
    0x286843a: lea    rbx,[r14+0x8]
    0x286843e: mov    rdi,rbx
    0x2868441: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2868446: mov    r15,rax
    0x2868449: mov    rdi,rbx
    0x286844c: mov    ebx,r12d
    0x286844f: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2868454: mov    r13,rax
    0x2868457: cmp    r15,r13
    0x286845a: je     28684d9
    0x2868460: cmp    DWORD PTR [r15+0x4],0xffffffff
    0x2868465: je     28684d0
    0x2868467: mov    rdi,rbp
    0x286846a: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x286846f: mov    esi,DWORD PTR [r15+0x4]
    0x2868473: mov    rdi,rax
    0x2868476: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x286847b: mov    esi,DWORD PTR [rax]
    0x286847d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2868482: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2868487: mov    r12,rax
    0x286848a: test   r12,r12
    0x286848d: je     28684d0
    0x286848f: mov    rdi,r12
    0x2868492: call   1e02270 <GameCore::Definition::GreatWork::GetGreatPersonIndividualType() const@plt>
    0x2868497: test   rax,rax
    0x286849a: je     28684d0
    0x286849c: mov    rdi,r12
    0x286849f: call   1e02270 <GameCore::Definition::GreatWork::GetGreatPersonIndividualType() const@plt>
    0x28684a4: mov    rdi,rax
    0x28684a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x28684ac: mov    rdi,QWORD PTR [rsp+0x18]
    0x28684b1: mov    esi,eax
    0x28684b3: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x28684b8: test   rax,rax
    0x28684bb: je     28684d0
    0x28684bd: mov    rdi,rax
    0x28684c0: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x28684c5: cmp    eax,ebx
    0x28684c7: je     28684ec
    0x28684c9: nop    DWORD PTR [rax+0x0]
    0x28684d0: add    r15,0x8
    0x28684d4: cmp    r13,r15
    0x28684d7: jne    2868460
    0x28684d9: add    r14,0x20
    0x28684dd: cmp    r14,QWORD PTR [rsp+0x8]
    0x28684e2: jne    2868420
    0x28684e8: xor    eax,eax
    0x28684ea: jmp    28684ee
    0x28684ec: mov    al,0x1
    0x28684ee: add    rsp,0x28
    0x28684f2: pop    rbx
    0x28684f3: pop    r12
    0x28684f5: pop    r13
    0x28684f7: pop    r14
    0x28684f9: pop    r15
    0x28684fb: pop    rbp
    0x28684fc: ret
    */
    xp2::unimplemented(0x28683a0);
}

} // namespace xp2::GameCore::City
