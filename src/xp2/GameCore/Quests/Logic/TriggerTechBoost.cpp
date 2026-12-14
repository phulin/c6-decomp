#include "xp2/GameCore/Quests/Logic/TriggerTechBoost.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x2c995f0
// XP2 pending 0x2c99660
TriggerTechBoost::~TriggerTechBoost() {
    /* XP2 assembly
    0x2c995f0: push   r15
    0x2c995f2: push   r14
    0x2c995f4: push   rbx
    0x2c995f5: mov    r15,rdi
    0x2c995f8: mov    rax,QWORD PTR [rip+0xe75e69]        # 3b0f468 <vtable for GameCore::Quests::Logic::TriggerTechBoost+0x1da28>
    0x2c995ff: add    rax,0x10
    0x2c99603: mov    QWORD PTR [r15],rax
    0x2c99606: lea    r14,[r15+0x28]
    0x2c9960a: mov    rdi,r14
    0x2c9960d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c99612: lea    rbx,[r15+0x38]
    0x2c99616: mov    rdi,rbx
    0x2c99619: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9961e: mov    rdi,rbx
    0x2c99621: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99626: mov    rdi,r14
    0x2c99629: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9962e: mov    rdi,r15
    0x2c99631: pop    rbx
    0x2c99632: pop    r14
    0x2c99634: pop    r15
    0x2c99636: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c9963b: mov    rbx,rax
    0x2c9963e: lea    rdi,[r15+0x38]
    0x2c99642: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99647: mov    rdi,r14
    0x2c9964a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9964f: mov    rdi,r15
    0x2c99652: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c99657: mov    rdi,rbx
    0x2c9965a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c99660: push   rbx
    0x2c99661: mov    rbx,rdi
    0x2c99664: call   1f8dc40 <GameCore::Quests::Logic::TriggerTechBoost::~TriggerTechBoost()@plt>
    0x2c99669: mov    rdi,rbx
    0x2c9966c: pop    rbx
    0x2c9966d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c995f0);
}

// XP2 pending 0x2c99680
void TriggerTechBoost::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c99680: push   rbp
    0x2c99681: push   r14
    0x2c99683: push   rbx
    0x2c99684: sub    rsp,0x10
    0x2c99688: mov    r14,rdx
    0x2c9968b: mov    rbx,rsi
    0x2c9968e: mov    DWORD PTR [rsp+0xc],0x1
    0x2c99696: lea    rsi,[rsp+0xc]
    0x2c9969b: mov    rdi,rbx
    0x2c9969e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c996a3: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c996a7: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c996ac: mov    rdi,rbx
    0x2c996af: mov    esi,ebp
    0x2c996b1: mov    rdx,rax
    0x2c996b4: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2c996b9: add    rsp,0x10
    0x2c996bd: pop    rbx
    0x2c996be: pop    r14
    0x2c996c0: pop    rbp
    0x2c996c1: ret
    */
    xp2::unimplemented(0x2c99680);
}

// XP2 pending 0x2c996d0
void TriggerTechBoost::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c996d0: push   r14
    0x2c996d2: push   rbx
    0x2c996d3: push   rax
    0x2c996d4: mov    r14,rdx
    0x2c996d7: mov    rbx,rsi
    0x2c996da: lea    rsi,[rsp+0x4]
    0x2c996df: mov    rdi,rbx
    0x2c996e2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c996e7: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c996ec: mov    rdi,rbx
    0x2c996ef: mov    rsi,rax
    0x2c996f2: call   1f874b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2c996f7: mov    DWORD PTR [r14+0x1c],eax
    0x2c996fb: add    rsp,0x8
    0x2c996ff: pop    rbx
    0x2c99700: pop    r14
    0x2c99702: ret
    */
    xp2::unimplemented(0x2c996d0);
}

// XP2 pending 0x2c99710
void TriggerTechBoost::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c99710: push   r15
    0x2c99712: push   r14
    0x2c99714: push   r12
    0x2c99716: push   rbx
    0x2c99717: sub    rsp,0x88
    0x2c9971e: mov    r14,rdx
    0x2c99721: mov    r15,rsi
    0x2c99724: mov    rbx,rdi
    0x2c99727: lea    rsi,[rip+0x163624]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9972e: mov    rdi,r14
    0x2c99731: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c99736: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9973b: mov    r12,rax
    0x2c9973e: mov    rdi,rbx
    0x2c99741: call   1f35b90 <GameCore::Quests::Logic::TriggerTechBoost::GetTypeName() const@plt>
    0x2c99746: mov    rdi,rax
    0x2c99749: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9974e: mov    rdi,r12
    0x2c99751: mov    esi,eax
    0x2c99753: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c99758: mov    rbx,rax
    0x2c9975b: test   rbx,rbx
    0x2c9975e: je     2c997cf
    0x2c99760: mov    rdi,rbx
    0x2c99763: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c99768: test   rax,rax
    0x2c9976b: je     2c997cf
    0x2c9976d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c99772: mov    esi,DWORD PTR [r15+0x1c]
    0x2c99776: mov    rdi,rax
    0x2c99779: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c9977e: mov    r15,rax
    0x2c99781: test   r15,r15
    0x2c99784: je     2c997cf
    0x2c99786: mov    rdi,rbx
    0x2c99789: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c9978e: lea    rdi,[rsp+0x8]
    0x2c99793: mov    rsi,rax
    0x2c99796: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9979b: mov    rdi,r15
    0x2c9979e: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c997a3: lea    rdi,[rsp+0x8]
    0x2c997a8: mov    rsi,rax
    0x2c997ab: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c997b0: lea    rdi,[rsp+0x8]
    0x2c997b5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c997ba: mov    rdi,r14
    0x2c997bd: mov    rsi,rax
    0x2c997c0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c997c5: lea    rdi,[rsp+0x8]
    0x2c997ca: call   1e2f960 <Localization::String::~String()@plt>
    0x2c997cf: add    rsp,0x88
    0x2c997d6: pop    rbx
    0x2c997d7: pop    r12
    0x2c997d9: pop    r14
    0x2c997db: pop    r15
    0x2c997dd: ret
    0x2c997de: mov    rbx,rax
    0x2c997e1: lea    rdi,[rsp+0x8]
    0x2c997e6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c997eb: mov    rdi,rbx
    0x2c997ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c99710);
}

// XP2 pending 0x2c99800
void TriggerTechBoost::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c99800: push   r15
    0x2c99802: push   r14
    0x2c99804: push   r12
    0x2c99806: push   rbx
    0x2c99807: sub    rsp,0x88
    0x2c9980e: mov    r14,rdx
    0x2c99811: mov    r15,rsi
    0x2c99814: mov    rbx,rdi
    0x2c99817: lea    rsi,[rip+0x163534]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9981e: mov    rdi,r14
    0x2c99821: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c99826: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9982b: mov    r12,rax
    0x2c9982e: mov    rdi,rbx
    0x2c99831: call   1f35b90 <GameCore::Quests::Logic::TriggerTechBoost::GetTypeName() const@plt>
    0x2c99836: mov    rdi,rax
    0x2c99839: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9983e: mov    rdi,r12
    0x2c99841: mov    esi,eax
    0x2c99843: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c99848: mov    rbx,rax
    0x2c9984b: test   rbx,rbx
    0x2c9984e: je     2c998bf
    0x2c99850: mov    rdi,rbx
    0x2c99853: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c99858: test   rax,rax
    0x2c9985b: je     2c998bf
    0x2c9985d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c99862: mov    esi,DWORD PTR [r15+0x1c]
    0x2c99866: mov    rdi,rax
    0x2c99869: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c9986e: mov    r15,rax
    0x2c99871: test   r15,r15
    0x2c99874: je     2c998bf
    0x2c99876: mov    rdi,rbx
    0x2c99879: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c9987e: lea    rdi,[rsp+0x8]
    0x2c99883: mov    rsi,rax
    0x2c99886: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9988b: mov    rdi,r15
    0x2c9988e: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c99893: lea    rdi,[rsp+0x8]
    0x2c99898: mov    rsi,rax
    0x2c9989b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c998a0: lea    rdi,[rsp+0x8]
    0x2c998a5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c998aa: mov    rdi,r14
    0x2c998ad: mov    rsi,rax
    0x2c998b0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c998b5: lea    rdi,[rsp+0x8]
    0x2c998ba: call   1e2f960 <Localization::String::~String()@plt>
    0x2c998bf: add    rsp,0x88
    0x2c998c6: pop    rbx
    0x2c998c7: pop    r12
    0x2c998c9: pop    r14
    0x2c998cb: pop    r15
    0x2c998cd: ret
    0x2c998ce: mov    rbx,rax
    0x2c998d1: lea    rdi,[rsp+0x8]
    0x2c998d6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c998db: mov    rdi,rbx
    0x2c998de: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c99800);
}

// XP2 pending 0x2c99b40
bool TriggerTechBoost::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c99b40: mov    esi,edx
    0x2c99b42: jmp    1e8a7e0 <GameCore::Quests::Logic::TriggerTechBoost::IsAnyBoostValid(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c99b40);
}

// XP2 pending 0x2c99ce0
void TriggerTechBoost::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c99ce0: push   rbx
    0x2c99ce1: mov    rbx,rsi
    0x2c99ce4: mov    edi,DWORD PTR [rbx+0x8]
    0x2c99ce7: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c99cec: mov    rdi,rax
    0x2c99cef: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c99cf4: mov    esi,DWORD PTR [rbx+0x4]
    0x2c99cf7: mov    rdi,rax
    0x2c99cfa: pop    rbx
    0x2c99cfb: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c99ce0);
}

// XP2 pending 0x2c99d00
void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c99d00: ret
    */
    xp2::unimplemented(0x2c99d00);
}

// XP2 pending 0x2c99da0
const char * TriggerTechBoost::GetTypeName() const {
    /* XP2 assembly
    0x2c99da0: lea    rax,[rip+0x269655]        # 2f033fc <typeinfo name for GameCore::Quests::Manager+0x13c>
    0x2c99da7: ret
    */
    xp2::unimplemented(0x2c99da0);
}

} // namespace xp2::GameCore::Quests::Logic
