#include "xp2/GameCore/Quests/Logic/TriggerCivicBoost.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x2c98cc0
// XP2 pending 0x2c98d30
TriggerCivicBoost::~TriggerCivicBoost() {
    /* XP2 assembly
    0x2c98cc0: push   r15
    0x2c98cc2: push   r14
    0x2c98cc4: push   rbx
    0x2c98cc5: mov    r15,rdi
    0x2c98cc8: mov    rax,QWORD PTR [rip+0xe786f9]        # 3b113c8 <vtable for GameCore::Quests::Logic::TriggerCivicBoost+0x1faa8>
    0x2c98ccf: add    rax,0x10
    0x2c98cd3: mov    QWORD PTR [r15],rax
    0x2c98cd6: lea    r14,[r15+0x28]
    0x2c98cda: mov    rdi,r14
    0x2c98cdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c98ce2: lea    rbx,[r15+0x38]
    0x2c98ce6: mov    rdi,rbx
    0x2c98ce9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c98cee: mov    rdi,rbx
    0x2c98cf1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98cf6: mov    rdi,r14
    0x2c98cf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98cfe: mov    rdi,r15
    0x2c98d01: pop    rbx
    0x2c98d02: pop    r14
    0x2c98d04: pop    r15
    0x2c98d06: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c98d0b: mov    rbx,rax
    0x2c98d0e: lea    rdi,[r15+0x38]
    0x2c98d12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98d17: mov    rdi,r14
    0x2c98d1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98d1f: mov    rdi,r15
    0x2c98d22: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c98d27: mov    rdi,rbx
    0x2c98d2a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c98d30: push   rbx
    0x2c98d31: mov    rbx,rdi
    0x2c98d34: call   1eda5e0 <GameCore::Quests::Logic::TriggerCivicBoost::~TriggerCivicBoost()@plt>
    0x2c98d39: mov    rdi,rbx
    0x2c98d3c: pop    rbx
    0x2c98d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c98cc0);
}

// XP2 pending 0x2c98d50
void TriggerCivicBoost::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c98d50: push   rbp
    0x2c98d51: push   r14
    0x2c98d53: push   rbx
    0x2c98d54: sub    rsp,0x10
    0x2c98d58: mov    r14,rdx
    0x2c98d5b: mov    rbx,rsi
    0x2c98d5e: mov    DWORD PTR [rsp+0xc],0x1
    0x2c98d66: lea    rsi,[rsp+0xc]
    0x2c98d6b: mov    rdi,rbx
    0x2c98d6e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c98d73: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c98d77: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98d7c: mov    rdi,rbx
    0x2c98d7f: mov    esi,ebp
    0x2c98d81: mov    rdx,rax
    0x2c98d84: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2c98d89: add    rsp,0x10
    0x2c98d8d: pop    rbx
    0x2c98d8e: pop    r14
    0x2c98d90: pop    rbp
    0x2c98d91: ret
    */
    xp2::unimplemented(0x2c98d50);
}

// XP2 pending 0x2c98da0
void TriggerCivicBoost::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c98da0: push   r14
    0x2c98da2: push   rbx
    0x2c98da3: push   rax
    0x2c98da4: mov    r14,rdx
    0x2c98da7: mov    rbx,rsi
    0x2c98daa: lea    rsi,[rsp+0x4]
    0x2c98daf: mov    rdi,rbx
    0x2c98db2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c98db7: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98dbc: mov    rdi,rbx
    0x2c98dbf: mov    rsi,rax
    0x2c98dc2: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2c98dc7: mov    DWORD PTR [r14+0x1c],eax
    0x2c98dcb: add    rsp,0x8
    0x2c98dcf: pop    rbx
    0x2c98dd0: pop    r14
    0x2c98dd2: ret
    */
    xp2::unimplemented(0x2c98da0);
}

// XP2 pending 0x2c98de0
void TriggerCivicBoost::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c98de0: push   r15
    0x2c98de2: push   r14
    0x2c98de4: push   r12
    0x2c98de6: push   rbx
    0x2c98de7: sub    rsp,0x88
    0x2c98dee: mov    r14,rdx
    0x2c98df1: mov    r15,rsi
    0x2c98df4: mov    rbx,rdi
    0x2c98df7: lea    rsi,[rip+0x163f54]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c98dfe: mov    rdi,r14
    0x2c98e01: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98e06: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c98e0b: mov    r12,rax
    0x2c98e0e: mov    rdi,rbx
    0x2c98e11: call   1f79db0 <GameCore::Quests::Logic::TriggerCivicBoost::GetTypeName() const@plt>
    0x2c98e16: mov    rdi,rax
    0x2c98e19: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c98e1e: mov    rdi,r12
    0x2c98e21: mov    esi,eax
    0x2c98e23: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c98e28: mov    rbx,rax
    0x2c98e2b: test   rbx,rbx
    0x2c98e2e: je     2c98e9f
    0x2c98e30: mov    rdi,rbx
    0x2c98e33: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c98e38: test   rax,rax
    0x2c98e3b: je     2c98e9f
    0x2c98e3d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98e42: mov    esi,DWORD PTR [r15+0x1c]
    0x2c98e46: mov    rdi,rax
    0x2c98e49: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c98e4e: mov    r15,rax
    0x2c98e51: test   r15,r15
    0x2c98e54: je     2c98e9f
    0x2c98e56: mov    rdi,rbx
    0x2c98e59: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c98e5e: lea    rdi,[rsp+0x8]
    0x2c98e63: mov    rsi,rax
    0x2c98e66: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c98e6b: mov    rdi,r15
    0x2c98e6e: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2c98e73: lea    rdi,[rsp+0x8]
    0x2c98e78: mov    rsi,rax
    0x2c98e7b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c98e80: lea    rdi,[rsp+0x8]
    0x2c98e85: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c98e8a: mov    rdi,r14
    0x2c98e8d: mov    rsi,rax
    0x2c98e90: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98e95: lea    rdi,[rsp+0x8]
    0x2c98e9a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98e9f: add    rsp,0x88
    0x2c98ea6: pop    rbx
    0x2c98ea7: pop    r12
    0x2c98ea9: pop    r14
    0x2c98eab: pop    r15
    0x2c98ead: ret
    0x2c98eae: mov    rbx,rax
    0x2c98eb1: lea    rdi,[rsp+0x8]
    0x2c98eb6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98ebb: mov    rdi,rbx
    0x2c98ebe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c98de0);
}

// XP2 pending 0x2c98ed0
void TriggerCivicBoost::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c98ed0: push   r15
    0x2c98ed2: push   r14
    0x2c98ed4: push   r12
    0x2c98ed6: push   rbx
    0x2c98ed7: sub    rsp,0x88
    0x2c98ede: mov    r14,rdx
    0x2c98ee1: mov    r15,rsi
    0x2c98ee4: mov    rbx,rdi
    0x2c98ee7: lea    rsi,[rip+0x163e64]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c98eee: mov    rdi,r14
    0x2c98ef1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98ef6: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c98efb: mov    r12,rax
    0x2c98efe: mov    rdi,rbx
    0x2c98f01: call   1f79db0 <GameCore::Quests::Logic::TriggerCivicBoost::GetTypeName() const@plt>
    0x2c98f06: mov    rdi,rax
    0x2c98f09: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c98f0e: mov    rdi,r12
    0x2c98f11: mov    esi,eax
    0x2c98f13: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c98f18: mov    rbx,rax
    0x2c98f1b: test   rbx,rbx
    0x2c98f1e: je     2c98f8f
    0x2c98f20: mov    rdi,rbx
    0x2c98f23: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c98f28: test   rax,rax
    0x2c98f2b: je     2c98f8f
    0x2c98f2d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98f32: mov    esi,DWORD PTR [r15+0x1c]
    0x2c98f36: mov    rdi,rax
    0x2c98f39: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c98f3e: mov    r15,rax
    0x2c98f41: test   r15,r15
    0x2c98f44: je     2c98f8f
    0x2c98f46: mov    rdi,rbx
    0x2c98f49: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c98f4e: lea    rdi,[rsp+0x8]
    0x2c98f53: mov    rsi,rax
    0x2c98f56: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c98f5b: mov    rdi,r15
    0x2c98f5e: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2c98f63: lea    rdi,[rsp+0x8]
    0x2c98f68: mov    rsi,rax
    0x2c98f6b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c98f70: lea    rdi,[rsp+0x8]
    0x2c98f75: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c98f7a: mov    rdi,r14
    0x2c98f7d: mov    rsi,rax
    0x2c98f80: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98f85: lea    rdi,[rsp+0x8]
    0x2c98f8a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98f8f: add    rsp,0x88
    0x2c98f96: pop    rbx
    0x2c98f97: pop    r12
    0x2c98f99: pop    r14
    0x2c98f9b: pop    r15
    0x2c98f9d: ret
    0x2c98f9e: mov    rbx,rax
    0x2c98fa1: lea    rdi,[rsp+0x8]
    0x2c98fa6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98fab: mov    rdi,rbx
    0x2c98fae: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c98ed0);
}

// XP2 pending 0x2c991e0
bool TriggerCivicBoost::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c991e0: mov    esi,edx
    0x2c991e2: jmp    1ec32d0 <GameCore::Quests::Logic::TriggerCivicBoost::IsAnyBoostValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c991e0);
}

// XP2 pending 0x2c99380
void TriggerCivicBoost::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c99380: push   rbx
    0x2c99381: mov    rbx,rsi
    0x2c99384: mov    edi,DWORD PTR [rbx+0x8]
    0x2c99387: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9938c: mov    rdi,rax
    0x2c9938f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c99394: mov    esi,DWORD PTR [rbx+0x4]
    0x2c99397: mov    rdi,rax
    0x2c9939a: pop    rbx
    0x2c9939b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c99380);
}

// XP2 pending 0x2c993a0
void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c993a0: ret
    */
    xp2::unimplemented(0x2c993a0);
}

// XP2 pending 0x2c99440
const char * TriggerCivicBoost::GetTypeName() const {
    /* XP2 assembly
    0x2c99440: lea    rax,[rip+0x269fce]        # 2f03415 <typeinfo name for GameCore::Quests::Manager+0x155>
    0x2c99447: ret
    */
    xp2::unimplemented(0x2c99440);
}

} // namespace xp2::GameCore::Quests::Logic
