#include "xp2/GameCore/AI/BehaviorTree/FindUnitsEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d5220
bool FindUnitsEvaluator::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x26d5220: push   rbp
    0x26d5221: push   r15
    0x26d5223: push   r14
    0x26d5225: push   r13
    0x26d5227: push   r12
    0x26d5229: push   rbx
    0x26d522a: sub    rsp,0x48
    0x26d522e: mov    rbp,rsi
    0x26d5231: mov    rbx,rdi
    0x26d5234: mov    rdi,QWORD PTR [rbx+0x8]
    0x26d5238: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d523d: test   eax,eax
    0x26d523f: je     26d5405
    0x26d5245: lea    r14,[rsp+0x18]
    0x26d524a: mov    rdi,r14
    0x26d524d: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d5252: mov    rdi,rbp
    0x26d5255: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d525a: mov    esi,eax
    0x26d525c: mov    rdi,r14
    0x26d525f: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d5264: mov    rdi,rbp
    0x26d5267: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d526c: mov    r14,rax
    0x26d526f: mov    QWORD PTR [rsp+0x40],rbp
    0x26d5274: mov    rdi,rbp
    0x26d5277: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d527c: mov    r12,rax
    0x26d527f: cmp    r14,r12
    0x26d5282: je     26d52eb
    0x26d5284: mov    rax,QWORD PTR [r14]
    0x26d5287: mov    QWORD PTR [rsp+0x8],rax
    0x26d528c: mov    r15,rbx
    0x26d528f: mov    rbp,QWORD PTR [rbx+0x8]
    0x26d5293: mov    rdi,rbp
    0x26d5296: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d529b: mov    r13,rax
    0x26d529e: mov    rdi,rbp
    0x26d52a1: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d52a6: mov    rbp,rax
    0x26d52a9: cmp    r13,rbp
    0x26d52ac: je     26d52df
    0x26d52ae: xchg   ax,ax
    0x26d52b0: mov    ebx,DWORD PTR [r13+0x0]
    0x26d52b4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d52b9: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d52be: cmp    ebx,eax
    0x26d52c0: je     26d52d0
    0x26d52c2: add    r13,0xc
    0x26d52c6: cmp    rbp,r13
    0x26d52c9: jne    26d52b0
    0x26d52cb: jmp    26d52df
    0x26d52cd: nop    DWORD PTR [rax]
    0x26d52d0: lea    rdi,[rsp+0x18]
    0x26d52d5: lea    rsi,[rsp+0x8]
    0x26d52da: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26d52df: add    r14,0x8
    0x26d52e3: cmp    r14,r12
    0x26d52e6: mov    rbx,r15
    0x26d52e9: jne    26d5284
    0x26d52eb: mov    QWORD PTR [rsp+0x30],rbx
    0x26d52f0: mov    QWORD PTR [rsp+0x8],0x0
    0x26d52f9: lea    rbx,[rsp+0x18]
    0x26d52fe: mov    rdi,rbx
    0x26d5301: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5306: mov    r13,rax
    0x26d5309: mov    rdi,rbx
    0x26d530c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5311: mov    QWORD PTR [rsp+0x38],rax
    0x26d5316: cmp    r13,rax
    0x26d5319: je     26d53e0
    0x26d531f: mov    DWORD PTR [rsp+0x10],0x0
    0x26d5327: xor    r15d,r15d
    0x26d532a: mov    r14,QWORD PTR [r13+0x0]
    0x26d532e: mov    rax,QWORD PTR [rsp+0x30]
    0x26d5333: mov    rbx,QWORD PTR [rax+0x8]
    0x26d5337: mov    rdi,rbx
    0x26d533a: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d533f: mov    rbp,rax
    0x26d5342: mov    DWORD PTR [rsp+0x14],r15d
    0x26d5347: mov    rdi,rbx
    0x26d534a: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d534f: mov    r12,rax
    0x26d5352: cmp    rbp,r12
    0x26d5355: je     26d537d
    0x26d5357: nop    WORD PTR [rax+rax*1+0x0]
    0x26d5360: mov    r15d,DWORD PTR [rbp+0x0]
    0x26d5364: mov    ebx,DWORD PTR [rbp+0x8]
    0x26d5367: mov    rdi,r14
    0x26d536a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d536f: cmp    r15d,eax
    0x26d5372: je     26d537f
    0x26d5374: add    rbp,0xc
    0x26d5378: cmp    rbp,r12
    0x26d537b: jne    26d5360
    0x26d537d: xor    ebx,ebx
    0x26d537f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d5384: mov    r12,rax
    0x26d5387: mov    rax,QWORD PTR [rsp+0x30]
    0x26d538c: mov    rbp,QWORD PTR [rax+0x10]
    0x26d5390: mov    rdi,r14
    0x26d5393: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d5398: mov    rdi,r12
    0x26d539b: mov    rsi,rbp
    0x26d539e: mov    rdx,rax
    0x26d53a1: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d53a6: mov    r15d,DWORD PTR [rsp+0x14]
    0x26d53ab: cmp    ebx,r15d
    0x26d53ae: jg     26d53c5
    0x26d53b0: mov    rcx,QWORD PTR [rsp+0x8]
    0x26d53b5: test   rcx,rcx
    0x26d53b8: je     26d53c5
    0x26d53ba: cmp    ebx,r15d
    0x26d53bd: jne    26d53d1
    0x26d53bf: cmp    eax,DWORD PTR [rsp+0x10]
    0x26d53c3: jge    26d53d1
    0x26d53c5: mov    QWORD PTR [rsp+0x8],r14
    0x26d53ca: mov    r15d,ebx
    0x26d53cd: mov    DWORD PTR [rsp+0x10],eax
    0x26d53d1: add    r13,0x8
    0x26d53d5: cmp    r13,QWORD PTR [rsp+0x38]
    0x26d53da: jne    26d532a
    0x26d53e0: mov    rbx,QWORD PTR [rsp+0x40]
    0x26d53e5: mov    rdi,rbx
    0x26d53e8: call   1ed3450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d53ed: lea    rsi,[rsp+0x8]
    0x26d53f2: mov    rdi,rbx
    0x26d53f5: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26d53fa: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d5400: jmp    26d54b0
    0x26d5405: cmp    BYTE PTR [rbx+0x18],0x0
    0x26d5409: je     26d54bf
    0x26d540f: lea    rbx,[rsp+0x18]
    0x26d5414: mov    rdi,rbx
    0x26d5417: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d541c: mov    rdi,rbp
    0x26d541f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5424: mov    esi,eax
    0x26d5426: mov    rdi,rbx
    0x26d5429: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d542e: mov    rdi,rbp
    0x26d5431: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5436: mov    rbx,rax
    0x26d5439: mov    rdi,rbp
    0x26d543c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5441: mov    r14,rax
    0x26d5444: cmp    rbx,r14
    0x26d5447: je     26d5499
    0x26d5449: lea    r15,[rsp+0x18]
    0x26d544e: lea    r12,[rsp+0x8]
    0x26d5453: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d5460: mov    rax,QWORD PTR [rbx]
    0x26d5463: mov    QWORD PTR [rsp+0x8],rax
    0x26d5468: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d546d: mov    rsi,QWORD PTR [rsp+0x8]
    0x26d5472: mov    edx,0x1
    0x26d5477: xor    ecx,ecx
    0x26d5479: mov    rdi,rax
    0x26d547c: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x26d5481: test   al,al
    0x26d5483: je     26d5490
    0x26d5485: mov    rdi,r15
    0x26d5488: mov    rsi,r12
    0x26d548b: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26d5490: add    rbx,0x8
    0x26d5494: cmp    r14,rbx
    0x26d5497: jne    26d5460
    0x26d5499: lea    rsi,[rsp+0x18]
    0x26d549e: mov    rdi,rbp
    0x26d54a1: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26d54a6: mov    rdi,rbp
    0x26d54a9: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d54ae: test   eax,eax
    0x26d54b0: setne  bl
    0x26d54b3: lea    rdi,[rsp+0x18]
    0x26d54b8: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d54bd: jmp    26d54c1
    0x26d54bf: xor    ebx,ebx
    0x26d54c1: mov    eax,ebx
    0x26d54c3: add    rsp,0x48
    0x26d54c7: pop    rbx
    0x26d54c8: pop    r12
    0x26d54ca: pop    r13
    0x26d54cc: pop    r14
    0x26d54ce: pop    r15
    0x26d54d0: pop    rbp
    0x26d54d1: ret
    0x26d54d2: jmp    26d54e4
    0x26d54d4: jmp    26d54e4
    0x26d54d6: jmp    26d54e4
    0x26d54d8: jmp    26d54e4
    0x26d54da: jmp    26d54e4
    0x26d54dc: jmp    26d54e4
    0x26d54de: jmp    26d54e4
    0x26d54e0: jmp    26d54e4
    0x26d54e2: jmp    26d54e4
    0x26d54e4: mov    rbx,rax
    0x26d54e7: lea    rdi,[rsp+0x18]
    0x26d54ec: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d54f1: mov    rdi,rbx
    0x26d54f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d5220);
}

// XP2 pending 0x26d7280
FindUnitsEvaluator::FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable) {
    /* XP2 assembly
    0x26d7280: push   rbp
    0x26d7281: push   r15
    0x26d7283: push   r14
    0x26d7285: push   rbx
    0x26d7286: push   rax
    0x26d7287: mov    r14d,ecx
    0x26d728a: mov    r15,rdx
    0x26d728d: mov    rbp,rsi
    0x26d7290: mov    rbx,rdi
    0x26d7293: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x26d7298: mov    rax,QWORD PTR [rip+0x1440c79]        # 3b17f18 <vtable for GameCore::AI::BehaviorTree::FindUnitsEvaluator+0x64218>
    0x26d729f: add    rax,0x10
    0x26d72a3: mov    QWORD PTR [rbx],rax
    0x26d72a6: mov    QWORD PTR [rbx+0x8],rbp
    0x26d72aa: mov    QWORD PTR [rbx+0x10],r15
    0x26d72ae: mov    BYTE PTR [rbx+0x18],r14b
    0x26d72b2: add    rsp,0x8
    0x26d72b6: pop    rbx
    0x26d72b7: pop    r14
    0x26d72b9: pop    r15
    0x26d72bb: pop    rbp
    0x26d72bc: ret
    */
    xp2::unimplemented(0x26d7280);
}

} // namespace xp2::GameCore::AI::BehaviorTree
