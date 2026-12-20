#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Objects/Game.hpp"

#include "GameEffects/ExternalTypes.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb610
Game::Game(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Id value)
    : ModifierObject(0), objects(objects), subtype(subtype), value(value) {}

// Linux XP2 RVA 0x23eb680
Simulation::Modifiers::ObjectTypeId Game::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x443a48e2c7d95be2ULL, 0xedce29f9916d4987ULL});
}

// Linux XP2 RVA 0x23eb8b0
bool Game::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Game*>(&other);
    return rhs && subtype == rhs->subtype && value == rhs->value;
}

// Linux XP2 RVA 0x23eb920
bool Game::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eb950
GameCore::Game::Instance* Game::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* Game::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb970
const GameCore::Game::Instance* Game::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23eb930
Simulation::Modifiers::Id Game::GetGameSubType() const { return subtype; }

// Linux XP2 RVA 0x23eb940
Simulation::Modifiers::Id Game::GetGameSubValue() const { return value; }

// Linux XP2 RVA 0x23eb740
Simulation::Modifiers::Events::ObjectInterface* Game::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb6a0
Simulation::Modifiers::Object Game::GetPrimaryObject() { return Simulation::Modifiers::Events::MakeGameObject(objects, 0, 0); }

// Linux XP2 RVA 0x23eb6c0
std::string Game::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_GAME";
}

// Linux XP2 RVA 0x23eb700
std::string Game::GetName() const {
    return "Game";
}

// XP2 pending 0x23eb7d0
std::string Game::ToString() const {
    /* XP2 assembly
    0x23eb7d0: push   r14
    0x23eb7d2: push   rbx
    0x23eb7d3: push   rax
    0x23eb7d4: mov    rbx,rdi
    0x23eb7d7: xorps  xmm0,xmm0
    0x23eb7da: movups XMMWORD PTR [rbx],xmm0
    0x23eb7dd: mov    QWORD PTR [rbx+0x10],0x0
    0x23eb7e5: lea    r14,[rip+0xb7e794]        # 2f69f80 <RecycledIDContainerVersion_Current+0x36c>
    0x23eb7ec: mov    rdi,r14
    0x23eb7ef: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eb7f4: mov    rdi,rbx
    0x23eb7f7: mov    rsi,r14
    0x23eb7fa: mov    rdx,rax
    0x23eb7fd: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eb802: mov    rax,rbx
    0x23eb805: add    rsp,0x8
    0x23eb809: pop    rbx
    0x23eb80a: pop    r14
    0x23eb80c: ret
    */
    ::xp2::unimplemented(0x23eb7d0);
}

// Linux XP2 RVA 0x23eb810
bool Game::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Game&>(rhs);
    return std::tie(subtype, value) <
           std::tie(other.subtype, other.value);
}

} // namespace GameEffects::Objects
