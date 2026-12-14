#include "xp2/GameCore/Quests/Manager.hpp"

namespace xp2::GameCore::Quests {

// XP2 pending 0x26a6f10
GameCore::Quests::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x26a6f10: push   rbp
    0x26a6f11: push   r14
    0x26a6f13: push   rbx
    0x26a6f14: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26a6f19: mov    ebp,eax
    0x26a6f1b: lea    rdx,[rip+0x85c3b9]        # 2f032db <typeinfo name for GameCore::Quests::Manager+0x1b>
    0x26a6f22: mov    edi,0x178
    0x26a6f27: mov    ecx,0x6b
    0x26a6f2c: mov    r8d,0x33
    0x26a6f32: xor    r9d,r9d
    0x26a6f35: mov    esi,ebp
    0x26a6f37: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x26a6f3c: mov    rbx,rax
    0x26a6f3f: mov    rdi,rbx
    0x26a6f42: call   1e8d3b0 <GameCore::Quests::Manager::Manager()@plt>
    0x26a6f47: mov    rax,rbx
    0x26a6f4a: pop    rbx
    0x26a6f4b: pop    r14
    0x26a6f4d: pop    rbp
    0x26a6f4e: ret
    0x26a6f4f: mov    r14,rax
    0x26a6f52: lea    rdx,[rip+0x85c382]        # 2f032db <typeinfo name for GameCore::Quests::Manager+0x1b>
    0x26a6f59: mov    ecx,0x6b
    0x26a6f5e: mov    r8d,0x33
    0x26a6f64: xor    r9d,r9d
    0x26a6f67: mov    rdi,rbx
    0x26a6f6a: mov    esi,ebp
    0x26a6f6c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26a6f71: mov    rdi,r14
    0x26a6f74: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26a6f10);
}

// XP2 pending 0x26a71e0
// XP2 pending 0x26a7260
Manager::~Manager() {
    /* XP2 assembly
    0x26a71e0: push   rbx
    0x26a71e1: mov    rbx,rdi
    0x26a71e4: mov    rax,QWORD PTR [rip+0x1477d2d]        # 3b1ef18 <vtable for GameCore::Quests::Manager+0x6c278>
    0x26a71eb: add    rax,0x10
    0x26a71ef: mov    QWORD PTR [rbx],rax
    0x26a71f2: lea    rdi,[rbx+0x168]
    0x26a71f9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26a71fe: lea    rdi,[rbx+0x158]
    0x26a7205: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26a720a: lea    rdi,[rbx+0x148]
    0x26a7211: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26a7216: lea    rdi,[rbx+0x128]
    0x26a721d: call   1e97f30 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::~IndexList()@plt>
    0x26a7222: lea    rdi,[rbx+0xf8]
    0x26a7229: call   1efafe0 <FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager>::~FAutoVariable()@plt>
    0x26a722e: lea    rdi,[rbx+0xc8]
    0x26a7235: call   1efafe0 <FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager>::~FAutoVariable()@plt>
    0x26a723a: lea    rdi,[rbx+0xb0]
    0x26a7241: call   1e24480 <FAutoVariable<int, GameCore::Quests::Manager>::~FAutoVariable()@plt>
    0x26a7246: lea    rdi,[rbx+0x18]
    0x26a724a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26a724f: mov    rdi,rbx
    0x26a7252: pop    rbx
    0x26a7253: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x26a7260: push   rbx
    0x26a7261: mov    rbx,rdi
    0x26a7264: call   1ef37d0 <GameCore::Quests::Manager::~Manager()@plt>
    0x26a7269: mov    rdi,rbx
    0x26a726c: pop    rbx
    0x26a726d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26a71e0);
}

// XP2 pending 0x26a78c0
void Manager::GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    /* XP2 assembly
    0x26a78c0: push   rbp
    0x26a78c1: push   r15
    0x26a78c3: push   r14
    0x26a78c5: push   r13
    0x26a78c7: push   r12
    0x26a78c9: push   rbx
    0x26a78ca: push   rax
    0x26a78cb: mov    r12d,ecx
    0x26a78ce: mov    r13d,edx
    0x26a78d1: mov    ebp,esi
    0x26a78d3: mov    r15,rdi
    0x26a78d6: lea    rsi,[rip+0x755475]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26a78dd: mov    QWORD PTR [rsp],r8
    0x26a78e1: mov    rdi,r8
    0x26a78e4: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26a78e9: lea    r14,[r15+0xd8]
    0x26a78f0: mov    rdi,r14
    0x26a78f3: call   1f70b50 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::begin() const@plt>
    0x26a78f8: mov    rbx,rax
    0x26a78fb: mov    rdi,r14
    0x26a78fe: call   1eaccb0 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::end() const@plt>
    0x26a7903: cmp    rbx,rax
    0x26a7906: je     26a7939
    0x26a7908: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a7910: cmp    DWORD PTR [rbx],0x1
    0x26a7913: jne    26a7930
    0x26a7915: cmp    DWORD PTR [rbx+0x8],ebp
    0x26a7918: jne    26a7930
    0x26a791a: cmp    DWORD PTR [rbx+0x4],r13d
    0x26a791e: jne    26a7930
    0x26a7920: cmp    DWORD PTR [rbx+0xc],r12d
    0x26a7924: je     26a7948
    0x26a7926: cs nop WORD PTR [rax+rax*1+0x0]
    0x26a7930: add    rbx,0x24
    0x26a7934: cmp    rax,rbx
    0x26a7937: jne    26a7910
    0x26a7939: add    rsp,0x8
    0x26a793d: pop    rbx
    0x26a793e: pop    r12
    0x26a7940: pop    r13
    0x26a7942: pop    r14
    0x26a7944: pop    r15
    0x26a7946: pop    rbp
    0x26a7947: ret
    0x26a7948: add    r15,0x128
    0x26a794f: mov    rdi,r15
    0x26a7952: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7957: mov    rdi,rax
    0x26a795a: call   1f8a820 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26a795f: mov    rbp,rax
    0x26a7962: mov    rdi,r15
    0x26a7965: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a796a: mov    rdi,rax
    0x26a796d: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7972: mov    rdi,rbp
    0x26a7975: mov    rsi,rax
    0x26a7978: mov    edx,r12d
    0x26a797b: call   26a79c0 <std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const* eastl::find_if<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_0>(std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_0)>
    0x26a7980: mov    rbp,rax
    0x26a7983: mov    rdi,r15
    0x26a7986: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a798b: mov    rdi,rax
    0x26a798e: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7993: cmp    rbp,rax
    0x26a7996: je     26a7939
    0x26a7998: mov    rdi,QWORD PTR [rbp+0x0]
    0x26a799c: test   rdi,rdi
    0x26a799f: je     26a7939
    0x26a79a1: mov    rax,QWORD PTR [rdi]
    0x26a79a4: mov    rax,QWORD PTR [rax+0x18]
    0x26a79a8: mov    rsi,rbx
    0x26a79ab: mov    rdx,QWORD PTR [rsp]
    0x26a79af: add    rsp,0x8
    0x26a79b3: pop    rbx
    0x26a79b4: pop    r12
    0x26a79b6: pop    r13
    0x26a79b8: pop    r14
    0x26a79ba: pop    r15
    0x26a79bc: pop    rbp
    0x26a79bd: jmp    rax
    */
    xp2::unimplemented(0x26a78c0);
}

// XP2 pending 0x26a7a10
void Manager::GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    /* XP2 assembly
    0x26a7a10: push   rbp
    0x26a7a11: push   r15
    0x26a7a13: push   r14
    0x26a7a15: push   r13
    0x26a7a17: push   r12
    0x26a7a19: push   rbx
    0x26a7a1a: push   rax
    0x26a7a1b: mov    r12d,ecx
    0x26a7a1e: mov    r13d,edx
    0x26a7a21: mov    ebp,esi
    0x26a7a23: mov    r15,rdi
    0x26a7a26: lea    rsi,[rip+0x755325]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26a7a2d: mov    QWORD PTR [rsp],r8
    0x26a7a31: mov    rdi,r8
    0x26a7a34: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26a7a39: lea    r14,[r15+0xd8]
    0x26a7a40: mov    rdi,r14
    0x26a7a43: call   1f70b50 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::begin() const@plt>
    0x26a7a48: mov    rbx,rax
    0x26a7a4b: mov    rdi,r14
    0x26a7a4e: call   1eaccb0 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::end() const@plt>
    0x26a7a53: cmp    rbx,rax
    0x26a7a56: je     26a7a89
    0x26a7a58: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a7a60: cmp    DWORD PTR [rbx],0x1
    0x26a7a63: jne    26a7a80
    0x26a7a65: cmp    DWORD PTR [rbx+0x8],ebp
    0x26a7a68: jne    26a7a80
    0x26a7a6a: cmp    DWORD PTR [rbx+0x4],r13d
    0x26a7a6e: jne    26a7a80
    0x26a7a70: cmp    DWORD PTR [rbx+0xc],r12d
    0x26a7a74: je     26a7a98
    0x26a7a76: cs nop WORD PTR [rax+rax*1+0x0]
    0x26a7a80: add    rbx,0x24
    0x26a7a84: cmp    rax,rbx
    0x26a7a87: jne    26a7a60
    0x26a7a89: add    rsp,0x8
    0x26a7a8d: pop    rbx
    0x26a7a8e: pop    r12
    0x26a7a90: pop    r13
    0x26a7a92: pop    r14
    0x26a7a94: pop    r15
    0x26a7a96: pop    rbp
    0x26a7a97: ret
    0x26a7a98: add    r15,0x128
    0x26a7a9f: mov    rdi,r15
    0x26a7aa2: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7aa7: mov    rdi,rax
    0x26a7aaa: call   1f8a820 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26a7aaf: mov    rbp,rax
    0x26a7ab2: mov    rdi,r15
    0x26a7ab5: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7aba: mov    rdi,rax
    0x26a7abd: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7ac2: mov    rdi,rbp
    0x26a7ac5: mov    rsi,rax
    0x26a7ac8: mov    edx,r12d
    0x26a7acb: call   26a7b10 <std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const* eastl::find_if<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_1>(std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_1)>
    0x26a7ad0: mov    rbp,rax
    0x26a7ad3: mov    rdi,r15
    0x26a7ad6: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7adb: mov    rdi,rax
    0x26a7ade: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7ae3: cmp    rbp,rax
    0x26a7ae6: je     26a7a89
    0x26a7ae8: mov    rdi,QWORD PTR [rbp+0x0]
    0x26a7aec: test   rdi,rdi
    0x26a7aef: je     26a7a89
    0x26a7af1: mov    rax,QWORD PTR [rdi]
    0x26a7af4: mov    rax,QWORD PTR [rax+0x20]
    0x26a7af8: mov    rsi,rbx
    0x26a7afb: mov    rdx,QWORD PTR [rsp]
    0x26a7aff: add    rsp,0x8
    0x26a7b03: pop    rbx
    0x26a7b04: pop    r12
    0x26a7b06: pop    r13
    0x26a7b08: pop    r14
    0x26a7b0a: pop    r15
    0x26a7b0c: pop    rbp
    0x26a7b0d: jmp    rax
    */
    xp2::unimplemented(0x26a7a10);
}

// XP2 pending 0x26a7b60
void Manager::GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    /* XP2 assembly
    0x26a7b60: push   rbp
    0x26a7b61: push   r15
    0x26a7b63: push   r14
    0x26a7b65: push   r13
    0x26a7b67: push   r12
    0x26a7b69: push   rbx
    0x26a7b6a: push   rax
    0x26a7b6b: mov    r12d,ecx
    0x26a7b6e: mov    r13d,edx
    0x26a7b71: mov    ebp,esi
    0x26a7b73: mov    r15,rdi
    0x26a7b76: lea    rsi,[rip+0x7551d5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26a7b7d: mov    QWORD PTR [rsp],r8
    0x26a7b81: mov    rdi,r8
    0x26a7b84: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26a7b89: lea    r14,[r15+0xd8]
    0x26a7b90: mov    rdi,r14
    0x26a7b93: call   1f70b50 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::begin() const@plt>
    0x26a7b98: mov    rbx,rax
    0x26a7b9b: mov    rdi,r14
    0x26a7b9e: call   1eaccb0 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::end() const@plt>
    0x26a7ba3: cmp    rbx,rax
    0x26a7ba6: je     26a7bd9
    0x26a7ba8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a7bb0: cmp    DWORD PTR [rbx],0x1
    0x26a7bb3: jne    26a7bd0
    0x26a7bb5: cmp    DWORD PTR [rbx+0x8],ebp
    0x26a7bb8: jne    26a7bd0
    0x26a7bba: cmp    DWORD PTR [rbx+0x4],r13d
    0x26a7bbe: jne    26a7bd0
    0x26a7bc0: cmp    DWORD PTR [rbx+0xc],r12d
    0x26a7bc4: je     26a7be8
    0x26a7bc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26a7bd0: add    rbx,0x24
    0x26a7bd4: cmp    rax,rbx
    0x26a7bd7: jne    26a7bb0
    0x26a7bd9: add    rsp,0x8
    0x26a7bdd: pop    rbx
    0x26a7bde: pop    r12
    0x26a7be0: pop    r13
    0x26a7be2: pop    r14
    0x26a7be4: pop    r15
    0x26a7be6: pop    rbp
    0x26a7be7: ret
    0x26a7be8: add    r15,0x128
    0x26a7bef: mov    rdi,r15
    0x26a7bf2: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7bf7: mov    rdi,rax
    0x26a7bfa: call   1f8a820 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26a7bff: mov    rbp,rax
    0x26a7c02: mov    rdi,r15
    0x26a7c05: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7c0a: mov    rdi,rax
    0x26a7c0d: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7c12: mov    rdi,rbp
    0x26a7c15: mov    rsi,rax
    0x26a7c18: mov    edx,r12d
    0x26a7c1b: call   26a7c60 <std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const* eastl::find_if<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_2>(std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_2)>
    0x26a7c20: mov    rbp,rax
    0x26a7c23: mov    rdi,r15
    0x26a7c26: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7c2b: mov    rdi,rax
    0x26a7c2e: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7c33: cmp    rbp,rax
    0x26a7c36: je     26a7bd9
    0x26a7c38: mov    rdi,QWORD PTR [rbp+0x0]
    0x26a7c3c: test   rdi,rdi
    0x26a7c3f: je     26a7bd9
    0x26a7c41: mov    rax,QWORD PTR [rdi]
    0x26a7c44: mov    rax,QWORD PTR [rax+0x28]
    0x26a7c48: mov    rsi,rbx
    0x26a7c4b: mov    rdx,QWORD PTR [rsp]
    0x26a7c4f: add    rsp,0x8
    0x26a7c53: pop    rbx
    0x26a7c54: pop    r12
    0x26a7c56: pop    r13
    0x26a7c58: pop    r14
    0x26a7c5a: pop    r15
    0x26a7c5c: pop    rbp
    0x26a7c5d: jmp    rax
    */
    xp2::unimplemented(0x26a7b60);
}

} // namespace xp2::GameCore::Quests
