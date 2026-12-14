#include "xp2/GameCore/Quests/Logic/TrainUnitType.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x2c97c30
// XP2 pending 0x2c97cd0
TrainUnitType::~TrainUnitType() {
    /* XP2 assembly
    0x2c97c30: push   r15
    0x2c97c32: push   r14
    0x2c97c34: push   r12
    0x2c97c36: push   rbx
    0x2c97c37: push   rax
    0x2c97c38: mov    r12,rdi
    0x2c97c3b: mov    rax,QWORD PTR [rip+0xe6ec1e]        # 3b06860 <vtable for GameCore::Quests::Logic::TrainUnitType+0x15160>
    0x2c97c42: add    rax,0x10
    0x2c97c46: mov    QWORD PTR [r12],rax
    0x2c97c4a: lea    r14,[r12+0x28]
    0x2c97c4f: mov    rdi,r14
    0x2c97c52: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97c57: lea    r15,[r12+0x38]
    0x2c97c5c: mov    rdi,r15
    0x2c97c5f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97c64: lea    rbx,[r12+0x48]
    0x2c97c69: mov    rdi,rbx
    0x2c97c6c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97c71: mov    rdi,rbx
    0x2c97c74: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97c79: mov    rdi,r15
    0x2c97c7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97c81: mov    rdi,r14
    0x2c97c84: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97c89: mov    rdi,r12
    0x2c97c8c: add    rsp,0x8
    0x2c97c90: pop    rbx
    0x2c97c91: pop    r12
    0x2c97c93: pop    r14
    0x2c97c95: pop    r15
    0x2c97c97: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c97c9c: mov    rbx,rax
    0x2c97c9f: lea    rdi,[r12+0x48]
    0x2c97ca4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97ca9: lea    rdi,[r12+0x38]
    0x2c97cae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97cb3: mov    rdi,r14
    0x2c97cb6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97cbb: mov    rdi,r12
    0x2c97cbe: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c97cc3: mov    rdi,rbx
    0x2c97cc6: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c97cd0: push   rbx
    0x2c97cd1: mov    rbx,rdi
    0x2c97cd4: call   1f940a0 <GameCore::Quests::Logic::TrainUnitType::~TrainUnitType()@plt>
    0x2c97cd9: mov    rdi,rbx
    0x2c97cdc: pop    rbx
    0x2c97cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c97c30);
}

// XP2 pending 0x2c97cf0
void TrainUnitType::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97cf0: push   rbp
    0x2c97cf1: push   r14
    0x2c97cf3: push   rbx
    0x2c97cf4: sub    rsp,0x10
    0x2c97cf8: mov    r14,rdx
    0x2c97cfb: mov    rbx,rsi
    0x2c97cfe: mov    DWORD PTR [rsp+0xc],0x1
    0x2c97d06: lea    rsi,[rsp+0xc]
    0x2c97d0b: mov    rdi,rbx
    0x2c97d0e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c97d13: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c97d17: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97d1c: mov    rdi,rbx
    0x2c97d1f: mov    esi,ebp
    0x2c97d21: mov    rdx,rax
    0x2c97d24: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c97d29: add    rsp,0x10
    0x2c97d2d: pop    rbx
    0x2c97d2e: pop    r14
    0x2c97d30: pop    rbp
    0x2c97d31: ret
    */
    xp2::unimplemented(0x2c97cf0);
}

// XP2 pending 0x2c97d40
void TrainUnitType::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97d40: push   r14
    0x2c97d42: push   rbx
    0x2c97d43: push   rax
    0x2c97d44: mov    r14,rdx
    0x2c97d47: mov    rbx,rsi
    0x2c97d4a: lea    rsi,[rsp+0x4]
    0x2c97d4f: mov    rdi,rbx
    0x2c97d52: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c97d57: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97d5c: mov    rdi,rbx
    0x2c97d5f: mov    rsi,rax
    0x2c97d62: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c97d67: mov    DWORD PTR [r14+0x1c],eax
    0x2c97d6b: add    rsp,0x8
    0x2c97d6f: pop    rbx
    0x2c97d70: pop    r14
    0x2c97d72: ret
    */
    xp2::unimplemented(0x2c97d40);
}

// XP2 pending 0x2c97d80
void TrainUnitType::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c97d80: push   r15
    0x2c97d82: push   r14
    0x2c97d84: push   r12
    0x2c97d86: push   rbx
    0x2c97d87: sub    rsp,0x88
    0x2c97d8e: mov    r14,rdx
    0x2c97d91: mov    r15,rsi
    0x2c97d94: mov    rbx,rdi
    0x2c97d97: lea    rsi,[rip+0x164fb4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c97d9e: mov    rdi,r14
    0x2c97da1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97da6: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c97dab: mov    r12,rax
    0x2c97dae: mov    rdi,rbx
    0x2c97db1: call   1f55f40 <GameCore::Quests::Logic::TrainUnitType::GetTypeName() const@plt>
    0x2c97db6: mov    rdi,rax
    0x2c97db9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c97dbe: mov    rdi,r12
    0x2c97dc1: mov    esi,eax
    0x2c97dc3: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c97dc8: mov    rbx,rax
    0x2c97dcb: test   rbx,rbx
    0x2c97dce: je     2c97e3f
    0x2c97dd0: mov    rdi,rbx
    0x2c97dd3: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c97dd8: test   rax,rax
    0x2c97ddb: je     2c97e3f
    0x2c97ddd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97de2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c97de6: mov    rdi,rax
    0x2c97de9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c97dee: mov    r15,rax
    0x2c97df1: test   r15,r15
    0x2c97df4: je     2c97e3f
    0x2c97df6: mov    rdi,rbx
    0x2c97df9: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c97dfe: lea    rdi,[rsp+0x8]
    0x2c97e03: mov    rsi,rax
    0x2c97e06: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c97e0b: mov    rdi,r15
    0x2c97e0e: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c97e13: lea    rdi,[rsp+0x8]
    0x2c97e18: mov    rsi,rax
    0x2c97e1b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c97e20: lea    rdi,[rsp+0x8]
    0x2c97e25: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c97e2a: mov    rdi,r14
    0x2c97e2d: mov    rsi,rax
    0x2c97e30: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97e35: lea    rdi,[rsp+0x8]
    0x2c97e3a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97e3f: add    rsp,0x88
    0x2c97e46: pop    rbx
    0x2c97e47: pop    r12
    0x2c97e49: pop    r14
    0x2c97e4b: pop    r15
    0x2c97e4d: ret
    0x2c97e4e: mov    rbx,rax
    0x2c97e51: lea    rdi,[rsp+0x8]
    0x2c97e56: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97e5b: mov    rdi,rbx
    0x2c97e5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c97d80);
}

// XP2 pending 0x2c97e70
void TrainUnitType::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c97e70: push   r15
    0x2c97e72: push   r14
    0x2c97e74: push   r12
    0x2c97e76: push   rbx
    0x2c97e77: sub    rsp,0x88
    0x2c97e7e: mov    r14,rdx
    0x2c97e81: mov    r15,rsi
    0x2c97e84: mov    rbx,rdi
    0x2c97e87: lea    rsi,[rip+0x164ec4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c97e8e: mov    rdi,r14
    0x2c97e91: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97e96: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c97e9b: mov    r12,rax
    0x2c97e9e: mov    rdi,rbx
    0x2c97ea1: call   1f55f40 <GameCore::Quests::Logic::TrainUnitType::GetTypeName() const@plt>
    0x2c97ea6: mov    rdi,rax
    0x2c97ea9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c97eae: mov    rdi,r12
    0x2c97eb1: mov    esi,eax
    0x2c97eb3: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c97eb8: mov    rbx,rax
    0x2c97ebb: test   rbx,rbx
    0x2c97ebe: je     2c97f2f
    0x2c97ec0: mov    rdi,rbx
    0x2c97ec3: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c97ec8: test   rax,rax
    0x2c97ecb: je     2c97f2f
    0x2c97ecd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97ed2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c97ed6: mov    rdi,rax
    0x2c97ed9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c97ede: mov    r15,rax
    0x2c97ee1: test   r15,r15
    0x2c97ee4: je     2c97f2f
    0x2c97ee6: mov    rdi,rbx
    0x2c97ee9: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c97eee: lea    rdi,[rsp+0x8]
    0x2c97ef3: mov    rsi,rax
    0x2c97ef6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c97efb: mov    rdi,r15
    0x2c97efe: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c97f03: lea    rdi,[rsp+0x8]
    0x2c97f08: mov    rsi,rax
    0x2c97f0b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c97f10: lea    rdi,[rsp+0x8]
    0x2c97f15: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c97f1a: mov    rdi,r14
    0x2c97f1d: mov    rsi,rax
    0x2c97f20: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97f25: lea    rdi,[rsp+0x8]
    0x2c97f2a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97f2f: add    rsp,0x88
    0x2c97f36: pop    rbx
    0x2c97f37: pop    r12
    0x2c97f39: pop    r14
    0x2c97f3b: pop    r15
    0x2c97f3d: ret
    0x2c97f3e: mov    rbx,rax
    0x2c97f41: lea    rdi,[rsp+0x8]
    0x2c97f46: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97f4b: mov    rdi,rbx
    0x2c97f4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c97e70);
}

// XP2 pending 0x2c982e0
bool TrainUnitType::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c982e0: mov    esi,edx
    0x2c982e2: jmp    1ee8210 <GameCore::Quests::Logic::TrainUnitType::IsAnyUnitValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c982e0);
}

// XP2 pending 0x2c98480
void TrainUnitType::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c98480: push   rbx
    0x2c98481: mov    rbx,rsi
    0x2c98484: mov    edi,DWORD PTR [rbx+0x8]
    0x2c98487: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9848c: mov    rdi,rax
    0x2c9848f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c98494: mov    esi,DWORD PTR [rbx+0x4]
    0x2c98497: mov    rdi,rax
    0x2c9849a: pop    rbx
    0x2c9849b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c98480);
}

// XP2 pending 0x2c984a0
void TrainUnitType::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c984a0: ret
    */
    xp2::unimplemented(0x2c984a0);
}

// XP2 pending 0x2c986e0
const char * TrainUnitType::GetTypeName() const {
    /* XP2 assembly
    0x2c986e0: lea    rax,[rip+0x26ace6]        # 2f033cd <typeinfo name for GameCore::Quests::Manager+0x10d>
    0x2c986e7: ret
    */
    xp2::unimplemented(0x2c986e0);
}

} // namespace xp2::GameCore::Quests::Logic
