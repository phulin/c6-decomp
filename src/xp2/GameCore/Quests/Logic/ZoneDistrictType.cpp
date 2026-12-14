#include "xp2/GameCore/Quests/Logic/ZoneDistrictType.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x26ab2a0
ZoneDistrictType::ZoneDistrictType() {
    /* XP2 assembly
    0x26ab2a0: push   r14
    0x26ab2a2: push   rbx
    0x26ab2a3: push   rax
    0x26ab2a4: mov    rbx,rdi
    0x26ab2a7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab2ac: mov    rax,QWORD PTR [rip+0x145dc35]        # 3b08ee8 <vtable for GameCore::Quests::Logic::ZoneDistrictType+0x17388>
    0x26ab2b3: add    rax,0x10
    0x26ab2b7: mov    QWORD PTR [rbx],rax
    0x26ab2ba: lea    rdi,[rbx+0x28]
    0x26ab2be: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab2c3: add    rsp,0x8
    0x26ab2c7: pop    rbx
    0x26ab2c8: pop    r14
    0x26ab2ca: ret
    0x26ab2cb: mov    r14,rax
    0x26ab2ce: mov    rdi,rbx
    0x26ab2d1: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab2d6: mov    rdi,r14
    0x26ab2d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ab2a0);
}

// XP2 pending 0x2c99f50
// XP2 pending 0x2c99fb0
ZoneDistrictType::~ZoneDistrictType() {
    /* XP2 assembly
    0x2c99f50: push   r15
    0x2c99f52: push   r14
    0x2c99f54: push   rbx
    0x2c99f55: mov    rbx,rdi
    0x2c99f58: mov    rax,QWORD PTR [rip+0xe6ef89]        # 3b08ee8 <vtable for GameCore::Quests::Logic::ZoneDistrictType+0x17388>
    0x2c99f5f: add    rax,0x10
    0x2c99f63: mov    QWORD PTR [rbx],rax
    0x2c99f66: lea    r14,[rbx+0x28]
    0x2c99f6a: mov    rdi,r14
    0x2c99f6d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c99f72: mov    rdi,r14
    0x2c99f75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99f7a: mov    rdi,rbx
    0x2c99f7d: pop    rbx
    0x2c99f7e: pop    r14
    0x2c99f80: pop    r15
    0x2c99f82: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c99f87: mov    r15,rax
    0x2c99f8a: mov    rdi,r14
    0x2c99f8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99f92: mov    rdi,rbx
    0x2c99f95: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c99f9a: mov    rdi,r15
    0x2c99f9d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c99fb0: push   rbx
    0x2c99fb1: mov    rbx,rdi
    0x2c99fb4: call   1f8a7a0 <GameCore::Quests::Logic::ZoneDistrictType::~ZoneDistrictType()@plt>
    0x2c99fb9: mov    rdi,rbx
    0x2c99fbc: pop    rbx
    0x2c99fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c99f50);
}

// XP2 pending 0x2c99fd0
void ZoneDistrictType::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c99fd0: push   rbp
    0x2c99fd1: push   r14
    0x2c99fd3: push   rbx
    0x2c99fd4: sub    rsp,0x10
    0x2c99fd8: mov    r14,rdx
    0x2c99fdb: mov    rbx,rsi
    0x2c99fde: mov    DWORD PTR [rsp+0xc],0x1
    0x2c99fe6: lea    rsi,[rsp+0xc]
    0x2c99feb: mov    rdi,rbx
    0x2c99fee: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c99ff3: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c99ff7: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c99ffc: mov    rdi,rbx
    0x2c99fff: mov    esi,ebp
    0x2c9a001: mov    rdx,rax
    0x2c9a004: call   1f009f0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c9a009: add    rsp,0x10
    0x2c9a00d: pop    rbx
    0x2c9a00e: pop    r14
    0x2c9a010: pop    rbp
    0x2c9a011: ret
    */
    xp2::unimplemented(0x2c99fd0);
}

// XP2 pending 0x2c9a020
void ZoneDistrictType::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c9a020: push   r14
    0x2c9a022: push   rbx
    0x2c9a023: push   rax
    0x2c9a024: mov    r14,rdx
    0x2c9a027: mov    rbx,rsi
    0x2c9a02a: lea    rsi,[rsp+0x4]
    0x2c9a02f: mov    rdi,rbx
    0x2c9a032: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c9a037: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c9a03c: mov    rdi,rbx
    0x2c9a03f: mov    rsi,rax
    0x2c9a042: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c9a047: mov    DWORD PTR [r14+0x1c],eax
    0x2c9a04b: add    rsp,0x8
    0x2c9a04f: pop    rbx
    0x2c9a050: pop    r14
    0x2c9a052: ret
    */
    xp2::unimplemented(0x2c9a020);
}

// XP2 pending 0x2c9a060
void ZoneDistrictType::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c9a060: push   r15
    0x2c9a062: push   r14
    0x2c9a064: push   r12
    0x2c9a066: push   rbx
    0x2c9a067: sub    rsp,0x88
    0x2c9a06e: mov    r14,rdx
    0x2c9a071: mov    r15,rsi
    0x2c9a074: mov    rbx,rdi
    0x2c9a077: lea    rsi,[rip+0x162cd4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9a07e: mov    rdi,r14
    0x2c9a081: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a086: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9a08b: mov    r12,rax
    0x2c9a08e: mov    rdi,rbx
    0x2c9a091: call   1e47ea0 <GameCore::Quests::Logic::ZoneDistrictType::GetTypeName() const@plt>
    0x2c9a096: mov    rdi,rax
    0x2c9a099: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9a09e: mov    rdi,r12
    0x2c9a0a1: mov    esi,eax
    0x2c9a0a3: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c9a0a8: mov    rbx,rax
    0x2c9a0ab: test   rbx,rbx
    0x2c9a0ae: je     2c9a11f
    0x2c9a0b0: mov    rdi,rbx
    0x2c9a0b3: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c9a0b8: test   rax,rax
    0x2c9a0bb: je     2c9a11f
    0x2c9a0bd: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c9a0c2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c9a0c6: mov    rdi,rax
    0x2c9a0c9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c9a0ce: mov    r15,rax
    0x2c9a0d1: test   r15,r15
    0x2c9a0d4: je     2c9a11f
    0x2c9a0d6: mov    rdi,rbx
    0x2c9a0d9: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c9a0de: lea    rdi,[rsp+0x8]
    0x2c9a0e3: mov    rsi,rax
    0x2c9a0e6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9a0eb: mov    rdi,r15
    0x2c9a0ee: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c9a0f3: lea    rdi,[rsp+0x8]
    0x2c9a0f8: mov    rsi,rax
    0x2c9a0fb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c9a100: lea    rdi,[rsp+0x8]
    0x2c9a105: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c9a10a: mov    rdi,r14
    0x2c9a10d: mov    rsi,rax
    0x2c9a110: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a115: lea    rdi,[rsp+0x8]
    0x2c9a11a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a11f: add    rsp,0x88
    0x2c9a126: pop    rbx
    0x2c9a127: pop    r12
    0x2c9a129: pop    r14
    0x2c9a12b: pop    r15
    0x2c9a12d: ret
    0x2c9a12e: mov    rbx,rax
    0x2c9a131: lea    rdi,[rsp+0x8]
    0x2c9a136: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a13b: mov    rdi,rbx
    0x2c9a13e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c9a060);
}

// XP2 pending 0x2c9a150
void ZoneDistrictType::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c9a150: push   r15
    0x2c9a152: push   r14
    0x2c9a154: push   r12
    0x2c9a156: push   rbx
    0x2c9a157: sub    rsp,0x88
    0x2c9a15e: mov    r14,rdx
    0x2c9a161: mov    r15,rsi
    0x2c9a164: mov    rbx,rdi
    0x2c9a167: lea    rsi,[rip+0x162be4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9a16e: mov    rdi,r14
    0x2c9a171: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a176: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9a17b: mov    r12,rax
    0x2c9a17e: mov    rdi,rbx
    0x2c9a181: call   1e47ea0 <GameCore::Quests::Logic::ZoneDistrictType::GetTypeName() const@plt>
    0x2c9a186: mov    rdi,rax
    0x2c9a189: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9a18e: mov    rdi,r12
    0x2c9a191: mov    esi,eax
    0x2c9a193: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c9a198: mov    rbx,rax
    0x2c9a19b: test   rbx,rbx
    0x2c9a19e: je     2c9a20f
    0x2c9a1a0: mov    rdi,rbx
    0x2c9a1a3: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c9a1a8: test   rax,rax
    0x2c9a1ab: je     2c9a20f
    0x2c9a1ad: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c9a1b2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c9a1b6: mov    rdi,rax
    0x2c9a1b9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c9a1be: mov    r15,rax
    0x2c9a1c1: test   r15,r15
    0x2c9a1c4: je     2c9a20f
    0x2c9a1c6: mov    rdi,rbx
    0x2c9a1c9: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c9a1ce: lea    rdi,[rsp+0x8]
    0x2c9a1d3: mov    rsi,rax
    0x2c9a1d6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9a1db: mov    rdi,r15
    0x2c9a1de: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c9a1e3: lea    rdi,[rsp+0x8]
    0x2c9a1e8: mov    rsi,rax
    0x2c9a1eb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c9a1f0: lea    rdi,[rsp+0x8]
    0x2c9a1f5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c9a1fa: mov    rdi,r14
    0x2c9a1fd: mov    rsi,rax
    0x2c9a200: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a205: lea    rdi,[rsp+0x8]
    0x2c9a20a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a20f: add    rsp,0x88
    0x2c9a216: pop    rbx
    0x2c9a217: pop    r12
    0x2c9a219: pop    r14
    0x2c9a21b: pop    r15
    0x2c9a21d: ret
    0x2c9a21e: mov    rbx,rax
    0x2c9a221: lea    rdi,[rsp+0x8]
    0x2c9a226: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a22b: mov    rdi,rbx
    0x2c9a22e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c9a150);
}

// XP2 pending 0x2c9a380
bool ZoneDistrictType::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c9a380: mov    esi,edx
    0x2c9a382: jmp    1e068d0 <GameCore::Quests::Logic::ZoneDistrictType::IsAnyDistrictValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c9a380);
}

// XP2 pending 0x2c9a520
void ZoneDistrictType::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c9a520: push   rbx
    0x2c9a521: mov    rbx,rsi
    0x2c9a524: mov    edi,DWORD PTR [rbx+0x8]
    0x2c9a527: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9a52c: mov    rdi,rax
    0x2c9a52f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c9a534: mov    esi,DWORD PTR [rbx+0x4]
    0x2c9a537: mov    rdi,rax
    0x2c9a53a: pop    rbx
    0x2c9a53b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c9a520);
}

// XP2 pending 0x2c9a540
void ZoneDistrictType::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c9a540: ret
    */
    xp2::unimplemented(0x2c9a540);
}

// XP2 pending 0x2c9a640
const char * ZoneDistrictType::GetTypeName() const {
    /* XP2 assembly
    0x2c9a640: lea    rax,[rip+0x268d9c]        # 2f033e3 <typeinfo name for GameCore::Quests::Manager+0x123>
    0x2c9a647: ret
    */
    xp2::unimplemented(0x2c9a640);
}

} // namespace xp2::GameCore::Quests::Logic
