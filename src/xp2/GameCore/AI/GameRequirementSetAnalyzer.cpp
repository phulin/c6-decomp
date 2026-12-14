#include "xp2/GameCore/AI/GameRequirementSetAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20e4080
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, xp2::Type<"std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > >"> & analyzers) {
    /* XP2 assembly
    0x20e4080: push   rbp
    0x20e4081: push   r15
    0x20e4083: push   r14
    0x20e4085: push   r13
    0x20e4087: push   r12
    0x20e4089: push   rbx
    0x20e408a: sub    rsp,0x88
    0x20e4091: mov    r13,rdx
    0x20e4094: mov    r14,rsi
    0x20e4097: mov    rbx,rdi
    0x20e409a: mov    DWORD PTR [rbx],0x0
    0x20e40a0: lea    rbp,[rbx+0x8]
    0x20e40a4: mov    rdi,rbp
    0x20e40a7: call   1e762f0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20e40ac: mov    al,BYTE PTR [rip+0x1b1c9f6]        # 3c00aa8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAll>
    0x20e40b2: test   al,al
    0x20e40b4: je     20e42a4
    0x20e40ba: mov    al,BYTE PTR [rip+0x1b1c9f8]        # 3c00ab8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAny>
    0x20e40c0: test   al,al
    0x20e40c2: je     20e42e1
    0x20e40c8: mov    al,BYTE PTR [rip+0x1b1c9fa]        # 3c00ac8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testNone>
    0x20e40ce: test   al,al
    0x20e40d0: je     20e431e
    0x20e40d6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20e40db: mov    rdi,rax
    0x20e40de: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20e40e3: mov    rdi,rax
    0x20e40e6: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x20e40eb: mov    r12,rax
    0x20e40ee: mov    rdi,QWORD PTR [r14]
    0x20e40f1: mov    rax,QWORD PTR [rdi]
    0x20e40f4: call   QWORD PTR [rax+0x18]
    0x20e40f7: mov    ecx,0x1
    0x20e40fc: cmp    eax,DWORD PTR [rip+0x1b1c9ae]        # 3c00ab0 <GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAny>
    0x20e4102: je     20e4111
    0x20e4104: xor    ecx,ecx
    0x20e4106: cmp    eax,DWORD PTR [rip+0x1b1c9b4]        # 3c00ac0 <GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testNone>
    0x20e410c: sete   cl
    0x20e410f: add    ecx,ecx
    0x20e4111: mov    DWORD PTR [rbx],ecx
    0x20e4113: mov    rdi,QWORD PTR [r14]
    0x20e4116: mov    rax,QWORD PTR [rdi]
    0x20e4119: call   QWORD PTR [rax+0x20]
    0x20e411c: mov    rcx,QWORD PTR [rax+0x8]
    0x20e4120: sub    rcx,QWORD PTR [rax]
    0x20e4123: shr    rcx,0x3
    0x20e4127: imul   esi,ecx,0xaaaaaaab
    0x20e412d: mov    rdi,rbp
    0x20e4130: call   1ee5280 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20e4135: mov    QWORD PTR [rsp+0x8],rbp
    0x20e413a: mov    rdi,QWORD PTR [r14]
    0x20e413d: mov    rax,QWORD PTR [rdi]
    0x20e4140: call   QWORD PTR [rax+0x20]
    0x20e4143: mov    rbx,QWORD PTR [rax]
    0x20e4146: mov    r15,QWORD PTR [rax+0x8]
    0x20e414a: cmp    rbx,r15
    0x20e414d: je     20e4292
    0x20e4153: lea    rbp,[rsp+0x18]
    0x20e4158: mov    QWORD PTR [rsp+0x38],r13
    0x20e415d: mov    QWORD PTR [rsp+0x30],r12
    0x20e4162: mov    QWORD PTR [rsp+0x28],r15
    0x20e4167: mov    rdi,rbp
    0x20e416a: mov    rsi,r12
    0x20e416d: mov    rdx,rbx
    0x20e4170: call   1eaaf80 <GameEffects::RequirementSystem::GetRequirementDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20e4175: mov    rdi,QWORD PTR [rsp+0x18]
    0x20e417a: test   rdi,rdi
    0x20e417d: je     20e427d
    0x20e4183: mov    rax,QWORD PTR [rdi]
    0x20e4186: call   QWORD PTR [rax+0x18]
    0x20e4189: mov    DWORD PTR [rsp+0x14],eax
    0x20e418d: mov    rdi,r13
    0x20e4190: lea    rsi,[rsp+0x14]
    0x20e4195: call   1eb45b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> >, false> >::find(unsigned int const&)@plt>
    0x20e419a: mov    r14,rax
    0x20e419d: mov    rdi,r13
    0x20e41a0: call   1f174e0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> >, false> >::end()@plt>
    0x20e41a5: cmp    r14,rax
    0x20e41a8: je     20e4278
    0x20e41ae: mov    rdi,QWORD PTR [rsp+0x18]
    0x20e41b3: mov    rax,QWORD PTR [rdi]
    0x20e41b6: call   QWORD PTR [rax+0x20]
    0x20e41b9: mov    r15,rax
    0x20e41bc: lea    rbp,[rsp+0x40]
    0x20e41c1: mov    rdi,rbp
    0x20e41c4: call   1f5a310 <std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >::unordered_map()@plt>
    0x20e41c9: mov    rsi,QWORD PTR [r15+0x8]
    0x20e41cd: sub    rsi,QWORD PTR [r15]
    0x20e41d0: sar    rsi,0x3
    0x20e41d4: movabs rax,0xeeeeeeeeeeeeeeef
    0x20e41de: imul   rsi,rax
    0x20e41e2: mov    rdi,rbp
    0x20e41e5: call   1eba9b0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::reserve(unsigned long)@plt>
    0x20e41ea: mov    r13,QWORD PTR [r15]
    0x20e41ed: mov    rbp,QWORD PTR [r15+0x8]
    0x20e41f1: cmp    r13,rbp
    0x20e41f4: jne    20e4209
    0x20e41f6: jmp    20e4227
    0x20e41f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20e4200: add    r13,0x60
    0x20e4204: cmp    r13,rbp
    0x20e4207: je     20e4227
    0x20e4209: lea    rdi,[rsp+0x40]
    0x20e420e: mov    rsi,r13
    0x20e4211: call   1e658a0 <std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >::operator[](std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x20e4216: add    r13,0x18
    0x20e421a: mov    rdi,rax
    0x20e421d: mov    rsi,r13
    0x20e4220: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x20e4225: jmp    20e4200
    0x20e4227: mov    rdi,QWORD PTR [rsp+0x8]
    0x20e422c: call   1fa35a0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20e4231: mov    rbp,rax
    0x20e4234: mov    rax,QWORD PTR [r14+0x18]
    0x20e4238: mov    QWORD PTR [rbp+0x0],rax
    0x20e423c: mov    rdi,QWORD PTR [r14+0x18]
    0x20e4240: mov    rax,QWORD PTR [rdi]
    0x20e4243: lea    rsi,[rsp+0x40]
    0x20e4248: mov    rdx,r15
    0x20e424b: call   QWORD PTR [rax]
    0x20e424d: mov    QWORD PTR [rbp+0x8],rax
    0x20e4251: mov    rdi,QWORD PTR [rsp+0x18]
    0x20e4256: mov    rax,QWORD PTR [rdi]
    0x20e4259: call   QWORD PTR [rax+0x48]
    0x20e425c: mov    BYTE PTR [rbp+0x10],al
    0x20e425f: lea    rdi,[rsp+0x40]
    0x20e4264: call   1fb8d60 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::~_Hash()@plt>
    0x20e4269: mov    r13,QWORD PTR [rsp+0x38]
    0x20e426e: mov    r12,QWORD PTR [rsp+0x30]
    0x20e4273: mov    r15,QWORD PTR [rsp+0x28]
    0x20e4278: lea    rbp,[rsp+0x18]
    0x20e427d: mov    rdi,rbp
    0x20e4280: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x20e4285: add    rbx,0x18
    0x20e4289: cmp    rbx,r15
    0x20e428c: jne    20e4167
    0x20e4292: add    rsp,0x88
    0x20e4299: pop    rbx
    0x20e429a: pop    r12
    0x20e429c: pop    r13
    0x20e429e: pop    r14
    0x20e42a0: pop    r15
    0x20e42a2: pop    rbp
    0x20e42a3: ret
    0x20e42a4: lea    rdi,[rip+0x1b1c7fd]        # 3c00aa8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAll>
    0x20e42ab: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x20e42b0: test   eax,eax
    0x20e42b2: je     20e40ba
    0x20e42b8: mov    r12,r13
    0x20e42bb: lea    rdi,[rip+0xd2d840]        # 2e11b02 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52>
    0x20e42c2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e42c7: mov    DWORD PTR [rip+0x1b1c7d3],eax        # 3c00aa0 <GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAll>
    0x20e42cd: lea    rdi,[rip+0x1b1c7d4]        # 3c00aa8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAll>
    0x20e42d4: call   1fb1160 <__cxa_guard_release@plt>
    0x20e42d9: mov    r13,r12
    0x20e42dc: jmp    20e40ba
    0x20e42e1: lea    rdi,[rip+0x1b1c7d0]        # 3c00ab8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAny>
    0x20e42e8: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x20e42ed: test   eax,eax
    0x20e42ef: je     20e40c8
    0x20e42f5: mov    r12,r13
    0x20e42f8: lea    rdi,[rip+0xd2d81b]        # 2e11b1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a>
    0x20e42ff: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4304: mov    DWORD PTR [rip+0x1b1c7a6],eax        # 3c00ab0 <GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAny>
    0x20e430a: lea    rdi,[rip+0x1b1c7a7]        # 3c00ab8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAny>
    0x20e4311: call   1fb1160 <__cxa_guard_release@plt>
    0x20e4316: mov    r13,r12
    0x20e4319: jmp    20e40c8
    0x20e431e: lea    rdi,[rip+0x1b1c7a3]        # 3c00ac8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testNone>
    0x20e4325: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x20e432a: test   eax,eax
    0x20e432c: je     20e40d6
    0x20e4332: mov    r12,r13
    0x20e4335: lea    rdi,[rip+0xd2d7f6]        # 2e11b32 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x82>
    0x20e433c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20e4341: mov    DWORD PTR [rip+0x1b1c779],eax        # 3c00ac0 <GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testNone>
    0x20e4347: lea    rdi,[rip+0x1b1c77a]        # 3c00ac8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testNone>
    0x20e434e: call   1fb1160 <__cxa_guard_release@plt>
    0x20e4353: mov    r13,r12
    0x20e4356: jmp    20e40d6
    0x20e435b: mov    rbx,rax
    0x20e435e: lea    rdi,[rip+0x1b1c763]        # 3c00ac8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testNone>
    0x20e4365: jmp    20e437d
    0x20e4367: mov    rbx,rax
    0x20e436a: lea    rdi,[rip+0x1b1c747]        # 3c00ab8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAny>
    0x20e4371: jmp    20e437d
    0x20e4373: mov    rbx,rax
    0x20e4376: lea    rdi,[rip+0x1b1c72b]        # 3c00aa8 <guard variable for GameCore::AI::GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>&, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::AI::GameRequirementAnalysis*> > >&)::testAll>
    0x20e437d: call   1ee9f90 <__cxa_guard_abort@plt>
    0x20e4382: jmp    20e43ca
    0x20e4384: jmp    20e43a4
    0x20e4386: mov    rbx,rax
    0x20e4389: jmp    20e43ca
    0x20e438b: mov    rbx,rax
    0x20e438e: jmp    20e43ca
    0x20e4390: jmp    20e43ae
    0x20e4392: jmp    20e439a
    0x20e4394: jmp    20e439a
    0x20e4396: jmp    20e43ae
    0x20e4398: jmp    20e439a
    0x20e439a: mov    rbx,rax
    0x20e439d: mov    rbp,QWORD PTR [rsp+0x8]
    0x20e43a2: jmp    20e43c0
    0x20e43a4: mov    rbx,rax
    0x20e43a7: mov    rbp,QWORD PTR [rsp+0x8]
    0x20e43ac: jmp    20e43ca
    0x20e43ae: mov    rbx,rax
    0x20e43b1: mov    rbp,QWORD PTR [rsp+0x8]
    0x20e43b6: lea    rdi,[rsp+0x40]
    0x20e43bb: call   1fb8d60 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::~_Hash()@plt>
    0x20e43c0: lea    rdi,[rsp+0x18]
    0x20e43c5: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x20e43ca: mov    rdi,rbp
    0x20e43cd: call   1ec4ef0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20e43d2: mov    rdi,rbx
    0x20e43d5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20e4080);
}

// XP2 pending 0x20e43e0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(const GameCore::AI::GameRequirementSetAnalyzer & rhs) {
    /* XP2 assembly
    0x20e43e0: push   r15
    0x20e43e2: push   r14
    0x20e43e4: push   rbx
    0x20e43e5: mov    r15,rsi
    0x20e43e8: mov    rbx,rdi
    0x20e43eb: mov    DWORD PTR [rbx],0x0
    0x20e43f1: lea    r14,[rbx+0x8]
    0x20e43f5: mov    rdi,r14
    0x20e43f8: call   1e762f0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20e43fd: mov    rdi,rbx
    0x20e4400: mov    rsi,r15
    0x20e4403: call   1faa660 <GameCore::AI::GameRequirementSetAnalyzer::operator=(GameCore::AI::GameRequirementSetAnalyzer const&)@plt>
    0x20e4408: pop    rbx
    0x20e4409: pop    r14
    0x20e440b: pop    r15
    0x20e440d: ret
    0x20e440e: mov    rbx,rax
    0x20e4411: mov    rdi,r14
    0x20e4414: call   1ec4ef0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20e4419: mov    rdi,rbx
    0x20e441c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20e43e0);
}

// XP2 pending 0x20e4430
GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs) {
    /* XP2 assembly
    0x20e4430: push   r15
    0x20e4432: push   r14
    0x20e4434: push   r13
    0x20e4436: push   r12
    0x20e4438: push   rbx
    0x20e4439: mov    r12,rsi
    0x20e443c: mov    r14,rdi
    0x20e443f: mov    eax,DWORD PTR [r12]
    0x20e4443: mov    DWORD PTR [r14],eax
    0x20e4446: lea    r15,[r14+0x8]
    0x20e444a: add    r12,0x8
    0x20e444e: mov    rdi,r12
    0x20e4451: call   1faf4a0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20e4456: mov    esi,eax
    0x20e4458: mov    rdi,r15
    0x20e445b: call   1ee5280 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20e4460: mov    rdi,r12
    0x20e4463: call   1e73390 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20e4468: mov    rbx,rax
    0x20e446b: mov    rdi,r12
    0x20e446e: call   1efc7f0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20e4473: mov    r12,rax
    0x20e4476: cmp    rbx,r12
    0x20e4479: je     20e44a9
    0x20e447b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20e4480: mov    rdi,r15
    0x20e4483: call   1fa35a0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20e4488: mov    r13,rax
    0x20e448b: mov    rdi,QWORD PTR [rbx]
    0x20e448e: mov    QWORD PTR [r13+0x0],rdi
    0x20e4492: mov    rax,QWORD PTR [rdi]
    0x20e4495: mov    rsi,QWORD PTR [rbx+0x8]
    0x20e4499: call   QWORD PTR [rax+0x10]
    0x20e449c: mov    QWORD PTR [r13+0x8],rax
    0x20e44a0: add    rbx,0x18
    0x20e44a4: cmp    rbx,r12
    0x20e44a7: jne    20e4480
    0x20e44a9: mov    rax,r14
    0x20e44ac: pop    rbx
    0x20e44ad: pop    r12
    0x20e44af: pop    r13
    0x20e44b1: pop    r14
    0x20e44b3: pop    r15
    0x20e44b5: ret
    */
    xp2::unimplemented(0x20e4430);
}

// XP2 pending 0x20e44c0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(GameCore::AI::GameRequirementSetAnalyzer && rhs) {
    /* XP2 assembly
    0x20e44c0: push   r15
    0x20e44c2: push   r14
    0x20e44c4: push   rbx
    0x20e44c5: mov    r15,rsi
    0x20e44c8: mov    rbx,rdi
    0x20e44cb: mov    DWORD PTR [rbx],0x0
    0x20e44d1: lea    r14,[rbx+0x8]
    0x20e44d5: mov    rdi,r14
    0x20e44d8: call   1e762f0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20e44dd: mov    rdi,rbx
    0x20e44e0: mov    rsi,r15
    0x20e44e3: call   1f7ab70 <GameCore::AI::GameRequirementSetAnalyzer::operator=(GameCore::AI::GameRequirementSetAnalyzer&&)@plt>
    0x20e44e8: pop    rbx
    0x20e44e9: pop    r14
    0x20e44eb: pop    r15
    0x20e44ed: ret
    0x20e44ee: mov    rbx,rax
    0x20e44f1: mov    rdi,r14
    0x20e44f4: call   1ec4ef0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20e44f9: mov    rdi,rbx
    0x20e44fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20e44c0);
}

// XP2 pending 0x20e4510
GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs) {
    /* XP2 assembly
    0x20e4510: push   rbx
    0x20e4511: mov    rbx,rdi
    0x20e4514: mov    eax,DWORD PTR [rsi]
    0x20e4516: mov    DWORD PTR [rbx],eax
    0x20e4518: add    rsi,0x8
    0x20e451c: lea    rdi,[rbx+0x8]
    0x20e4520: call   1f0a400 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x20e4525: mov    rax,rbx
    0x20e4528: pop    rbx
    0x20e4529: ret
    */
    xp2::unimplemented(0x20e4510);
}

// XP2 pending 0x20e4530
GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer() {
    /* XP2 assembly
    0x20e4530: push   r15
    0x20e4532: push   r14
    0x20e4534: push   rbx
    0x20e4535: mov    r14,rdi
    0x20e4538: add    r14,0x8
    0x20e453c: mov    rdi,r14
    0x20e453f: call   1f751d0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20e4544: mov    rbx,rax
    0x20e4547: mov    rdi,r14
    0x20e454a: call   1eb3640 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20e454f: mov    r15,rax
    0x20e4552: cmp    rbx,r15
    0x20e4555: je     20e4580
    0x20e4557: nop    WORD PTR [rax+rax*1+0x0]
    0x20e4560: mov    rdi,QWORD PTR [rbx+0x8]
    0x20e4564: test   rdi,rdi
    0x20e4567: je     20e456f
    0x20e4569: mov    rax,QWORD PTR [rdi]
    0x20e456c: call   QWORD PTR [rax+0x8]
    0x20e456f: mov    QWORD PTR [rbx+0x8],0x0
    0x20e4577: add    rbx,0x18
    0x20e457b: cmp    r15,rbx
    0x20e457e: jne    20e4560
    0x20e4580: mov    rdi,r14
    0x20e4583: pop    rbx
    0x20e4584: pop    r14
    0x20e4586: pop    r15
    0x20e4588: jmp    1ec4ef0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20e4530);
}

// XP2 pending 0x20e4590
bool GameRequirementSetAnalyzer::MeetsRequirements(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20e4590: push   rbp
    0x20e4591: push   r15
    0x20e4593: push   r14
    0x20e4595: push   r13
    0x20e4597: push   r12
    0x20e4599: push   rbx
    0x20e459a: push   rax
    0x20e459b: mov    r15,rdx
    0x20e459e: mov    r12,rsi
    0x20e45a1: mov    r13,rdi
    0x20e45a4: cmp    DWORD PTR [r13+0x0],0x1
    0x20e45a9: setne  r14b
    0x20e45ad: lea    rbx,[r13+0x8]
    0x20e45b1: mov    rdi,rbx
    0x20e45b4: call   1e73390 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20e45b9: mov    rbp,rax
    0x20e45bc: mov    rdi,rbx
    0x20e45bf: call   1efc7f0 <Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20e45c4: mov    rbx,rax
    0x20e45c7: cmp    rbp,rbx
    0x20e45ca: je     20e463c
    0x20e45cc: mov    DWORD PTR [rsp+0x4],r14d
    0x20e45d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20e45e0: cmp    BYTE PTR [rbp+0x10],0x0
    0x20e45e4: setne  r14b
    0x20e45e8: mov    rdi,QWORD PTR [rbp+0x0]
    0x20e45ec: mov    rdx,QWORD PTR [rbp+0x8]
    0x20e45f0: mov    rax,QWORD PTR [rdi]
    0x20e45f3: mov    rsi,r12
    0x20e45f6: mov    rcx,r15
    0x20e45f9: call   QWORD PTR [rax+0x8]
    0x20e45fc: xor    al,r14b
    0x20e45ff: mov    eax,DWORD PTR [r13+0x0]
    0x20e4603: je     20e4620
    0x20e4605: cmp    eax,0x1
    0x20e4608: je     20e4639
    0x20e460a: cmp    eax,0x2
    0x20e460d: jne    20e4624
    0x20e460f: jmp    20e4634
    0x20e4611: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20e4620: test   eax,eax
    0x20e4622: je     20e4634
    0x20e4624: add    rbp,0x18
    0x20e4628: cmp    rbx,rbp
    0x20e462b: jne    20e45e0
    0x20e462d: mov    r14d,DWORD PTR [rsp+0x4]
    0x20e4632: jmp    20e463c
    0x20e4634: xor    r14d,r14d
    0x20e4637: jmp    20e463c
    0x20e4639: mov    r14b,0x1
    0x20e463c: mov    eax,r14d
    0x20e463f: add    rsp,0x8
    0x20e4643: pop    rbx
    0x20e4644: pop    r12
    0x20e4646: pop    r13
    0x20e4648: pop    r14
    0x20e464a: pop    r15
    0x20e464c: pop    rbp
    0x20e464d: ret
    */
    xp2::unimplemented(0x20e4590);
}

// XP2 pending 0x20eb0a0
GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo() {
    /* XP2 assembly
    0x20eb0a0: xorps  xmm0,xmm0
    0x20eb0a3: movups XMMWORD PTR [rdi],xmm0
    0x20eb0a6: mov    BYTE PTR [rdi+0x10],0x0
    0x20eb0aa: ret
    */
    xp2::unimplemented(0x20eb0a0);
}

} // namespace xp2::GameCore::AI
