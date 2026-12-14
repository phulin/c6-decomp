#include "xp2/GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x26ab3a0
RecruitGreatPersonClass::RecruitGreatPersonClass() {
    /* XP2 assembly
    0x26ab3a0: push   r14
    0x26ab3a2: push   rbx
    0x26ab3a3: push   rax
    0x26ab3a4: mov    rbx,rdi
    0x26ab3a7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab3ac: mov    rax,QWORD PTR [rip+0x14718fd]        # 3b1ccb0 <vtable for GameCore::Quests::Logic::RecruitGreatPersonClass+0x2b7f0>
    0x26ab3b3: add    rax,0x10
    0x26ab3b7: mov    QWORD PTR [rbx],rax
    0x26ab3ba: lea    rdi,[rbx+0x28]
    0x26ab3be: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab3c3: add    rsp,0x8
    0x26ab3c7: pop    rbx
    0x26ab3c8: pop    r14
    0x26ab3ca: ret
    0x26ab3cb: mov    r14,rax
    0x26ab3ce: mov    rdi,rbx
    0x26ab3d1: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab3d6: mov    rdi,r14
    0x26ab3d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ab3a0);
}

// XP2 pending 0x2c96940
// XP2 pending 0x2c969a0
RecruitGreatPersonClass::~RecruitGreatPersonClass() {
    /* XP2 assembly
    0x2c96940: push   r15
    0x2c96942: push   r14
    0x2c96944: push   rbx
    0x2c96945: mov    rbx,rdi
    0x2c96948: mov    rax,QWORD PTR [rip+0xe86361]        # 3b1ccb0 <vtable for GameCore::Quests::Logic::RecruitGreatPersonClass+0x2b7f0>
    0x2c9694f: add    rax,0x10
    0x2c96953: mov    QWORD PTR [rbx],rax
    0x2c96956: lea    r14,[rbx+0x28]
    0x2c9695a: mov    rdi,r14
    0x2c9695d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c96962: mov    rdi,r14
    0x2c96965: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9696a: mov    rdi,rbx
    0x2c9696d: pop    rbx
    0x2c9696e: pop    r14
    0x2c96970: pop    r15
    0x2c96972: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c96977: mov    r15,rax
    0x2c9697a: mov    rdi,r14
    0x2c9697d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c96982: mov    rdi,rbx
    0x2c96985: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c9698a: mov    rdi,r15
    0x2c9698d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c969a0: push   rbx
    0x2c969a1: mov    rbx,rdi
    0x2c969a4: call   1e7c610 <GameCore::Quests::Logic::RecruitGreatPersonClass::~RecruitGreatPersonClass()@plt>
    0x2c969a9: mov    rdi,rbx
    0x2c969ac: pop    rbx
    0x2c969ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c96940);
}

// XP2 pending 0x2c969c0
void RecruitGreatPersonClass::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c969c0: push   rbp
    0x2c969c1: push   r14
    0x2c969c3: push   rbx
    0x2c969c4: sub    rsp,0x10
    0x2c969c8: mov    r14,rdx
    0x2c969cb: mov    rbx,rsi
    0x2c969ce: mov    DWORD PTR [rsp+0xc],0x1
    0x2c969d6: lea    rsi,[rsp+0xc]
    0x2c969db: mov    rdi,rbx
    0x2c969de: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c969e3: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c969e7: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c969ec: mov    rdi,rbx
    0x2c969ef: mov    esi,ebp
    0x2c969f1: mov    rdx,rax
    0x2c969f4: call   1f4ff40 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c969f9: add    rsp,0x10
    0x2c969fd: pop    rbx
    0x2c969fe: pop    r14
    0x2c96a00: pop    rbp
    0x2c96a01: ret
    */
    xp2::unimplemented(0x2c969c0);
}

// XP2 pending 0x2c96a10
void RecruitGreatPersonClass::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96a10: push   r14
    0x2c96a12: push   rbx
    0x2c96a13: push   rax
    0x2c96a14: mov    r14,rdx
    0x2c96a17: mov    rbx,rsi
    0x2c96a1a: lea    rsi,[rsp+0x4]
    0x2c96a1f: mov    rdi,rbx
    0x2c96a22: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96a27: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c96a2c: mov    rdi,rbx
    0x2c96a2f: mov    rsi,rax
    0x2c96a32: call   1f551e0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c96a37: mov    DWORD PTR [r14+0x1c],eax
    0x2c96a3b: add    rsp,0x8
    0x2c96a3f: pop    rbx
    0x2c96a40: pop    r14
    0x2c96a42: ret
    */
    xp2::unimplemented(0x2c96a10);
}

// XP2 pending 0x2c96a50
void RecruitGreatPersonClass::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c96a50: push   r15
    0x2c96a52: push   r14
    0x2c96a54: push   r12
    0x2c96a56: push   rbx
    0x2c96a57: sub    rsp,0x88
    0x2c96a5e: mov    r14,rdx
    0x2c96a61: mov    r15,rsi
    0x2c96a64: mov    rbx,rdi
    0x2c96a67: lea    rsi,[rip+0x1662e4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c96a6e: mov    rdi,r14
    0x2c96a71: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96a76: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c96a7b: mov    r12,rax
    0x2c96a7e: mov    rdi,rbx
    0x2c96a81: call   1f60810 <GameCore::Quests::Logic::RecruitGreatPersonClass::GetTypeName() const@plt>
    0x2c96a86: mov    rdi,rax
    0x2c96a89: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c96a8e: mov    rdi,r12
    0x2c96a91: mov    esi,eax
    0x2c96a93: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c96a98: mov    rbx,rax
    0x2c96a9b: test   rbx,rbx
    0x2c96a9e: je     2c96b0f
    0x2c96aa0: mov    rdi,rbx
    0x2c96aa3: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c96aa8: test   rax,rax
    0x2c96aab: je     2c96b0f
    0x2c96aad: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c96ab2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c96ab6: mov    rdi,rax
    0x2c96ab9: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c96abe: mov    r15,rax
    0x2c96ac1: test   r15,r15
    0x2c96ac4: je     2c96b0f
    0x2c96ac6: mov    rdi,rbx
    0x2c96ac9: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c96ace: lea    rdi,[rsp+0x8]
    0x2c96ad3: mov    rsi,rax
    0x2c96ad6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c96adb: mov    rdi,r15
    0x2c96ade: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c96ae3: lea    rdi,[rsp+0x8]
    0x2c96ae8: mov    rsi,rax
    0x2c96aeb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c96af0: lea    rdi,[rsp+0x8]
    0x2c96af5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c96afa: mov    rdi,r14
    0x2c96afd: mov    rsi,rax
    0x2c96b00: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96b05: lea    rdi,[rsp+0x8]
    0x2c96b0a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96b0f: add    rsp,0x88
    0x2c96b16: pop    rbx
    0x2c96b17: pop    r12
    0x2c96b19: pop    r14
    0x2c96b1b: pop    r15
    0x2c96b1d: ret
    0x2c96b1e: mov    rbx,rax
    0x2c96b21: lea    rdi,[rsp+0x8]
    0x2c96b26: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96b2b: mov    rdi,rbx
    0x2c96b2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c96a50);
}

// XP2 pending 0x2c96b40
void RecruitGreatPersonClass::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c96b40: push   r15
    0x2c96b42: push   r14
    0x2c96b44: push   r12
    0x2c96b46: push   rbx
    0x2c96b47: sub    rsp,0x88
    0x2c96b4e: mov    r14,rdx
    0x2c96b51: mov    r15,rsi
    0x2c96b54: mov    rbx,rdi
    0x2c96b57: lea    rsi,[rip+0x1661f4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c96b5e: mov    rdi,r14
    0x2c96b61: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96b66: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c96b6b: mov    r12,rax
    0x2c96b6e: mov    rdi,rbx
    0x2c96b71: call   1f60810 <GameCore::Quests::Logic::RecruitGreatPersonClass::GetTypeName() const@plt>
    0x2c96b76: mov    rdi,rax
    0x2c96b79: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c96b7e: mov    rdi,r12
    0x2c96b81: mov    esi,eax
    0x2c96b83: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c96b88: mov    rbx,rax
    0x2c96b8b: test   rbx,rbx
    0x2c96b8e: je     2c96c18
    0x2c96b94: mov    rdi,rbx
    0x2c96b97: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c96b9c: test   rax,rax
    0x2c96b9f: je     2c96c18
    0x2c96ba1: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c96ba6: mov    esi,DWORD PTR [r15+0x1c]
    0x2c96baa: mov    rdi,rax
    0x2c96bad: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c96bb2: mov    r15,rax
    0x2c96bb5: test   r15,r15
    0x2c96bb8: je     2c96c18
    0x2c96bba: mov    rdi,rbx
    0x2c96bbd: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c96bc2: lea    rdi,[rsp+0x8]
    0x2c96bc7: mov    rsi,rax
    0x2c96bca: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c96bcf: mov    rdi,r15
    0x2c96bd2: call   1fa6cf0 <GameCore::Definition::GreatPersonClass::GetIconString() const@plt>
    0x2c96bd7: lea    rdi,[rsp+0x8]
    0x2c96bdc: mov    rsi,rax
    0x2c96bdf: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c96be4: mov    rdi,r15
    0x2c96be7: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c96bec: lea    rdi,[rsp+0x8]
    0x2c96bf1: mov    rsi,rax
    0x2c96bf4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c96bf9: lea    rdi,[rsp+0x8]
    0x2c96bfe: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c96c03: mov    rdi,r14
    0x2c96c06: mov    rsi,rax
    0x2c96c09: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96c0e: lea    rdi,[rsp+0x8]
    0x2c96c13: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96c18: add    rsp,0x88
    0x2c96c1f: pop    rbx
    0x2c96c20: pop    r12
    0x2c96c22: pop    r14
    0x2c96c24: pop    r15
    0x2c96c26: ret
    0x2c96c27: mov    rbx,rax
    0x2c96c2a: lea    rdi,[rsp+0x8]
    0x2c96c2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96c34: mov    rdi,rbx
    0x2c96c37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c96b40);
}

// XP2 pending 0x2c96dc0
bool RecruitGreatPersonClass::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c96dc0: mov    esi,edx
    0x2c96dc2: jmp    1f7ce60 <GameCore::Quests::Logic::RecruitGreatPersonClass::IsAnyClassValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c96dc0);
}

// XP2 pending 0x2c96f70
void RecruitGreatPersonClass::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96f70: push   rbx
    0x2c96f71: mov    rbx,rsi
    0x2c96f74: mov    edi,DWORD PTR [rbx+0x8]
    0x2c96f77: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c96f7c: mov    rdi,rax
    0x2c96f7f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c96f84: mov    esi,DWORD PTR [rbx+0x4]
    0x2c96f87: mov    rdi,rax
    0x2c96f8a: pop    rbx
    0x2c96f8b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c96f70);
}

// XP2 pending 0x2c96f90
void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96f90: ret
    */
    xp2::unimplemented(0x2c96f90);
}

// XP2 pending 0x2c97060
const char * RecruitGreatPersonClass::GetTypeName() const {
    /* XP2 assembly
    0x2c97060: lea    rax,[rip+0x26c3c8]        # 2f0342f <typeinfo name for GameCore::Quests::Manager+0x16f>
    0x2c97067: ret
    */
    xp2::unimplemented(0x2c97060);
}

} // namespace xp2::GameCore::Quests::Logic
