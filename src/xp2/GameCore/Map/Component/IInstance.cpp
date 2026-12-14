#include "xp2/GameCore/Map/Component/IInstance.hpp"

namespace xp2::GameCore::Map::Component {

// XP2 pending 0x2a42660
IInstance::IInstance(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2a42660: push   rbx
    0x2a42661: mov    rbx,rdi
    0x2a42664: call   1ec4670 <CoreComponent<GameCore::Map::IInstance>::CoreComponent(GameCore::Map::IInstance*)@plt>
    0x2a42669: mov    rax,QWORD PTR [rip+0x10d4f80]        # 3b175f0 <vtable for GameCore::Map::Component::IInstance+0x425a0>
    0x2a42670: add    rax,0x10
    0x2a42674: mov    QWORD PTR [rbx],rax
    0x2a42677: pop    rbx
    0x2a42678: ret
    */
    xp2::unimplemented(0x2a42660);
}

// XP2 pending 0x2a42680
// XP2 pending 0x2a42690
IInstance::~IInstance() {
    /* XP2 assembly
    0x2a42680: jmp    1ed2820 <CoreComponent<GameCore::Map::IInstance>::~CoreComponent()@plt>
    */
    /* XP2 assembly
    0x2a42690: ud2
    */
    xp2::unimplemented(0x2a42680);
}

// XP2 pending 0x2a426c0
bool IInstance::RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426c0: mov    al,0x1
    0x2a426c2: ret
    */
    xp2::unimplemented(0x2a426c0);
}

// XP2 pending 0x2a426d0
bool IInstance::InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426d0: mov    al,0x1
    0x2a426d2: ret
    */
    xp2::unimplemented(0x2a426d0);
}

// XP2 pending 0x2a426e0
bool IInstance::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2a426e0: mov    al,0x1
    0x2a426e2: ret
    */
    xp2::unimplemented(0x2a426e0);
}

// XP2 pending 0x2a426f0
bool IInstance::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2a426f0: mov    al,0x1
    0x2a426f2: ret
    */
    xp2::unimplemented(0x2a426f0);
}

} // namespace xp2::GameCore::Map::Component
