#include "GameCore/Map/Component/IInstance.hpp"

namespace GameCore::Map::Component {

// Linux XP2 RVA 0x2a42660
IInstance::IInstance(GameCore::Map::IInstance* parent) : CoreComponent(parent) {}

// Linux XP2 RVA 0x2a42680
// Linux XP2 RVA 0x2a42690
IInstance::~IInstance() = default;

// Linux XP2 RVA 0x2a426a0
void IInstance::DoTurn() {}

// Linux XP2 RVA 0x2a426b0
void IInstance::Update() {}

// XP2 pending 0x2a426c0
bool IInstance::RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426c0: mov    al,0x1
    0x2a426c2: ret
    */
    ::xp2::unimplemented(0x2a426c0);
}

// XP2 pending 0x2a426d0
bool IInstance::InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426d0: mov    al,0x1
    0x2a426d2: ret
    */
    ::xp2::unimplemented(0x2a426d0);
}

// XP2 pending 0x2a426e0
bool IInstance::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2a426e0: mov    al,0x1
    0x2a426e2: ret
    */
    ::xp2::unimplemented(0x2a426e0);
}

// XP2 pending 0x2a426f0
bool IInstance::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2a426f0: mov    al,0x1
    0x2a426f2: ret
    */
    ::xp2::unimplemented(0x2a426f0);
}

} // namespace GameCore::Map::Component
