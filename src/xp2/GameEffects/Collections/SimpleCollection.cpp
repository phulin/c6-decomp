#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2327210
void SimpleCollection::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2327210: ret
    */
    xp2::unimplemented(0x2327210);
}

// XP2 pending 0x2327220
bool SimpleCollection::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2327220: xor    eax,eax
    0x2327222: ret
    */
    xp2::unimplemented(0x2327220);
}

// XP2 pending 0x2327230
bool SimpleCollection::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x2327230: xor    eax,eax
    0x2327232: ret
    */
    xp2::unimplemented(0x2327230);
}

// XP2 pending 0x24309e0
// XP2 pending 0x2430a20
SimpleCollection::~SimpleCollection() {
    /* XP2 assembly
    0x24309e0: push   rbx
    0x24309e1: mov    rbx,rdi
    0x24309e4: mov    rax,QWORD PTR [rip+0x16e18b5]        # 3b122a0 <vtable for GameEffects::Collections::SimpleCollection+0xe9d88>
    0x24309eb: add    rax,0x10
    0x24309ef: mov    QWORD PTR [rbx],rax
    0x24309f2: lea    rdi,[rbx+0x40]
    0x24309f6: call   1f4a410 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x24309fb: lea    rdi,[rbx+0x28]
    0x24309ff: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2430a04: lea    rdi,[rbx+0x18]
    0x2430a08: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2430a0d: mov    rdi,rbx
    0x2430a10: pop    rbx
    0x2430a11: jmp    1f7d710 <GameEffects::IModifierCollection::~IModifierCollection()@plt>
    */
    /* XP2 assembly
    0x2430a20: ud2
    */
    xp2::unimplemented(0x24309e0);
}

} // namespace xp2::GameEffects::Collections
