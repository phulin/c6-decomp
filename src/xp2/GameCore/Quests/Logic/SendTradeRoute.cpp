#include "xp2/GameCore/Quests/Logic/SendTradeRoute.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x26ab1a0
SendTradeRoute::SendTradeRoute() {
    /* XP2 assembly
    0x26ab1a0: push   r14
    0x26ab1a2: push   rbx
    0x26ab1a3: push   rax
    0x26ab1a4: mov    rbx,rdi
    0x26ab1a7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab1ac: mov    rax,QWORD PTR [rip+0x1464e95]        # 3b10048 <vtable for GameCore::Quests::Logic::SendTradeRoute+0x1ea68>
    0x26ab1b3: add    rax,0x10
    0x26ab1b7: mov    QWORD PTR [rbx],rax
    0x26ab1ba: lea    rdi,[rbx+0x28]
    0x26ab1be: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab1c3: add    rsp,0x8
    0x26ab1c7: pop    rbx
    0x26ab1c8: pop    r14
    0x26ab1ca: ret
    0x26ab1cb: mov    r14,rax
    0x26ab1ce: mov    rdi,rbx
    0x26ab1d1: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab1d6: mov    rdi,r14
    0x26ab1d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ab1a0);
}

// XP2 pending 0x2c97820
// XP2 pending 0x2c97880
SendTradeRoute::~SendTradeRoute() {
    /* XP2 assembly
    0x2c97820: push   r15
    0x2c97822: push   r14
    0x2c97824: push   rbx
    0x2c97825: mov    rbx,rdi
    0x2c97828: mov    rax,QWORD PTR [rip+0xe78819]        # 3b10048 <vtable for GameCore::Quests::Logic::SendTradeRoute+0x1ea68>
    0x2c9782f: add    rax,0x10
    0x2c97833: mov    QWORD PTR [rbx],rax
    0x2c97836: lea    r14,[rbx+0x28]
    0x2c9783a: mov    rdi,r14
    0x2c9783d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97842: mov    rdi,r14
    0x2c97845: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9784a: mov    rdi,rbx
    0x2c9784d: pop    rbx
    0x2c9784e: pop    r14
    0x2c97850: pop    r15
    0x2c97852: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c97857: mov    r15,rax
    0x2c9785a: mov    rdi,r14
    0x2c9785d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97862: mov    rdi,rbx
    0x2c97865: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c9786a: mov    rdi,r15
    0x2c9786d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c97880: push   rbx
    0x2c97881: mov    rbx,rdi
    0x2c97884: call   1ea4680 <GameCore::Quests::Logic::SendTradeRoute::~SendTradeRoute()@plt>
    0x2c97889: mov    rdi,rbx
    0x2c9788c: pop    rbx
    0x2c9788d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c97820);
}

// XP2 pending 0x2c97a60
void SendTradeRoute::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    /* XP2 assembly
    0x2c97a60: ret
    */
    xp2::unimplemented(0x2c97a60);
}

// XP2 pending 0x2c97a90
void SendTradeRoute::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c97a90: ret
    */
    xp2::unimplemented(0x2c97a90);
}

// XP2 pending 0x2c97ae0
const char * SendTradeRoute::GetTypeName() const {
    /* XP2 assembly
    0x2c97ae0: lea    rax,[rip+0x26b8b4]        # 2f0339b <typeinfo name for GameCore::Quests::Manager+0xdb>
    0x2c97ae7: ret
    */
    xp2::unimplemented(0x2c97ae0);
}

// XP2 pending 0x2c97af0
void SendTradeRoute::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97af0: ret
    */
    xp2::unimplemented(0x2c97af0);
}

// XP2 pending 0x2c97b00
void SendTradeRoute::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97b00: ret
    */
    xp2::unimplemented(0x2c97b00);
}

} // namespace xp2::GameCore::Quests::Logic
