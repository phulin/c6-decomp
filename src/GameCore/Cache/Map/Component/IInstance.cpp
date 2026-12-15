#include "GameCore/Cache/Map/Component/IInstance.hpp"

namespace GameCore::Cache::Map::Component {

// XP2 pending 0x27bbce0
IInstance::IInstance(GameCore::Map::IInstance * pkParent) : GameCore::Map::Component::IInstance(pkParent) {
    /* XP2 assembly
    0x27bbce0: push   rbx
    0x27bbce1: mov    rbx,rdi
    0x27bbce4: call   1e8ee10 <GameCore::Map::Component::IInstance::IInstance(GameCore::Map::IInstance*)@plt>
    0x27bbce9: mov    rax,QWORD PTR [rip+0x1365940]        # 3b21630 <vtable for GameCore::Cache::Map::Component::IInstance+0x69a58>
    0x27bbcf0: add    rax,0x10
    0x27bbcf4: mov    QWORD PTR [rbx],rax
    0x27bbcf7: pop    rbx
    0x27bbcf8: ret
    */
    xp2::unimplemented(0x27bbce0);
}

// XP2 pending 0x27bbd00
IInstance::~IInstance() {
    /* XP2 assembly
    0x27bbd00: ud2
    */
    xp2::unimplemented(0x27bbd00);
}

IInstance::IInstance() : GameCore::Map::Component::IInstance(nullptr) {}

} // namespace GameCore::Cache::Map::Component
