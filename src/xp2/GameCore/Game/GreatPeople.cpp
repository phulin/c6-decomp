#include "xp2/GameCore/Game/GreatPeople.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x29ce810
// XP2 pending 0x29ce8a0
GreatPeople::~GreatPeople() {
    /* XP2 assembly
    0x29ce810: push   rbx
    0x29ce811: mov    rbx,rdi
    0x29ce814: mov    rax,QWORD PTR [rip+0x114a45d]        # 3b18c78 <vtable for GameCore::Game::GreatPeople+0x49328>
    0x29ce81b: add    rax,0x10
    0x29ce81f: mov    QWORD PTR [rbx],rax
    0x29ce822: lea    rdi,[rbx+0x1a8]
    0x29ce829: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ce82e: lea    rdi,[rbx+0x198]
    0x29ce835: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ce83a: lea    rdi,[rbx+0x188]
    0x29ce841: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ce846: lea    rdi,[rbx+0x158]
    0x29ce84d: call   1f53c30 <FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::GuaranteeEntry, eastl::allocator>, GameCore::Game::GreatPeople>::~FAutoVariable()@plt>
    0x29ce852: lea    rdi,[rbx+0x128]
    0x29ce859: call   1ee99c0 <FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::RejectionEntry, eastl::allocator>, GameCore::Game::GreatPeople>::~FAutoVariable()@plt>
    0x29ce85e: lea    rdi,[rbx+0xf8]
    0x29ce865: call   1e9ab10 <FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>, GameCore::Game::GreatPeople>::~FAutoVariable()@plt>
    0x29ce86a: lea    rdi,[rbx+0xc8]
    0x29ce871: call   1e9ab10 <FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>, GameCore::Game::GreatPeople>::~FAutoVariable()@plt>
    0x29ce876: lea    rdi,[rbx+0xb0]
    0x29ce87d: call   1f88670 <FAutoVariable<bool, GameCore::Game::GreatPeople>::~FAutoVariable()@plt>
    0x29ce882: lea    rdi,[rbx+0x18]
    0x29ce886: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x29ce88b: mov    rdi,rbx
    0x29ce88e: pop    rbx
    0x29ce88f: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x29ce8a0: push   rbx
    0x29ce8a1: mov    rbx,rdi
    0x29ce8a4: call   1fb4e30 <GameCore::Game::GreatPeople::~GreatPeople()@plt>
    0x29ce8a9: mov    rdi,rbx
    0x29ce8ac: pop    rbx
    0x29ce8ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ce810);
}

// XP2 pending 0x29ceaa0
void GreatPeople::InitializeLogging() const {
    /* XP2 assembly
    0x29ceaa0: push   r15
    0x29ceaa2: push   r14
    0x29ceaa4: push   rbx
    0x29ceaa5: sub    rsp,0x10
    0x29ceaa9: lea    rsi,[rip+0x57b6be]        # 2f4a16e <typeinfo name for GameCore::Game::GreatPeople+0xb0e>
    0x29ceab0: lea    r14,[rsp+0x8]
    0x29ceab5: mov    rdi,r14
    0x29ceab8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29ceabd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29ceac2: mov    rbx,rax
    0x29ceac5: mov    rax,QWORD PTR [rbx]
    0x29ceac8: mov    r15,QWORD PTR [rax+0x40]
    0x29ceacc: mov    rdi,r14
    0x29ceacf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29cead4: lea    rdx,[rip+0x57b719]        # 2f4a1f4 <typeinfo name for GameCore::Game::GreatPeople+0xb94>
    0x29ceadb: mov    esi,0xcfaa18f0
    0x29ceae0: xor    ecx,ecx
    0x29ceae2: mov    rdi,rbx
    0x29ceae5: mov    r8,rax
    0x29ceae8: call   r15
    0x29ceaeb: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29ceaf0: mov    rcx,QWORD PTR [rax]
    0x29ceaf3: mov    esi,0xcfaa18f0
    0x29ceaf8: mov    edx,0x1
    0x29ceafd: mov    rdi,rax
    0x29ceb00: call   QWORD PTR [rcx+0x28]
    0x29ceb03: lea    rdi,[rsp+0x8]
    0x29ceb08: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29ceb0d: add    rsp,0x10
    0x29ceb11: pop    rbx
    0x29ceb12: pop    r14
    0x29ceb14: pop    r15
    0x29ceb16: ret
    0x29ceb17: mov    rbx,rax
    0x29ceb1a: lea    rdi,[rsp+0x8]
    0x29ceb1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29ceb24: mov    rdi,rbx
    0x29ceb27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ceaa0);
}

// XP2 pending 0x29d0d70
void GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const {
    /* XP2 assembly
    0x29d0d70: push   rbp
    0x29d0d71: push   r15
    0x29d0d73: push   r14
    0x29d0d75: push   rbx
    0x29d0d76: push   rax
    0x29d0d77: mov    rbx,rcx
    0x29d0d7a: mov    ebp,edx
    0x29d0d7c: mov    r14d,esi
    0x29d0d7f: mov    r15,rdi
    0x29d0d82: mov    rdi,rbx
    0x29d0d85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x29d0d8a: cmp    ebp,0xffffffff
    0x29d0d8d: je     29d0d9f
    0x29d0d8f: mov    rdi,r15
    0x29d0d92: mov    esi,r14d
    0x29d0d95: mov    edx,ebp
    0x29d0d97: mov    rcx,rbx
    0x29d0d9a: call   1e09d60 <GameCore::Game::GreatPeople::CanEverEarnIndividual(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>*) const@plt>
    0x29d0d9f: add    rsp,0x8
    0x29d0da3: pop    rbx
    0x29d0da4: pop    r14
    0x29d0da6: pop    r15
    0x29d0da8: pop    rbp
    0x29d0da9: ret
    */
    xp2::unimplemented(0x29d0d70);
}

// XP2 pending 0x29d0e10
void GreatPeople::GetActionNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const {
    /* XP2 assembly
    0x29d0e10: push   rbp
    0x29d0e11: push   r15
    0x29d0e13: push   r14
    0x29d0e15: push   r12
    0x29d0e17: push   rbx
    0x29d0e18: sub    rsp,0x80
    0x29d0e1f: mov    r14d,ecx
    0x29d0e22: mov    r15,rdx
    0x29d0e25: mov    ebp,esi
    0x29d0e27: lea    rsi,[rip+0x42bf24]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d0e2e: mov    rdi,r15
    0x29d0e31: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d0e36: cmp    ebp,0xffffffff
    0x29d0e39: je     29d0e9d
    0x29d0e3b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29d0e40: mov    rbx,rax
    0x29d0e43: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29d0e48: mov    rdi,rax
    0x29d0e4b: mov    esi,ebp
    0x29d0e4d: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x29d0e52: mov    r12,rax
    0x29d0e55: test   rbx,rbx
    0x29d0e58: je     29d0e9d
    0x29d0e5a: test   r12,r12
    0x29d0e5d: je     29d0e9d
    0x29d0e5f: mov    rdi,r12
    0x29d0e62: call   1eec530 <GameCore::Definition::GreatPersonIndividual::GetActionNameTextOverride() const@plt>
    0x29d0e67: test   rax,rax
    0x29d0e6a: je     29d0ead
    0x29d0e6c: mov    rdi,r12
    0x29d0e6f: call   1eec530 <GameCore::Definition::GreatPersonIndividual::GetActionNameTextOverride() const@plt>
    0x29d0e74: mov    rbx,rsp
    0x29d0e77: mov    rdi,rbx
    0x29d0e7a: mov    rsi,rax
    0x29d0e7d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d0e82: mov    rdi,rbx
    0x29d0e85: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d0e8a: mov    rdi,r15
    0x29d0e8d: mov    rsi,rax
    0x29d0e90: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d0e95: mov    rdi,rsp
    0x29d0e98: call   1e2f960 <Localization::String::~String()@plt>
    0x29d0e9d: add    rsp,0x80
    0x29d0ea4: pop    rbx
    0x29d0ea5: pop    r12
    0x29d0ea7: pop    r14
    0x29d0ea9: pop    r15
    0x29d0eab: pop    rbp
    0x29d0eac: ret
    0x29d0ead: mov    rdi,r12
    0x29d0eb0: call   1e2cc40 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonClassReference() const@plt>
    0x29d0eb5: test   rax,rax
    0x29d0eb8: je     29d0e9d
    0x29d0eba: mov    rdi,rax
    0x29d0ebd: call   1e96dc0 <GameCore::Definition::GreatPersonClass::GetUnitReference() const@plt>
    0x29d0ec2: test   rax,rax
    0x29d0ec5: je     29d0e9d
    0x29d0ec7: mov    rdi,rax
    0x29d0eca: call   1e51890 <GameCore::Definition::Unit::IsFoundReligion() const@plt>
    0x29d0ecf: test   al,al
    0x29d0ed1: je     29d0efa
    0x29d0ed3: lea    rsi,[rip+0x578aa1]        # 2f4997b <typeinfo name for GameCore::Game::GreatPeople+0x31b>
    0x29d0eda: mov    rbx,rsp
    0x29d0edd: mov    rdi,rbx
    0x29d0ee0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d0ee5: mov    rdi,rbx
    0x29d0ee8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d0eed: mov    rdi,r15
    0x29d0ef0: mov    rsi,rax
    0x29d0ef3: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d0ef8: jmp    29d0e95
    0x29d0efa: mov    rdi,r12
    0x29d0efd: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x29d0f02: mov    rdi,rax
    0x29d0f05: call   1e2dc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::GetCount() const@plt>
    0x29d0f0a: test   eax,eax
    0x29d0f0c: je     29d0f54
    0x29d0f0e: test   r14b,r14b
    0x29d0f11: jne    29d0f2a
    0x29d0f13: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x29d0f18: mov    rdi,rax
    0x29d0f1b: mov    esi,ebp
    0x29d0f1d: call   1f25460 <GameCore::Game::Culture::CanAddGreatWork(GameCore::GreatPersonIndividualTypes) const@plt>
    0x29d0f22: test   al,al
    0x29d0f24: je     29d0e9d
    0x29d0f2a: lea    rsi,[rip+0x578a75]        # 2f499a6 <typeinfo name for GameCore::Game::GreatPeople+0x346>
    0x29d0f31: mov    rbx,rsp
    0x29d0f34: mov    rdi,rbx
    0x29d0f37: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d0f3c: mov    rdi,rbx
    0x29d0f3f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d0f44: mov    rdi,r15
    0x29d0f47: mov    rsi,rax
    0x29d0f4a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d0f4f: jmp    29d0e95
    0x29d0f54: mov    rdi,r12
    0x29d0f57: call   1f0b880 <GameCore::Definition::GreatPersonIndividual::GetActionCharges() const@plt>
    0x29d0f5c: test   eax,eax
    0x29d0f5e: jle    29d0e9d
    0x29d0f64: lea    rsi,[rip+0x578a69]        # 2f499d4 <typeinfo name for GameCore::Game::GreatPeople+0x374>
    0x29d0f6b: mov    rbx,rsp
    0x29d0f6e: mov    rdi,rbx
    0x29d0f71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d0f76: mov    rdi,rbx
    0x29d0f79: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d0f7e: mov    rdi,r15
    0x29d0f81: mov    rsi,rax
    0x29d0f84: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d0f89: jmp    29d0e95
    0x29d0f8e: jmp    29d0f94
    0x29d0f90: jmp    29d0f94
    0x29d0f92: jmp    29d0f94
    0x29d0f94: mov    rbx,rax
    0x29d0f97: mov    rdi,rsp
    0x29d0f9a: call   1e2f960 <Localization::String::~String()@plt>
    0x29d0f9f: mov    rdi,rbx
    0x29d0fa2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29d0e10);
}

// XP2 pending 0x29d0fb0
void GreatPeople::GetActionUsageText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const {
    /* XP2 assembly
    0x29d0fb0: push   rbp
    0x29d0fb1: push   r15
    0x29d0fb3: push   r14
    0x29d0fb5: push   r12
    0x29d0fb7: push   rbx
    0x29d0fb8: sub    rsp,0x90
    0x29d0fbf: mov    r12d,ecx
    0x29d0fc2: mov    r15,rdx
    0x29d0fc5: mov    ebp,esi
    0x29d0fc7: lea    rsi,[rip+0x42bd84]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d0fce: mov    rdi,r15
    0x29d0fd1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d0fd6: cmp    ebp,0xffffffff
    0x29d0fd9: je     29d10b9
    0x29d0fdf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29d0fe4: mov    rbx,rax
    0x29d0fe7: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29d0fec: mov    rdi,rax
    0x29d0fef: mov    esi,ebp
    0x29d0ff1: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x29d0ff6: mov    r14,rax
    0x29d0ff9: test   rbx,rbx
    0x29d0ffc: je     29d10b9
    0x29d1002: test   r14,r14
    0x29d1005: je     29d10b9
    0x29d100b: mov    rdi,r14
    0x29d100e: call   1e2cc40 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonClassReference() const@plt>
    0x29d1013: test   rax,rax
    0x29d1016: je     29d10b9
    0x29d101c: mov    rdi,rax
    0x29d101f: call   1e96dc0 <GameCore::Definition::GreatPersonClass::GetUnitReference() const@plt>
    0x29d1024: test   rax,rax
    0x29d1027: je     29d10b9
    0x29d102d: mov    rdi,rax
    0x29d1030: call   1e51890 <GameCore::Definition::Unit::IsFoundReligion() const@plt>
    0x29d1035: test   al,al
    0x29d1037: je     29d1060
    0x29d1039: lea    rsi,[rip+0x5789b8]        # 2f499f8 <typeinfo name for GameCore::Game::GreatPeople+0x398>
    0x29d1040: mov    rbx,rsp
    0x29d1043: mov    rdi,rbx
    0x29d1046: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d104b: mov    rdi,rbx
    0x29d104e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1053: mov    rdi,r15
    0x29d1056: mov    rsi,rax
    0x29d1059: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d105e: jmp    29d10b1
    0x29d1060: mov    rdi,r14
    0x29d1063: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x29d1068: mov    rdi,rax
    0x29d106b: call   1e2dc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::GetCount() const@plt>
    0x29d1070: test   eax,eax
    0x29d1072: je     29d10c9
    0x29d1074: test   r12b,r12b
    0x29d1077: jne    29d108c
    0x29d1079: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x29d107e: mov    rdi,rax
    0x29d1081: mov    esi,ebp
    0x29d1083: call   1f25460 <GameCore::Game::Culture::CanAddGreatWork(GameCore::GreatPersonIndividualTypes) const@plt>
    0x29d1088: test   al,al
    0x29d108a: je     29d10b9
    0x29d108c: lea    rsi,[rip+0x578991]        # 2f49a24 <typeinfo name for GameCore::Game::GreatPeople+0x3c4>
    0x29d1093: mov    rbx,rsp
    0x29d1096: mov    rdi,rbx
    0x29d1099: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d109e: mov    rdi,rbx
    0x29d10a1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d10a6: mov    rdi,r15
    0x29d10a9: mov    rsi,rax
    0x29d10ac: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d10b1: mov    rdi,rsp
    0x29d10b4: call   1e2f960 <Localization::String::~String()@plt>
    0x29d10b9: add    rsp,0x90
    0x29d10c0: pop    rbx
    0x29d10c1: pop    r12
    0x29d10c3: pop    r14
    0x29d10c5: pop    r15
    0x29d10c7: pop    rbp
    0x29d10c8: ret
    0x29d10c9: mov    rdi,r14
    0x29d10cc: call   1f0b880 <GameCore::Definition::GreatPersonIndividual::GetActionCharges() const@plt>
    0x29d10d1: test   eax,eax
    0x29d10d3: jle    29d10b9
    0x29d10d5: mov    rdi,r14
    0x29d10d8: call   1ebcba0 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresUnownedTile() const@plt>
    0x29d10dd: test   al,al
    0x29d10df: je     29d112a
    0x29d10e1: lea    rsi,[rip+0x42bc6a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d10e8: mov    rdi,r15
    0x29d10eb: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d10f0: test   al,al
    0x29d10f2: je     29d1103
    0x29d10f4: lea    rsi,[rip+0x45b609]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d10fb: mov    rdi,r15
    0x29d10fe: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1103: lea    rsi,[rip+0x578949]        # 2f49a53 <typeinfo name for GameCore::Game::GreatPeople+0x3f3>
    0x29d110a: mov    rbx,rsp
    0x29d110d: mov    rdi,rbx
    0x29d1110: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1115: mov    rdi,rbx
    0x29d1118: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d111d: mov    rdi,r15
    0x29d1120: mov    rsi,rax
    0x29d1123: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1128: jmp    29d117d
    0x29d112a: mov    rdi,r14
    0x29d112d: call   1e76370 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresOwnedTile() const@plt>
    0x29d1132: test   al,al
    0x29d1134: jne    29d1185
    0x29d1136: lea    rsi,[rip+0x42bc15]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d113d: mov    rdi,r15
    0x29d1140: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1145: test   al,al
    0x29d1147: je     29d1158
    0x29d1149: lea    rsi,[rip+0x45b5b4]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1150: mov    rdi,r15
    0x29d1153: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1158: lea    rsi,[rip+0x578921]        # 2f49a80 <typeinfo name for GameCore::Game::GreatPeople+0x420>
    0x29d115f: mov    rbx,rsp
    0x29d1162: mov    rdi,rbx
    0x29d1165: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d116a: mov    rdi,rbx
    0x29d116d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1172: mov    rdi,r15
    0x29d1175: mov    rsi,rax
    0x29d1178: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d117d: mov    rdi,rsp
    0x29d1180: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1185: mov    rdi,r14
    0x29d1188: call   1e71900 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresEnemyTerritory() const@plt>
    0x29d118d: test   al,al
    0x29d118f: je     29d11e0
    0x29d1191: lea    rsi,[rip+0x42bbba]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1198: mov    rdi,r15
    0x29d119b: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d11a0: test   al,al
    0x29d11a2: je     29d11b3
    0x29d11a4: lea    rsi,[rip+0x45b559]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d11ab: mov    rdi,r15
    0x29d11ae: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d11b3: lea    rsi,[rip+0x5788fc]        # 2f49ab6 <typeinfo name for GameCore::Game::GreatPeople+0x456>
    0x29d11ba: mov    rbx,rsp
    0x29d11bd: mov    rdi,rbx
    0x29d11c0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d11c5: mov    rdi,rbx
    0x29d11c8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d11cd: mov    rdi,r15
    0x29d11d0: mov    rsi,rax
    0x29d11d3: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d11d8: mov    rdi,rsp
    0x29d11db: call   1e2f960 <Localization::String::~String()@plt>
    0x29d11e0: mov    rdi,r14
    0x29d11e3: call   1e151b0 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresNonHostileTerritory() const@plt>
    0x29d11e8: test   al,al
    0x29d11ea: je     29d123b
    0x29d11ec: lea    rsi,[rip+0x42bb5f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d11f3: mov    rdi,r15
    0x29d11f6: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d11fb: test   al,al
    0x29d11fd: je     29d120e
    0x29d11ff: lea    rsi,[rip+0x45b4fe]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1206: mov    rdi,r15
    0x29d1209: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d120e: lea    rsi,[rip+0x5788ce]        # 2f49ae3 <typeinfo name for GameCore::Game::GreatPeople+0x483>
    0x29d1215: mov    rbx,rsp
    0x29d1218: mov    rdi,rbx
    0x29d121b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1220: mov    rdi,rbx
    0x29d1223: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1228: mov    rdi,r15
    0x29d122b: mov    rsi,rax
    0x29d122e: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1233: mov    rdi,rsp
    0x29d1236: call   1e2f960 <Localization::String::~String()@plt>
    0x29d123b: mov    rdi,r14
    0x29d123e: call   1f45e90 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresCityStateTerritory() const@plt>
    0x29d1243: test   al,al
    0x29d1245: je     29d1296
    0x29d1247: lea    rsi,[rip+0x42bb04]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d124e: mov    rdi,r15
    0x29d1251: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1256: test   al,al
    0x29d1258: je     29d1269
    0x29d125a: lea    rsi,[rip+0x45b4a3]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1261: mov    rdi,r15
    0x29d1264: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1269: lea    rsi,[rip+0x5788a5]        # 2f49b15 <typeinfo name for GameCore::Game::GreatPeople+0x4b5>
    0x29d1270: mov    rbx,rsp
    0x29d1273: mov    rdi,rbx
    0x29d1276: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d127b: mov    rdi,rbx
    0x29d127e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1283: mov    rdi,r15
    0x29d1286: mov    rsi,rax
    0x29d1289: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d128e: mov    rdi,rsp
    0x29d1291: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1296: mov    rdi,r14
    0x29d1299: call   1eae710 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresSuzerainTerritory() const@plt>
    0x29d129e: test   al,al
    0x29d12a0: je     29d12f1
    0x29d12a2: lea    rsi,[rip+0x42baa9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d12a9: mov    rdi,r15
    0x29d12ac: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d12b1: test   al,al
    0x29d12b3: je     29d12c4
    0x29d12b5: lea    rsi,[rip+0x45b448]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d12bc: mov    rdi,r15
    0x29d12bf: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d12c4: lea    rsi,[rip+0x57887c]        # 2f49b47 <typeinfo name for GameCore::Game::GreatPeople+0x4e7>
    0x29d12cb: mov    rbx,rsp
    0x29d12ce: mov    rdi,rbx
    0x29d12d1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d12d6: mov    rdi,rbx
    0x29d12d9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d12de: mov    rdi,r15
    0x29d12e1: mov    rsi,rax
    0x29d12e4: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d12e9: mov    rdi,rsp
    0x29d12ec: call   1e2f960 <Localization::String::~String()@plt>
    0x29d12f1: mov    rdi,r14
    0x29d12f4: call   1ecb310 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentBarbarianUnit() const@plt>
    0x29d12f9: test   al,al
    0x29d12fb: je     29d134c
    0x29d12fd: lea    rsi,[rip+0x42ba4e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1304: mov    rdi,r15
    0x29d1307: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d130c: test   al,al
    0x29d130e: je     29d131f
    0x29d1310: lea    rsi,[rip+0x45b3ed]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1317: mov    rdi,r15
    0x29d131a: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d131f: lea    rsi,[rip+0x578851]        # 2f49b77 <typeinfo name for GameCore::Game::GreatPeople+0x517>
    0x29d1326: mov    rbx,rsp
    0x29d1329: mov    rdi,rbx
    0x29d132c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1331: mov    rdi,rbx
    0x29d1334: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1339: mov    rdi,r15
    0x29d133c: mov    rsi,rax
    0x29d133f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1344: mov    rdi,rsp
    0x29d1347: call   1e2f960 <Localization::String::~String()@plt>
    0x29d134c: mov    rdi,r14
    0x29d134f: call   1ef74b0 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentMountain() const@plt>
    0x29d1354: test   al,al
    0x29d1356: je     29d13a7
    0x29d1358: lea    rsi,[rip+0x42b9f3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d135f: mov    rdi,r15
    0x29d1362: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1367: test   al,al
    0x29d1369: je     29d137a
    0x29d136b: lea    rsi,[rip+0x45b392]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1372: mov    rdi,r15
    0x29d1375: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d137a: lea    rsi,[rip+0x57882b]        # 2f49bac <typeinfo name for GameCore::Game::GreatPeople+0x54c>
    0x29d1381: mov    rbx,rsp
    0x29d1384: mov    rdi,rbx
    0x29d1387: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d138c: mov    rdi,rbx
    0x29d138f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1394: mov    rdi,r15
    0x29d1397: mov    rsi,rax
    0x29d139a: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d139f: mov    rdi,rsp
    0x29d13a2: call   1e2f960 <Localization::String::~String()@plt>
    0x29d13a7: mov    rdi,r14
    0x29d13aa: call   1f43a50 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentOwnedTile() const@plt>
    0x29d13af: test   al,al
    0x29d13b1: je     29d1402
    0x29d13b3: lea    rsi,[rip+0x42b998]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d13ba: mov    rdi,r15
    0x29d13bd: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d13c2: test   al,al
    0x29d13c4: je     29d13d5
    0x29d13c6: lea    rsi,[rip+0x45b337]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d13cd: mov    rdi,r15
    0x29d13d0: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d13d5: lea    rsi,[rip+0x5787ff]        # 2f49bdb <typeinfo name for GameCore::Game::GreatPeople+0x57b>
    0x29d13dc: mov    rbx,rsp
    0x29d13df: mov    rdi,rbx
    0x29d13e2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d13e7: mov    rdi,rbx
    0x29d13ea: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d13ef: mov    rdi,r15
    0x29d13f2: mov    rsi,rax
    0x29d13f5: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d13fa: mov    rdi,rsp
    0x29d13fd: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1402: mov    rdi,r14
    0x29d1405: call   1fa51c0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectType() const@plt>
    0x29d140a: test   rax,rax
    0x29d140d: je     29d14a6
    0x29d1413: mov    rdi,r14
    0x29d1416: call   1e4ba60 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference() const@plt>
    0x29d141b: test   rax,rax
    0x29d141e: je     29d14a6
    0x29d1424: lea    rsi,[rip+0x42b927]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d142b: mov    rdi,r15
    0x29d142e: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1433: test   al,al
    0x29d1435: je     29d1446
    0x29d1437: lea    rsi,[rip+0x45b2c6]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d143e: mov    rdi,r15
    0x29d1441: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1446: lea    rsi,[rip+0x5787c2]        # 2f49c0f <typeinfo name for GameCore::Game::GreatPeople+0x5af>
    0x29d144d: mov    rdi,rsp
    0x29d1450: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1455: mov    rdi,r14
    0x29d1458: call   1e4ba60 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference() const@plt>
    0x29d145d: mov    rdi,rax
    0x29d1460: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x29d1465: mov    rdi,rsp
    0x29d1468: mov    rsi,rax
    0x29d146b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d1470: mov    rdi,r14
    0x29d1473: call   1e4ba60 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference() const@plt>
    0x29d1478: mov    rdi,rax
    0x29d147b: call   1f22700 <GameCore::Definition::GreatWorkObjectType::GetIconString() const@plt>
    0x29d1480: mov    rdi,rsp
    0x29d1483: mov    rsi,rax
    0x29d1486: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d148b: mov    rdi,rsp
    0x29d148e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1493: mov    rdi,r15
    0x29d1496: mov    rsi,rax
    0x29d1499: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d149e: mov    rdi,rsp
    0x29d14a1: call   1e2f960 <Localization::String::~String()@plt>
    0x29d14a6: mov    rdi,r14
    0x29d14a9: call   1f43f10 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCompletedDistrictType() const@plt>
    0x29d14ae: test   rax,rax
    0x29d14b1: je     29d1527
    0x29d14b3: mov    rdi,r14
    0x29d14b6: call   1f9ebb0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCompletedDistrictReference() const@plt>
    0x29d14bb: test   rax,rax
    0x29d14be: je     29d1527
    0x29d14c0: lea    rsi,[rip+0x42b88b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d14c7: mov    rdi,r15
    0x29d14ca: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d14cf: test   al,al
    0x29d14d1: je     29d14e2
    0x29d14d3: lea    rsi,[rip+0x45b22a]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d14da: mov    rdi,r15
    0x29d14dd: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d14e2: lea    rsi,[rip+0x57875a]        # 2f49c43 <typeinfo name for GameCore::Game::GreatPeople+0x5e3>
    0x29d14e9: mov    rdi,rsp
    0x29d14ec: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d14f1: mov    rdi,r14
    0x29d14f4: call   1f9ebb0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresCompletedDistrictReference() const@plt>
    0x29d14f9: mov    rdi,rax
    0x29d14fc: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x29d1501: mov    rdi,rsp
    0x29d1504: mov    rsi,rax
    0x29d1507: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d150c: mov    rdi,rsp
    0x29d150f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1514: mov    rdi,r15
    0x29d1517: mov    rsi,rax
    0x29d151a: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d151f: mov    rdi,rsp
    0x29d1522: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1527: mov    rdi,r14
    0x29d152a: call   1fa2d60 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresIncompleteSpaceRaceProject() const@plt>
    0x29d152f: test   al,al
    0x29d1531: je     29d1582
    0x29d1533: lea    rsi,[rip+0x42b818]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d153a: mov    rdi,r15
    0x29d153d: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1542: test   al,al
    0x29d1544: je     29d1555
    0x29d1546: lea    rsi,[rip+0x45b1b7]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d154d: mov    rdi,r15
    0x29d1550: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1555: lea    rsi,[rip+0x57871a]        # 2f49c76 <typeinfo name for GameCore::Game::GreatPeople+0x616>
    0x29d155c: mov    rbx,rsp
    0x29d155f: mov    rdi,rbx
    0x29d1562: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1567: mov    rdi,rbx
    0x29d156a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d156f: mov    rdi,r15
    0x29d1572: mov    rsi,rax
    0x29d1575: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d157a: mov    rdi,rsp
    0x29d157d: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1582: mov    rdi,r14
    0x29d1585: call   1fb7cc0 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresIncompleteWonder() const@plt>
    0x29d158a: test   al,al
    0x29d158c: je     29d15dd
    0x29d158e: lea    rsi,[rip+0x42b7bd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1595: mov    rdi,r15
    0x29d1598: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d159d: test   al,al
    0x29d159f: je     29d15b0
    0x29d15a1: lea    rsi,[rip+0x45b15c]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d15a8: mov    rdi,r15
    0x29d15ab: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d15b0: lea    rsi,[rip+0x5786fd]        # 2f49cb4 <typeinfo name for GameCore::Game::GreatPeople+0x654>
    0x29d15b7: mov    rbx,rsp
    0x29d15ba: mov    rdi,rbx
    0x29d15bd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d15c2: mov    rdi,rbx
    0x29d15c5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d15ca: mov    rdi,r15
    0x29d15cd: mov    rsi,rax
    0x29d15d0: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d15d5: mov    rdi,rsp
    0x29d15d8: call   1e2f960 <Localization::String::~String()@plt>
    0x29d15dd: mov    rdi,r14
    0x29d15e0: call   1f5eed0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const@plt>
    0x29d15e5: test   rax,rax
    0x29d15e8: je     29d16a8
    0x29d15ee: lea    rsi,[rip+0x42b75d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d15f5: mov    rdi,r15
    0x29d15f8: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d15fd: test   al,al
    0x29d15ff: je     29d1610
    0x29d1601: lea    rsi,[rip+0x45b0fc]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1608: mov    rdi,r15
    0x29d160b: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1610: mov    rdi,r14
    0x29d1613: call   1e6abd0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresMilitaryUnitDomainHash() const@plt>
    0x29d1618: mov    edi,eax
    0x29d161a: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x29d161f: test   eax,eax
    0x29d1621: je     29d1654
    0x29d1623: cmp    eax,0x1
    0x29d1626: je     29d167b
    0x29d1628: cmp    eax,0x2
    0x29d162b: jne    29d16a8
    0x29d162d: lea    rsi,[rip+0x5786b2]        # 2f49ce6 <typeinfo name for GameCore::Game::GreatPeople+0x686>
    0x29d1634: mov    rbx,rsp
    0x29d1637: mov    rdi,rbx
    0x29d163a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d163f: mov    rdi,rbx
    0x29d1642: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1647: mov    rdi,r15
    0x29d164a: mov    rsi,rax
    0x29d164d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1652: jmp    29d16a0
    0x29d1654: lea    rsi,[rip+0x5786be]        # 2f49d19 <typeinfo name for GameCore::Game::GreatPeople+0x6b9>
    0x29d165b: mov    rbx,rsp
    0x29d165e: mov    rdi,rbx
    0x29d1661: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1666: mov    rdi,rbx
    0x29d1669: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d166e: mov    rdi,r15
    0x29d1671: mov    rsi,rax
    0x29d1674: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1679: jmp    29d16a0
    0x29d167b: lea    rsi,[rip+0x5786c9]        # 2f49d4b <typeinfo name for GameCore::Game::GreatPeople+0x6eb>
    0x29d1682: mov    rbx,rsp
    0x29d1685: mov    rdi,rbx
    0x29d1688: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d168d: mov    rdi,rbx
    0x29d1690: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1695: mov    rdi,r15
    0x29d1698: mov    rsi,rax
    0x29d169b: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d16a0: mov    rdi,rsp
    0x29d16a3: call   1e2f960 <Localization::String::~String()@plt>
    0x29d16a8: mov    rdi,r14
    0x29d16ab: call   1e68660 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresNoMilitaryUnit() const@plt>
    0x29d16b0: test   al,al
    0x29d16b2: je     29d1703
    0x29d16b4: lea    rsi,[rip+0x42b697]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d16bb: mov    rdi,r15
    0x29d16be: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d16c3: test   al,al
    0x29d16c5: je     29d16d6
    0x29d16c7: lea    rsi,[rip+0x45b036]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d16ce: mov    rdi,r15
    0x29d16d1: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d16d6: lea    rsi,[rip+0x5786a0]        # 2f49d7d <typeinfo name for GameCore::Game::GreatPeople+0x71d>
    0x29d16dd: mov    rbx,rsp
    0x29d16e0: mov    rdi,rbx
    0x29d16e3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d16e8: mov    rdi,rbx
    0x29d16eb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d16f0: mov    rdi,r15
    0x29d16f3: mov    rsi,rax
    0x29d16f6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d16fb: mov    rdi,rsp
    0x29d16fe: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1703: mov    rdi,r14
    0x29d1706: call   1ec7b50 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureType() const@plt>
    0x29d170b: test   rax,rax
    0x29d170e: je     29d1784
    0x29d1710: mov    rdi,r14
    0x29d1713: call   1e61f70 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureTypeReference() const@plt>
    0x29d1718: test   rax,rax
    0x29d171b: je     29d1784
    0x29d171d: lea    rsi,[rip+0x42b62e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1724: mov    rdi,r15
    0x29d1727: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d172c: test   al,al
    0x29d172e: je     29d173f
    0x29d1730: lea    rsi,[rip+0x45afcd]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1737: mov    rdi,r15
    0x29d173a: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d173f: lea    rsi,[rip+0x578665]        # 2f49dab <typeinfo name for GameCore::Game::GreatPeople+0x74b>
    0x29d1746: mov    rdi,rsp
    0x29d1749: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d174e: mov    rdi,r14
    0x29d1751: call   1e61f70 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureTypeReference() const@plt>
    0x29d1756: mov    rdi,rax
    0x29d1759: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x29d175e: mov    rdi,rsp
    0x29d1761: mov    rsi,rax
    0x29d1764: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d1769: mov    rdi,rsp
    0x29d176c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1771: mov    rdi,r15
    0x29d1774: mov    rsi,rax
    0x29d1777: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d177c: mov    rdi,rsp
    0x29d177f: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1784: mov    rdi,r14
    0x29d1787: call   1ecdff0 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresOnOrAdjacentNaturalWonder() const@plt>
    0x29d178c: test   al,al
    0x29d178e: je     29d17df
    0x29d1790: lea    rsi,[rip+0x42b5bb]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1797: mov    rdi,r15
    0x29d179a: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d179f: test   al,al
    0x29d17a1: je     29d17b2
    0x29d17a3: lea    rsi,[rip+0x45af5a]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d17aa: mov    rdi,r15
    0x29d17ad: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d17b2: lea    rsi,[rip+0x578629]        # 2f49de2 <typeinfo name for GameCore::Game::GreatPeople+0x782>
    0x29d17b9: mov    rbx,rsp
    0x29d17bc: mov    rdi,rbx
    0x29d17bf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d17c4: mov    rdi,rbx
    0x29d17c7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d17cc: mov    rdi,r15
    0x29d17cf: mov    rsi,rax
    0x29d17d2: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d17d7: mov    rdi,rsp
    0x29d17da: call   1e2f960 <Localization::String::~String()@plt>
    0x29d17df: mov    rdi,r14
    0x29d17e2: call   1e3cd20 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresUnitMilitaryFormation() const@plt>
    0x29d17e7: test   rax,rax
    0x29d17ea: je     29d195c
    0x29d17f0: lea    rsi,[rip+0x42b55b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d17f7: mov    rdi,r15
    0x29d17fa: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d17ff: test   al,al
    0x29d1801: je     29d1812
    0x29d1803: lea    rsi,[rip+0x45aefa]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d180a: mov    rdi,r15
    0x29d180d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1812: mov    rdi,r14
    0x29d1815: call   1f7ae80 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresUnitMilitaryFormationHash() const@plt>
    0x29d181a: mov    edi,eax
    0x29d181c: call   1f95440 <GameCore::Definition::Utility::NameToMilitaryFormationType(int)@plt>
    0x29d1821: mov    ebx,eax
    0x29d1823: mov    rdi,r14
    0x29d1826: call   1e6abd0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresMilitaryUnitDomainHash() const@plt>
    0x29d182b: mov    edi,eax
    0x29d182d: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x29d1832: test   eax,eax
    0x29d1834: je     29d1876
    0x29d1836: cmp    ebx,0x2
    0x29d1839: je     29d18ba
    0x29d183b: cmp    ebx,0x1
    0x29d183e: je     29d18e1
    0x29d1844: test   ebx,ebx
    0x29d1846: jne    29d195c
    0x29d184c: lea    rsi,[rip+0x578695]        # 2f49ee8 <typeinfo name for GameCore::Game::GreatPeople+0x888>
    0x29d1853: mov    rbx,rsp
    0x29d1856: mov    rdi,rbx
    0x29d1859: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d185e: mov    rdi,rbx
    0x29d1861: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1866: mov    rdi,r15
    0x29d1869: mov    rsi,rax
    0x29d186c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1871: jmp    29d1954
    0x29d1876: cmp    ebx,0x2
    0x29d1879: je     29d1908
    0x29d187f: cmp    ebx,0x1
    0x29d1882: je     29d192f
    0x29d1888: test   ebx,ebx
    0x29d188a: jne    29d195c
    0x29d1890: lea    rsi,[rip+0x578589]        # 2f49e20 <typeinfo name for GameCore::Game::GreatPeople+0x7c0>
    0x29d1897: mov    rbx,rsp
    0x29d189a: mov    rdi,rbx
    0x29d189d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d18a2: mov    rdi,rbx
    0x29d18a5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d18aa: mov    rdi,r15
    0x29d18ad: mov    rsi,rax
    0x29d18b0: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d18b5: jmp    29d1954
    0x29d18ba: lea    rsi,[rip+0x5786a6]        # 2f49f67 <typeinfo name for GameCore::Game::GreatPeople+0x907>
    0x29d18c1: mov    rbx,rsp
    0x29d18c4: mov    rdi,rbx
    0x29d18c7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d18cc: mov    rdi,rbx
    0x29d18cf: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d18d4: mov    rdi,r15
    0x29d18d7: mov    rsi,rax
    0x29d18da: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d18df: jmp    29d1954
    0x29d18e1: lea    rsi,[rip+0x578641]        # 2f49f29 <typeinfo name for GameCore::Game::GreatPeople+0x8c9>
    0x29d18e8: mov    rbx,rsp
    0x29d18eb: mov    rdi,rbx
    0x29d18ee: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d18f3: mov    rdi,rbx
    0x29d18f6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d18fb: mov    rdi,r15
    0x29d18fe: mov    rsi,rax
    0x29d1901: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1906: jmp    29d1954
    0x29d1908: lea    rsi,[rip+0x578598]        # 2f49ea7 <typeinfo name for GameCore::Game::GreatPeople+0x847>
    0x29d190f: mov    rbx,rsp
    0x29d1912: mov    rdi,rbx
    0x29d1915: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d191a: mov    rdi,rbx
    0x29d191d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1922: mov    rdi,r15
    0x29d1925: mov    rsi,rax
    0x29d1928: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d192d: jmp    29d1954
    0x29d192f: lea    rsi,[rip+0x57852f]        # 2f49e65 <typeinfo name for GameCore::Game::GreatPeople+0x805>
    0x29d1936: mov    rbx,rsp
    0x29d1939: mov    rdi,rbx
    0x29d193c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1941: mov    rdi,rbx
    0x29d1944: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1949: mov    rdi,r15
    0x29d194c: mov    rsi,rax
    0x29d194f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1954: mov    rdi,rsp
    0x29d1957: call   1e2f960 <Localization::String::~String()@plt>
    0x29d195c: lea    rbx,[rsp+0x88]
    0x29d1964: mov    rdi,rbx
    0x29d1967: mov    rsi,r14
    0x29d196a: call   1e58c30 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresLandMilitaryUnitWithinXTiles() const@plt>
    0x29d196f: mov    rdi,rbx
    0x29d1972: call   1e70ee0 <GameCore::Optional<int>::operator bool() const@plt>
    0x29d1977: test   al,al
    0x29d1979: je     29d19ca
    0x29d197b: lea    rsi,[rip+0x42b3d0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1982: mov    rdi,r15
    0x29d1985: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d198a: test   al,al
    0x29d198c: je     29d199d
    0x29d198e: lea    rsi,[rip+0x45ad6f]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1995: mov    rdi,r15
    0x29d1998: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d199d: lea    rsi,[rip+0x578600]        # 2f49fa4 <typeinfo name for GameCore::Game::GreatPeople+0x944>
    0x29d19a4: mov    rbx,rsp
    0x29d19a7: mov    rdi,rbx
    0x29d19aa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d19af: mov    rdi,rbx
    0x29d19b2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d19b7: mov    rdi,r15
    0x29d19ba: mov    rsi,rax
    0x29d19bd: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d19c2: mov    rdi,rsp
    0x29d19c5: call   1e2f960 <Localization::String::~String()@plt>
    0x29d19ca: mov    rdi,r14
    0x29d19cd: call   1e60000 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagA() const@plt>
    0x29d19d2: test   rax,rax
    0x29d19d5: jne    29d19e4
    0x29d19d7: mov    rdi,r14
    0x29d19da: call   1f5ed30 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagB() const@plt>
    0x29d19df: test   rax,rax
    0x29d19e2: je     29d1a33
    0x29d19e4: lea    rsi,[rip+0x42b367]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d19eb: mov    rdi,r15
    0x29d19ee: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d19f3: test   al,al
    0x29d19f5: je     29d1a06
    0x29d19f7: lea    rsi,[rip+0x45ad06]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d19fe: mov    rdi,r15
    0x29d1a01: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1a06: lea    rsi,[rip+0x578597]        # 2f49fa4 <typeinfo name for GameCore::Game::GreatPeople+0x944>
    0x29d1a0d: mov    rbx,rsp
    0x29d1a10: mov    rdi,rbx
    0x29d1a13: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1a18: mov    rdi,rbx
    0x29d1a1b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1a20: mov    rdi,r15
    0x29d1a23: mov    rsi,rax
    0x29d1a26: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1a2b: mov    rdi,rsp
    0x29d1a2e: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1a33: mov    rdi,r14
    0x29d1a36: call   1eae5a0 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresVisibleLuxury() const@plt>
    0x29d1a3b: test   al,al
    0x29d1a3d: je     29d1a8e
    0x29d1a3f: lea    rsi,[rip+0x42b30c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1a46: mov    rdi,r15
    0x29d1a49: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1a4e: test   al,al
    0x29d1a50: je     29d1a61
    0x29d1a52: lea    rsi,[rip+0x45acab]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1a59: mov    rdi,r15
    0x29d1a5c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1a61: lea    rsi,[rip+0x57857d]        # 2f49fe5 <typeinfo name for GameCore::Game::GreatPeople+0x985>
    0x29d1a68: mov    rbx,rsp
    0x29d1a6b: mov    rdi,rbx
    0x29d1a6e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1a73: mov    rdi,rbx
    0x29d1a76: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1a7b: mov    rdi,r15
    0x29d1a7e: mov    rsi,rax
    0x29d1a81: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1a86: mov    rdi,rsp
    0x29d1a89: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1a8e: mov    rdi,r14
    0x29d1a91: call   1f69710 <GameCore::Definition::GreatPersonIndividual::IsActionRequiresPlayerRelicSlot() const@plt>
    0x29d1a96: test   al,al
    0x29d1a98: je     29d1ae9
    0x29d1a9a: lea    rsi,[rip+0x42b2b1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1aa1: mov    rdi,r15
    0x29d1aa4: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1aa9: test   al,al
    0x29d1aab: je     29d1abc
    0x29d1aad: lea    rsi,[rip+0x45ac50]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1ab4: mov    rdi,r15
    0x29d1ab7: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1abc: lea    rsi,[rip+0x578552]        # 2f4a015 <typeinfo name for GameCore::Game::GreatPeople+0x9b5>
    0x29d1ac3: mov    rbx,rsp
    0x29d1ac6: mov    rdi,rbx
    0x29d1ac9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1ace: mov    rdi,rbx
    0x29d1ad1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1ad6: mov    rdi,r15
    0x29d1ad9: mov    rsi,rax
    0x29d1adc: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1ae1: mov    rdi,rsp
    0x29d1ae4: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1ae9: mov    rdi,r14
    0x29d1aec: call   1f67070 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresMissingBuildingType() const@plt>
    0x29d1af1: test   rax,rax
    0x29d1af4: je     29d1b6a
    0x29d1af6: mov    rdi,r14
    0x29d1af9: call   1ee9ca0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresMissingBuildingTypeReference() const@plt>
    0x29d1afe: test   rax,rax
    0x29d1b01: je     29d1b6a
    0x29d1b03: lea    rsi,[rip+0x42b248]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1b0a: mov    rdi,r15
    0x29d1b0d: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1b12: test   al,al
    0x29d1b14: je     29d1b25
    0x29d1b16: lea    rsi,[rip+0x45abe7]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1b1d: mov    rdi,r15
    0x29d1b20: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1b25: lea    rsi,[rip+0x57851d]        # 2f4a049 <typeinfo name for GameCore::Game::GreatPeople+0x9e9>
    0x29d1b2c: mov    rdi,rsp
    0x29d1b2f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1b34: mov    rdi,r14
    0x29d1b37: call   1ee9ca0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresMissingBuildingTypeReference() const@plt>
    0x29d1b3c: mov    rdi,rax
    0x29d1b3f: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x29d1b44: mov    rdi,rsp
    0x29d1b47: mov    rsi,rax
    0x29d1b4a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d1b4f: mov    rdi,rsp
    0x29d1b52: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1b57: mov    rdi,r15
    0x29d1b5a: mov    rsi,rax
    0x29d1b5d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1b62: mov    rdi,rsp
    0x29d1b65: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1b6a: lea    rsi,[rip+0x42b1e1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1b71: mov    rdi,r15
    0x29d1b74: call   1f10b20 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(char const*) const@plt>
    0x29d1b79: test   al,al
    0x29d1b7b: je     29d1baa
    0x29d1b7d: lea    rsi,[rip+0x5784f6]        # 2f4a07a <typeinfo name for GameCore::Game::GreatPeople+0xa1a>
    0x29d1b84: mov    rbx,rsp
    0x29d1b87: mov    rdi,rbx
    0x29d1b8a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1b8f: mov    rdi,rbx
    0x29d1b92: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1b97: mov    rdi,r15
    0x29d1b9a: mov    rsi,rax
    0x29d1b9d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1ba2: mov    rdi,rsp
    0x29d1ba5: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1baa: mov    rbx,rsp
    0x29d1bad: mov    rdi,rbx
    0x29d1bb0: mov    rsi,r14
    0x29d1bb3: call   1f59ac0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresGoldCost() const@plt>
    0x29d1bb8: mov    rdi,rbx
    0x29d1bbb: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x29d1bc0: test   al,al
    0x29d1bc2: je     29d10b9
    0x29d1bc8: lea    rsi,[rip+0x42b183]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1bcf: mov    rdi,r15
    0x29d1bd2: call   1fa3b50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(char const*) const@plt>
    0x29d1bd7: test   al,al
    0x29d1bd9: je     29d1bea
    0x29d1bdb: lea    rsi,[rip+0x45ab22]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1be2: mov    rdi,r15
    0x29d1be5: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1bea: lea    rsi,[rip+0x5784af]        # 2f4a0a0 <typeinfo name for GameCore::Game::GreatPeople+0xa40>
    0x29d1bf1: mov    rdi,rsp
    0x29d1bf4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1bf9: lea    rdi,[rsp+0x80]
    0x29d1c01: mov    rsi,r14
    0x29d1c04: call   1f59ac0 <GameCore::Definition::GreatPersonIndividual::GetActionRequiresGoldCost() const@plt>
    0x29d1c09: lea    rdi,[rsp+0x80]
    0x29d1c11: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x29d1c16: mov    esi,DWORD PTR [rax]
    0x29d1c18: mov    rdi,rsp
    0x29d1c1b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29d1c20: mov    rdi,rsp
    0x29d1c23: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1c28: mov    rdi,r15
    0x29d1c2b: mov    rsi,rax
    0x29d1c2e: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1c33: jmp    29d10b1
    0x29d1c38: jmp    29d1c7c
    0x29d1c3a: jmp    29d1c7c
    0x29d1c3c: jmp    29d1c7c
    0x29d1c3e: jmp    29d1c7c
    0x29d1c40: jmp    29d1c7c
    0x29d1c42: jmp    29d1c7c
    0x29d1c44: jmp    29d1c7c
    0x29d1c46: jmp    29d1c7c
    0x29d1c48: jmp    29d1c7c
    0x29d1c4a: jmp    29d1c7c
    0x29d1c4c: jmp    29d1c7c
    0x29d1c4e: jmp    29d1c7c
    0x29d1c50: jmp    29d1c7c
    0x29d1c52: jmp    29d1c7c
    0x29d1c54: jmp    29d1c7c
    0x29d1c56: jmp    29d1c7c
    0x29d1c58: jmp    29d1c7c
    0x29d1c5a: jmp    29d1c7c
    0x29d1c5c: jmp    29d1c7c
    0x29d1c5e: jmp    29d1c7c
    0x29d1c60: jmp    29d1c7c
    0x29d1c62: jmp    29d1c7c
    0x29d1c64: jmp    29d1c7c
    0x29d1c66: jmp    29d1c7c
    0x29d1c68: jmp    29d1c7c
    0x29d1c6a: jmp    29d1c7c
    0x29d1c6c: jmp    29d1c7c
    0x29d1c6e: jmp    29d1c7c
    0x29d1c70: jmp    29d1c7c
    0x29d1c72: jmp    29d1c7c
    0x29d1c74: jmp    29d1c7c
    0x29d1c76: jmp    29d1c7c
    0x29d1c78: jmp    29d1c7c
    0x29d1c7a: jmp    29d1c7c
    0x29d1c7c: mov    rbx,rax
    0x29d1c7f: mov    rdi,rsp
    0x29d1c82: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1c87: mov    rdi,rbx
    0x29d1c8a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29d0fb0);
}

// XP2 pending 0x29d1c90
void GreatPeople::GetActionEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const {
    /* XP2 assembly
    0x29d1c90: push   rbp
    0x29d1c91: push   r15
    0x29d1c93: push   r14
    0x29d1c95: push   r13
    0x29d1c97: push   r12
    0x29d1c99: push   rbx
    0x29d1c9a: sub    rsp,0xc8
    0x29d1ca1: mov    r14d,ecx
    0x29d1ca4: mov    r12,rdx
    0x29d1ca7: mov    ebx,esi
    0x29d1ca9: lea    rsi,[rip+0x42b0a2]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d1cb0: mov    rdi,r12
    0x29d1cb3: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d1cb8: cmp    ebx,0xffffffff
    0x29d1cbb: je     29d1d23
    0x29d1cbd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29d1cc2: mov    rbp,rax
    0x29d1cc5: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29d1cca: mov    rdi,rax
    0x29d1ccd: mov    esi,ebx
    0x29d1ccf: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x29d1cd4: mov    r15,rax
    0x29d1cd7: test   rbp,rbp
    0x29d1cda: je     29d1d23
    0x29d1cdc: test   r15,r15
    0x29d1cdf: je     29d1d23
    0x29d1ce1: mov    rdi,r15
    0x29d1ce4: call   1e7a7f0 <GameCore::Definition::GreatPersonIndividual::GetActionEffectTextOverride() const@plt>
    0x29d1ce9: test   rax,rax
    0x29d1cec: je     29d1d35
    0x29d1cee: mov    rdi,r15
    0x29d1cf1: call   1e7a7f0 <GameCore::Definition::GreatPersonIndividual::GetActionEffectTextOverride() const@plt>
    0x29d1cf6: lea    rbx,[rsp+0x30]
    0x29d1cfb: mov    rdi,rbx
    0x29d1cfe: mov    rsi,rax
    0x29d1d01: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1d06: mov    rdi,rbx
    0x29d1d09: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1d0e: mov    rdi,r12
    0x29d1d11: mov    rsi,rax
    0x29d1d14: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d1d19: lea    rdi,[rsp+0x30]
    0x29d1d1e: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1d23: add    rsp,0xc8
    0x29d1d2a: pop    rbx
    0x29d1d2b: pop    r12
    0x29d1d2d: pop    r13
    0x29d1d2f: pop    r14
    0x29d1d31: pop    r15
    0x29d1d33: pop    rbp
    0x29d1d34: ret
    0x29d1d35: mov    rdi,r15
    0x29d1d38: call   1e2cc40 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonClassReference() const@plt>
    0x29d1d3d: test   rax,rax
    0x29d1d40: je     29d1d23
    0x29d1d42: mov    rdi,rax
    0x29d1d45: call   1e96dc0 <GameCore::Definition::GreatPersonClass::GetUnitReference() const@plt>
    0x29d1d4a: mov    r13,rax
    0x29d1d4d: test   r13,r13
    0x29d1d50: je     29d1d23
    0x29d1d52: mov    rdi,rbp
    0x29d1d55: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x29d1d5a: test   rax,rax
    0x29d1d5d: je     29d1d23
    0x29d1d5f: mov    QWORD PTR [rsp+0x8],rax
    0x29d1d64: mov    rdi,r13
    0x29d1d67: call   1e51890 <GameCore::Definition::Unit::IsFoundReligion() const@plt>
    0x29d1d6c: test   al,al
    0x29d1d6e: je     29d1da1
    0x29d1d70: lea    rsi,[rip+0x578350]        # 2f4a0c7 <typeinfo name for GameCore::Game::GreatPeople+0xa67>
    0x29d1d77: lea    rbp,[rsp+0x30]
    0x29d1d7c: mov    rdi,rbp
    0x29d1d7f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1d84: mov    rdi,rbp
    0x29d1d87: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1d8c: mov    rdi,r12
    0x29d1d8f: mov    rsi,rax
    0x29d1d92: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1d97: lea    rdi,[rsp+0x30]
    0x29d1d9c: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1da1: mov    rdi,r15
    0x29d1da4: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x29d1da9: mov    rdi,rax
    0x29d1dac: call   1e2dc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::GetCount() const@plt>
    0x29d1db1: test   eax,eax
    0x29d1db3: je     29d1edd
    0x29d1db9: test   r14b,r14b
    0x29d1dbc: jne    29d1dd5
    0x29d1dbe: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x29d1dc3: mov    rdi,rax
    0x29d1dc6: mov    esi,ebx
    0x29d1dc8: call   1f25460 <GameCore::Game::Culture::CanAddGreatWork(GameCore::GreatPersonIndividualTypes) const@plt>
    0x29d1dcd: test   al,al
    0x29d1dcf: je     29d1edd
    0x29d1dd5: mov    rdi,r15
    0x29d1dd8: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x29d1ddd: mov    rbp,rax
    0x29d1de0: mov    rdi,rbp
    0x29d1de3: call   1e7a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::begin() const@plt>
    0x29d1de8: mov    rbx,rax
    0x29d1deb: mov    rdi,rbp
    0x29d1dee: call   1e59a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::end() const@plt>
    0x29d1df3: mov    QWORD PTR [rsp],rax
    0x29d1df7: cmp    rbx,rax
    0x29d1dfa: je     29d1edd
    0x29d1e00: mov    r13,QWORD PTR [rbx]
    0x29d1e03: test   r13,r13
    0x29d1e06: je     29d1ecf
    0x29d1e0c: mov    rdi,r13
    0x29d1e0f: call   1f890c0 <GameCore::Definition::GreatWork::GetCollectionIndex() const@plt>
    0x29d1e14: mov    ebp,eax
    0x29d1e16: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x29d1e1b: mov    rdi,rax
    0x29d1e1e: mov    esi,ebp
    0x29d1e20: call   1eed0b0 <GameCore::Game::Culture::HasGreatWorkBeenCreated(GameCore::GreatWorkTypes) const@plt>
    0x29d1e25: test   al,al
    0x29d1e27: je     29d1e32
    0x29d1e29: test   r14b,r14b
    0x29d1e2c: je     29d1ecf
    0x29d1e32: mov    rdi,r13
    0x29d1e35: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x29d1e3a: mov    rbp,rax
    0x29d1e3d: test   rbp,rbp
    0x29d1e40: je     29d1ecf
    0x29d1e46: mov    rdi,r12
    0x29d1e49: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29d1e4e: test   rax,rax
    0x29d1e51: je     29d1e62
    0x29d1e53: mov    rdi,r12
    0x29d1e56: lea    rsi,[rip+0x535f8f]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x29d1e5d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1e62: lea    rax,[rsp+0x30]
    0x29d1e67: mov    rdi,rax
    0x29d1e6a: lea    rsi,[rip+0x578283]        # 2f4a0f4 <typeinfo name for GameCore::Game::GreatPeople+0xa94>
    0x29d1e71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d1e76: mov    rdi,r13
    0x29d1e79: lea    r13,[rsp+0x30]
    0x29d1e7e: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x29d1e83: mov    rdi,r13
    0x29d1e86: mov    rsi,rax
    0x29d1e89: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d1e8e: mov    rdi,rbp
    0x29d1e91: call   1f22700 <GameCore::Definition::GreatWorkObjectType::GetIconString() const@plt>
    0x29d1e96: mov    rdi,r13
    0x29d1e99: mov    rsi,rax
    0x29d1e9c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d1ea1: mov    rdi,rbp
    0x29d1ea4: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x29d1ea9: mov    rdi,r13
    0x29d1eac: mov    rsi,rax
    0x29d1eaf: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29d1eb4: mov    rdi,r13
    0x29d1eb7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1ebc: mov    rdi,r12
    0x29d1ebf: mov    rsi,rax
    0x29d1ec2: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1ec7: mov    rdi,r13
    0x29d1eca: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1ecf: add    rbx,0x8
    0x29d1ed3: cmp    QWORD PTR [rsp],rbx
    0x29d1ed7: jne    29d1e00
    0x29d1edd: mov    rbx,QWORD PTR [rsp+0x8]
    0x29d1ee2: mov    rdi,rbx
    0x29d1ee5: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x29d1eea: mov    QWORD PTR [rsp],rax
    0x29d1eee: mov    rdi,rbx
    0x29d1ef1: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x29d1ef6: mov    rbx,rax
    0x29d1ef9: call   1ecb890 <GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersSql()@plt>
    0x29d1efe: mov    rbp,rax
    0x29d1f01: mov    rdi,r15
    0x29d1f04: call   1f59490 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonIndividualType() const@plt>
    0x29d1f09: lea    rdi,[rsp+0x18]
    0x29d1f0e: mov    rsi,rbx
    0x29d1f11: mov    rdx,rbp
    0x29d1f14: mov    rcx,rax
    0x29d1f17: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x29d1f1c: mov    r13,QWORD PTR [rsp+0x18]
    0x29d1f21: mov    r14,QWORD PTR [rsp+0x20]
    0x29d1f26: cmp    r13,r14
    0x29d1f29: je     29d1fd1
    0x29d1f2f: lea    rbp,[rsp+0xb0]
    0x29d1f37: lea    r15,[rsp+0x30]
    0x29d1f3c: lea    rbx,[rsp+0x10]
    0x29d1f41: mov    rdi,QWORD PTR [r13+0x0]
    0x29d1f45: mov    rax,QWORD PTR [rdi]
    0x29d1f48: call   QWORD PTR [rax+0x10]
    0x29d1f4b: mov    rdi,rbp
    0x29d1f4e: mov    rsi,rax
    0x29d1f51: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x29d1f56: mov    rdi,r15
    0x29d1f59: mov    rsi,QWORD PTR [rsp]
    0x29d1f5d: mov    rdx,rbp
    0x29d1f60: call   1edf810 <GameEffects::TextProvider::GetSummary(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >) const@plt>
    0x29d1f65: mov    rdi,r15
    0x29d1f68: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d1f6d: mov    rdi,rbx
    0x29d1f70: mov    rsi,rax
    0x29d1f73: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29d1f78: mov    rdi,r15
    0x29d1f7b: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1f80: mov    rdi,rbp
    0x29d1f83: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x29d1f88: mov    rdi,rbx
    0x29d1f8b: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29d1f90: test   rax,rax
    0x29d1f93: je     29d1fbc
    0x29d1f95: mov    rdi,r12
    0x29d1f98: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29d1f9d: test   rax,rax
    0x29d1fa0: je     29d1fb1
    0x29d1fa2: mov    rdi,r12
    0x29d1fa5: lea    rsi,[rip+0x45a758]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d1fac: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d1fb1: mov    rdi,r12
    0x29d1fb4: mov    rsi,rbx
    0x29d1fb7: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29d1fbc: mov    rdi,rbx
    0x29d1fbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d1fc4: add    r13,0x10
    0x29d1fc8: cmp    r14,r13
    0x29d1fcb: jne    29d1f41
    0x29d1fd1: lea    rdi,[rsp+0x18]
    0x29d1fd6: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29d1fdb: jmp    29d1d23
    0x29d1fe0: jmp    29d2029
    0x29d1fe2: jmp    29d2029
    0x29d1fe4: mov    rbx,rax
    0x29d1fe7: jmp    29d1ff6
    0x29d1fe9: mov    rbx,rax
    0x29d1fec: lea    rdi,[rsp+0x30]
    0x29d1ff1: call   1e2f960 <Localization::String::~String()@plt>
    0x29d1ff6: lea    rdi,[rsp+0xb0]
    0x29d1ffe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x29d2003: jmp    29d2017
    0x29d2005: mov    rbx,rax
    0x29d2008: jmp    29d2017
    0x29d200a: mov    rbx,rax
    0x29d200d: lea    rdi,[rsp+0x10]
    0x29d2012: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d2017: lea    rdi,[rsp+0x18]
    0x29d201c: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29d2021: mov    rdi,rbx
    0x29d2024: call   1f76d40 <_Unwind_Resume@plt>
    0x29d2029: mov    rbx,rax
    0x29d202c: lea    rdi,[rsp+0x30]
    0x29d2031: call   1e2f960 <Localization::String::~String()@plt>
    0x29d2036: mov    rdi,rbx
    0x29d2039: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29d1c90);
}

// XP2 pending 0x29d20e0
void GreatPeople::GetPassiveNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const {
    /* XP2 assembly
    0x29d20e0: push   r15
    0x29d20e2: push   r14
    0x29d20e4: push   r12
    0x29d20e6: push   rbx
    0x29d20e7: sub    rsp,0x98
    0x29d20ee: mov    r14,rdx
    0x29d20f1: mov    ebx,esi
    0x29d20f3: lea    rsi,[rip+0x42ac58]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d20fa: mov    rdi,r14
    0x29d20fd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d2102: cmp    ebx,0xffffffff
    0x29d2105: je     29d21f7
    0x29d210b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29d2110: mov    r15,rax
    0x29d2113: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29d2118: mov    rdi,rax
    0x29d211b: mov    esi,ebx
    0x29d211d: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x29d2122: mov    rbx,rax
    0x29d2125: test   r15,r15
    0x29d2128: je     29d21f7
    0x29d212e: test   rbx,rbx
    0x29d2131: je     29d21f7
    0x29d2137: mov    rdi,rbx
    0x29d213a: call   1f8f840 <GameCore::Definition::GreatPersonIndividual::GetBirthNameTextOverride() const@plt>
    0x29d213f: test   rax,rax
    0x29d2142: je     29d217b
    0x29d2144: mov    rdi,rbx
    0x29d2147: call   1f8f840 <GameCore::Definition::GreatPersonIndividual::GetBirthNameTextOverride() const@plt>
    0x29d214c: lea    rbx,[rsp+0x18]
    0x29d2151: mov    rdi,rbx
    0x29d2154: mov    rsi,rax
    0x29d2157: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d215c: mov    rdi,rbx
    0x29d215f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d2164: mov    rdi,r14
    0x29d2167: mov    rsi,rax
    0x29d216a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d216f: lea    rdi,[rsp+0x18]
    0x29d2174: call   1e2f960 <Localization::String::~String()@plt>
    0x29d2179: jmp    29d21f7
    0x29d217b: mov    rdi,r15
    0x29d217e: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x29d2183: test   rax,rax
    0x29d2186: je     29d21f7
    0x29d2188: mov    rdi,rax
    0x29d218b: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x29d2190: mov    r15,rax
    0x29d2193: call   1f1c0f0 <GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql()@plt>
    0x29d2198: mov    r12,rax
    0x29d219b: mov    rdi,rbx
    0x29d219e: call   1f59490 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonIndividualType() const@plt>
    0x29d21a3: mov    rdi,rsp
    0x29d21a6: mov    rsi,r15
    0x29d21a9: mov    rdx,r12
    0x29d21ac: mov    rcx,rax
    0x29d21af: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x29d21b4: mov    rax,QWORD PTR [rsp]
    0x29d21b8: cmp    rax,QWORD PTR [rsp+0x8]
    0x29d21bd: je     29d21ef
    0x29d21bf: lea    rsi,[rip+0x577f5e]        # 2f4a124 <typeinfo name for GameCore::Game::GreatPeople+0xac4>
    0x29d21c6: lea    rdi,[rsp+0x18]
    0x29d21cb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d21d0: lea    rdi,[rsp+0x18]
    0x29d21d5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d21da: mov    rdi,r14
    0x29d21dd: mov    rsi,rax
    0x29d21e0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d21e5: lea    rdi,[rsp+0x18]
    0x29d21ea: call   1e2f960 <Localization::String::~String()@plt>
    0x29d21ef: mov    rdi,rsp
    0x29d21f2: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29d21f7: add    rsp,0x98
    0x29d21fe: pop    rbx
    0x29d21ff: pop    r12
    0x29d2201: pop    r14
    0x29d2203: pop    r15
    0x29d2205: ret
    0x29d2206: mov    rbx,rax
    0x29d2209: jmp    29d2218
    0x29d220b: mov    rbx,rax
    0x29d220e: lea    rdi,[rsp+0x18]
    0x29d2213: call   1e2f960 <Localization::String::~String()@plt>
    0x29d2218: mov    rdi,rsp
    0x29d221b: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29d2220: mov    rdi,rbx
    0x29d2223: call   1f76d40 <_Unwind_Resume@plt>
    0x29d2228: mov    rbx,rax
    0x29d222b: lea    rdi,[rsp+0x18]
    0x29d2230: call   1e2f960 <Localization::String::~String()@plt>
    0x29d2235: mov    rdi,rbx
    0x29d2238: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29d20e0);
}

// XP2 pending 0x29d2240
void GreatPeople::GetPassiveEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const {
    /* XP2 assembly
    0x29d2240: push   rbp
    0x29d2241: push   r15
    0x29d2243: push   r14
    0x29d2245: push   r13
    0x29d2247: push   r12
    0x29d2249: push   rbx
    0x29d224a: sub    rsp,0xc8
    0x29d2251: mov    r14,rdx
    0x29d2254: mov    ebp,esi
    0x29d2256: lea    rsi,[rip+0x42aaf5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d225d: mov    rdi,r14
    0x29d2260: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d2265: cmp    ebp,0xffffffff
    0x29d2268: je     29d22d0
    0x29d226a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29d226f: mov    rbx,rax
    0x29d2272: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29d2277: mov    rdi,rax
    0x29d227a: mov    esi,ebp
    0x29d227c: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x29d2281: mov    rbp,rax
    0x29d2284: test   rbx,rbx
    0x29d2287: je     29d22d0
    0x29d2289: test   rbp,rbp
    0x29d228c: je     29d22d0
    0x29d228e: mov    rdi,rbp
    0x29d2291: call   1e083d0 <GameCore::Definition::GreatPersonIndividual::GetBirthEffectTextOverride() const@plt>
    0x29d2296: test   rax,rax
    0x29d2299: je     29d22e2
    0x29d229b: mov    rdi,rbp
    0x29d229e: call   1e083d0 <GameCore::Definition::GreatPersonIndividual::GetBirthEffectTextOverride() const@plt>
    0x29d22a3: lea    rbx,[rsp+0x48]
    0x29d22a8: mov    rdi,rbx
    0x29d22ab: mov    rsi,rax
    0x29d22ae: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29d22b3: mov    rdi,rbx
    0x29d22b6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d22bb: mov    rdi,r14
    0x29d22be: mov    rsi,rax
    0x29d22c1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29d22c6: lea    rdi,[rsp+0x48]
    0x29d22cb: call   1e2f960 <Localization::String::~String()@plt>
    0x29d22d0: add    rsp,0xc8
    0x29d22d7: pop    rbx
    0x29d22d8: pop    r12
    0x29d22da: pop    r13
    0x29d22dc: pop    r14
    0x29d22de: pop    r15
    0x29d22e0: pop    rbp
    0x29d22e1: ret
    0x29d22e2: mov    rdi,rbx
    0x29d22e5: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x29d22ea: mov    rbx,rax
    0x29d22ed: test   rbx,rbx
    0x29d22f0: je     29d22d0
    0x29d22f2: mov    rdi,rbx
    0x29d22f5: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x29d22fa: mov    QWORD PTR [rsp+0x8],rax
    0x29d22ff: mov    rdi,rbx
    0x29d2302: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x29d2307: mov    r15,rax
    0x29d230a: call   1f1c0f0 <GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql()@plt>
    0x29d230f: mov    rbx,rax
    0x29d2312: mov    rdi,rbp
    0x29d2315: call   1f59490 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonIndividualType() const@plt>
    0x29d231a: lea    rdi,[rsp+0x18]
    0x29d231f: mov    rsi,r15
    0x29d2322: mov    rdx,rbx
    0x29d2325: mov    rcx,rax
    0x29d2328: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x29d232d: mov    rbx,QWORD PTR [rsp+0x18]
    0x29d2332: mov    rbp,QWORD PTR [rsp+0x20]
    0x29d2337: cmp    rbx,rbp
    0x29d233a: je     29d23df
    0x29d2340: lea    r15,[rsp+0x30]
    0x29d2345: lea    r12,[rsp+0x48]
    0x29d234a: lea    r13,[rsp+0x10]
    0x29d234f: mov    rdi,QWORD PTR [rbx]
    0x29d2352: mov    rax,QWORD PTR [rdi]
    0x29d2355: call   QWORD PTR [rax+0x10]
    0x29d2358: mov    rdi,r15
    0x29d235b: mov    rsi,rax
    0x29d235e: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x29d2363: mov    rdi,r12
    0x29d2366: mov    rsi,QWORD PTR [rsp+0x8]
    0x29d236b: mov    rdx,r15
    0x29d236e: call   1edf810 <GameEffects::TextProvider::GetSummary(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >) const@plt>
    0x29d2373: mov    rdi,r12
    0x29d2376: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29d237b: mov    rdi,r13
    0x29d237e: mov    rsi,rax
    0x29d2381: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29d2386: mov    rdi,r12
    0x29d2389: call   1e2f960 <Localization::String::~String()@plt>
    0x29d238e: mov    rdi,r15
    0x29d2391: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x29d2396: mov    rdi,r13
    0x29d2399: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29d239e: test   rax,rax
    0x29d23a1: je     29d23ca
    0x29d23a3: mov    rdi,r14
    0x29d23a6: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29d23ab: test   rax,rax
    0x29d23ae: je     29d23bf
    0x29d23b0: mov    rdi,r14
    0x29d23b3: lea    rsi,[rip+0x45a34a]        # 2e2c704 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a4>
    0x29d23ba: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29d23bf: mov    rdi,r14
    0x29d23c2: mov    rsi,r13
    0x29d23c5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29d23ca: mov    rdi,r13
    0x29d23cd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d23d2: add    rbx,0x10
    0x29d23d6: cmp    rbp,rbx
    0x29d23d9: jne    29d234f
    0x29d23df: lea    rdi,[rsp+0x18]
    0x29d23e4: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29d23e9: jmp    29d22d0
    0x29d23ee: mov    rbx,rax
    0x29d23f1: lea    rdi,[rsp+0x48]
    0x29d23f6: call   1e2f960 <Localization::String::~String()@plt>
    0x29d23fb: mov    rdi,rbx
    0x29d23fe: call   1f76d40 <_Unwind_Resume@plt>
    0x29d2403: mov    rbx,rax
    0x29d2406: jmp    29d2415
    0x29d2408: mov    rbx,rax
    0x29d240b: lea    rdi,[rsp+0x48]
    0x29d2410: call   1e2f960 <Localization::String::~String()@plt>
    0x29d2415: lea    rdi,[rsp+0x30]
    0x29d241a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x29d241f: jmp    29d2433
    0x29d2421: mov    rbx,rax
    0x29d2424: jmp    29d2433
    0x29d2426: mov    rbx,rax
    0x29d2429: lea    rdi,[rsp+0x10]
    0x29d242e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d2433: lea    rdi,[rsp+0x18]
    0x29d2438: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29d243d: mov    rdi,rbx
    0x29d2440: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29d2240);
}

// XP2 pending 0x29d2e40
void GreatPeople::LogPersonAddedToPresentTimeline(const xp2::Type<"GameCore::Game::GreatPeople::TimelineEntry"> & kEntry) const {
    /* XP2 assembly
    0x29d2e40: mov    rax,rsi
    0x29d2e43: lea    rsi,[rip+0x57738e]        # 2f4a1d8 <typeinfo name for GameCore::Game::GreatPeople+0xb78>
    0x29d2e4a: mov    rdx,rax
    0x29d2e4d: jmp    1ec3770 <GameCore::Game::GreatPeople::LogEvent(char const*, GameCore::Game::GreatPeople::TimelineEntry const&) const@plt>
    */
    xp2::unimplemented(0x29d2e40);
}

// XP2 pending 0x29d3040
void GreatPeople::LogPersonGrantedToPlayer(const xp2::Type<"GameCore::Game::GreatPeople::TimelineEntry"> & kEntry) const {
    /* XP2 assembly
    0x29d3040: mov    rax,rsi
    0x29d3043: lea    rsi,[rip+0x57717c]        # 2f4a1c6 <typeinfo name for GameCore::Game::GreatPeople+0xb66>
    0x29d304a: mov    rdx,rax
    0x29d304d: jmp    1ec3770 <GameCore::Game::GreatPeople::LogEvent(char const*, GameCore::Game::GreatPeople::TimelineEntry const&) const@plt>
    */
    xp2::unimplemented(0x29d3040);
}

// XP2 pending 0x29d32c0
void GreatPeople::LogEvent(const char * sEvent, const xp2::Type<"GameCore::Game::GreatPeople::TimelineEntry"> & kEntry) const {
    /* XP2 assembly
    0x29d32c0: push   rbp
    0x29d32c1: push   r15
    0x29d32c3: push   r14
    0x29d32c5: push   r12
    0x29d32c7: push   rbx
    0x29d32c8: sub    rsp,0x10
    0x29d32cc: mov    r15,rdx
    0x29d32cf: mov    r14,rsi
    0x29d32d2: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29d32d7: mov    rcx,QWORD PTR [rax]
    0x29d32da: mov    esi,0xcfaa18f0
    0x29d32df: mov    rdi,rax
    0x29d32e2: call   QWORD PTR [rcx+0x48]
    0x29d32e5: mov    rbx,rax
    0x29d32e8: test   rbx,rbx
    0x29d32eb: je     29d3383
    0x29d32f1: mov    rax,QWORD PTR [rbx]
    0x29d32f4: mov    rdi,rbx
    0x29d32f7: call   QWORD PTR [rax+0x38]
    0x29d32fa: test   al,al
    0x29d32fc: je     29d3383
    0x29d3302: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29d3307: mov    rdi,rax
    0x29d330a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29d330f: mov    r12d,eax
    0x29d3312: lea    rsi,[rip+0x429a39]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29d3319: mov    rdi,rsp
    0x29d331c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29d3321: lea    rdi,[rsp+0x8]
    0x29d3326: mov    rsi,r15
    0x29d3329: call   1ea2890 <GameCore::Game::GreatPeople::TimelineEntry::toLogString() const@plt>
    0x29d332e: lea    rdi,[rsp+0x8]
    0x29d3333: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29d3338: mov    rbp,rax
    0x29d333b: lea    rsi,[rip+0x58a2b9]        # 2f5d5fb <Serialization::CurrentVersion+0xff>
    0x29d3342: mov    rdi,rsp
    0x29d3345: xor    eax,eax
    0x29d3347: mov    edx,r12d
    0x29d334a: mov    rcx,r14
    0x29d334d: mov    r8,rbp
    0x29d3350: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29d3355: lea    rdi,[rsp+0x8]
    0x29d335a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d335f: mov    rax,QWORD PTR [rbx]
    0x29d3362: mov    rbp,QWORD PTR [rax+0x10]
    0x29d3366: mov    rdi,rsp
    0x29d3369: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29d336e: mov    rcx,rax
    0x29d3371: xor    eax,eax
    0x29d3373: mov    rdi,rbx
    0x29d3376: mov    rsi,rcx
    0x29d3379: call   rbp
    0x29d337b: mov    rdi,rsp
    0x29d337e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d3383: add    rsp,0x10
    0x29d3387: pop    rbx
    0x29d3388: pop    r12
    0x29d338a: pop    r14
    0x29d338c: pop    r15
    0x29d338e: pop    rbp
    0x29d338f: ret
    0x29d3390: jmp    29d3392
    0x29d3392: mov    rbx,rax
    0x29d3395: jmp    29d33a4
    0x29d3397: mov    rbx,rax
    0x29d339a: lea    rdi,[rsp+0x8]
    0x29d339f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d33a4: mov    rdi,rsp
    0x29d33a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29d33ac: mov    rdi,rbx
    0x29d33af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29d32c0);
}

// XP2 pending 0x29ce4d0
xp2::Type<"AutoVariableString"> GreatPeople::GuaranteeEntry::toString() const {
    /* XP2 assembly
    0x29ce4d0: push   r14
    0x29ce4d2: push   rbx
    0x29ce4d3: push   rax
    0x29ce4d4: mov    rbx,rsi
    0x29ce4d7: mov    r14,rdi
    0x29ce4da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29ce4df: mov    esi,0x100
    0x29ce4e4: mov    rdi,r14
    0x29ce4e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29ce4ec: mov    edx,DWORD PTR [rbx]
    0x29ce4ee: mov    ecx,DWORD PTR [rbx+0x4]
    0x29ce4f1: mov    r8d,DWORD PTR [rbx+0x8]
    0x29ce4f5: lea    rsi,[rip+0x57b291]        # 2f4978d <typeinfo name for GameCore::Game::GreatPeople+0x12d>
    0x29ce4fc: xor    eax,eax
    0x29ce4fe: mov    rdi,r14
    0x29ce501: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29ce506: mov    rax,r14
    0x29ce509: add    rsp,0x8
    0x29ce50d: pop    rbx
    0x29ce50e: pop    r14
    0x29ce510: ret
    0x29ce511: mov    rbx,rax
    0x29ce514: mov    rdi,r14
    0x29ce517: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29ce51c: mov    rdi,rbx
    0x29ce51f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ce4d0);
}

// XP2 pending 0x29ce450
xp2::Type<"AutoVariableString"> GreatPeople::RejectionEntry::toString() const {
    /* XP2 assembly
    0x29ce450: push   r14
    0x29ce452: push   rbx
    0x29ce453: push   rax
    0x29ce454: mov    r14,rsi
    0x29ce457: mov    rbx,rdi
    0x29ce45a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29ce45f: mov    esi,0x100
    0x29ce464: mov    rdi,rbx
    0x29ce467: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29ce46c: mov    edx,DWORD PTR [r14]
    0x29ce46f: mov    ecx,DWORD PTR [r14+0x4]
    0x29ce473: lea    rsi,[rip+0x57b2e7]        # 2f49761 <typeinfo name for GameCore::Game::GreatPeople+0x101>
    0x29ce47a: xor    eax,eax
    0x29ce47c: mov    rdi,rbx
    0x29ce47f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29ce484: mov    rax,rbx
    0x29ce487: add    rsp,0x8
    0x29ce48b: pop    rbx
    0x29ce48c: pop    r14
    0x29ce48e: ret
    0x29ce48f: mov    r14,rax
    0x29ce492: mov    rdi,rbx
    0x29ce495: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29ce49a: mov    rdi,r14
    0x29ce49d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ce450);
}

// XP2 pending 0x29ce2d0
xp2::Type<"AutoVariableString"> GreatPeople::TimelineEntry::toString() const {
    /* XP2 assembly
    0x29ce2d0: push   r14
    0x29ce2d2: push   rbx
    0x29ce2d3: push   rax
    0x29ce2d4: mov    rbx,rsi
    0x29ce2d7: mov    r14,rdi
    0x29ce2da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29ce2df: mov    esi,0x100
    0x29ce2e4: mov    rdi,r14
    0x29ce2e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29ce2ec: mov    edx,DWORD PTR [rbx]
    0x29ce2ee: mov    ecx,DWORD PTR [rbx+0x4]
    0x29ce2f1: mov    r8d,DWORD PTR [rbx+0x8]
    0x29ce2f5: mov    r9d,DWORD PTR [rbx+0xc]
    0x29ce2f9: mov    r10d,DWORD PTR [rbx+0x10]
    0x29ce2fd: mov    ebx,DWORD PTR [rbx+0x14]
    0x29ce300: lea    rsi,[rip+0x57b3c3]        # 2f496ca <typeinfo name for GameCore::Game::GreatPeople+0x6a>
    0x29ce307: mov    eax,0x0
    0x29ce30c: mov    rdi,r14
    0x29ce30f: push   rbx
    0x29ce310: push   r10
    0x29ce312: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29ce317: add    rsp,0x10
    0x29ce31b: mov    rax,r14
    0x29ce31e: add    rsp,0x8
    0x29ce322: pop    rbx
    0x29ce323: pop    r14
    0x29ce325: ret
    0x29ce326: mov    rbx,rax
    0x29ce329: mov    rdi,r14
    0x29ce32c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29ce331: mov    rdi,rbx
    0x29ce334: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ce2d0);
}

// XP2 pending 0x29ce340
String::Basic GreatPeople::TimelineEntry::toLogString() const {
    /* XP2 assembly
    0x29ce340: push   r15
    0x29ce342: push   r14
    0x29ce344: push   r12
    0x29ce346: push   rbx
    0x29ce347: push   rax
    0x29ce348: mov    rbx,rsi
    0x29ce34b: mov    r14,rdi
    0x29ce34e: lea    rsi,[rip+0x42e9fd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29ce355: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29ce35a: cmp    DWORD PTR [rbx],0xffffffff
    0x29ce35d: je     29ce3bd
    0x29ce35f: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29ce364: mov    esi,DWORD PTR [rbx]
    0x29ce366: mov    rdi,rax
    0x29ce369: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x29ce36e: mov    rdi,rax
    0x29ce371: call   1f59490 <GameCore::Definition::GreatPersonIndividual::GetGreatPersonIndividualType() const@plt>
    0x29ce376: mov    r15,rax
    0x29ce379: cmp    DWORD PTR [rbx+0x4],0xffffffff
    0x29ce37d: je     29ce3ca
    0x29ce37f: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x29ce384: mov    esi,DWORD PTR [rbx+0x4]
    0x29ce387: mov    rdi,rax
    0x29ce38a: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x29ce38f: mov    rdi,rax
    0x29ce392: call   1f37600 <GameCore::Definition::GreatPersonClass::GetGreatPersonClassType() const@plt>
    0x29ce397: mov    r12,rax
    0x29ce39a: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x29ce39e: je     29ce3d7
    0x29ce3a0: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x29ce3a5: mov    esi,DWORD PTR [rbx+0x8]
    0x29ce3a8: mov    rdi,rax
    0x29ce3ab: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x29ce3b0: mov    rdi,rax
    0x29ce3b3: call   1ed9330 <GameCore::Definition::Era::GetEraType() const@plt>
    0x29ce3b8: mov    r8,rax
    0x29ce3bb: jmp    29ce3de
    0x29ce3bd: lea    r15,[rip+0x57b381]        # 2f49745 <typeinfo name for GameCore::Game::GreatPeople+0xe5>
    0x29ce3c4: cmp    DWORD PTR [rbx+0x4],0xffffffff
    0x29ce3c8: jne    29ce37f
    0x29ce3ca: lea    r12,[rip+0x57b37b]        # 2f4974c <typeinfo name for GameCore::Game::GreatPeople+0xec>
    0x29ce3d1: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x29ce3d5: jne    29ce3a0
    0x29ce3d7: lea    r8,[rip+0x57b377]        # 2f49755 <typeinfo name for GameCore::Game::GreatPeople+0xf5>
    0x29ce3de: mov    r9d,DWORD PTR [rbx+0xc]
    0x29ce3e2: mov    r10d,DWORD PTR [rbx+0x10]
    0x29ce3e6: mov    ebx,DWORD PTR [rbx+0x14]
    0x29ce3e9: lea    rsi,[rip+0x57b33e]        # 2f4972e <typeinfo name for GameCore::Game::GreatPeople+0xce>
    0x29ce3f0: mov    eax,0x0
    0x29ce3f5: mov    rdi,r14
    0x29ce3f8: mov    rdx,r15
    0x29ce3fb: mov    rcx,r12
    0x29ce3fe: push   rbx
    0x29ce3ff: push   r10
    0x29ce401: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29ce406: add    rsp,0x10
    0x29ce40a: mov    rax,r14
    0x29ce40d: add    rsp,0x8
    0x29ce411: pop    rbx
    0x29ce412: pop    r12
    0x29ce414: pop    r14
    0x29ce416: pop    r15
    0x29ce418: ret
    0x29ce419: mov    rbx,rax
    0x29ce41c: mov    rdi,r14
    0x29ce41f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29ce424: mov    rdi,rbx
    0x29ce427: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29ce340);
}

} // namespace xp2::GameCore::Game
