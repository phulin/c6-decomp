#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cd80
PurchasePlotContract::PurchasePlotContract()
    : m_purchasePlot("m_purchasePlot", m_syncArchive, PlotCoord::Default()) {}

// Linux XP2 RVA 0x200ce00
GameCore::AI::Control::Handle PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    m_purchasePlot.edit() = location;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200ce50
bool PurchasePlotContract::Execute(GameCore::AI::Economic & controller) {
    return controller.TryPurchasePlot(m_purchasePlot.m_value);
}

// Linux XP2 RVA 0x200ce70
bool PurchasePlotContract::Update(const GameCore::AI::Economic & controller) {
    const auto* map = Context::Globals::GetMap();
    return map && map->GetCityAttributes(m_purchasePlot.m_value).GetPlayer() == -1;
}

// Linux XP2 RVA 0x200cea0
bool PurchasePlotContract::Validate(const GameCore::AI::Economic & controller) const {
    return controller.CanPurchasePlot(m_purchasePlot.m_value);
}

// XP2 pending 0x200cec0
void PurchasePlotContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200cec0: push   r14
    0x200cec2: push   rbx
    0x200cec3: push   rax
    0x200cec4: mov    rbx,rsi
    0x200cec7: mov    r14,rdi
    0x200ceca: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200cecf: lea    rsi,[rsp+0x4]
    0x200ced4: mov    rdi,rbx
    0x200ced7: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200cedc: lea    rsi,[r14+0x170]
    0x200cee3: mov    rdi,rbx
    0x200cee6: call   1e4f020 <Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&)@plt>
    0x200ceeb: add    rsp,0x8
    0x200ceef: pop    rbx
    0x200cef0: pop    r14
    0x200cef2: ret
    */
    xp2::unimplemented(0x200cec0);
}

// XP2 pending 0x200cf00
void PurchasePlotContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200cf00: push   r14
    0x200cf02: push   rbx
    0x200cf03: push   rax
    0x200cf04: mov    rbx,rsi
    0x200cf07: mov    r14,rdi
    0x200cf0a: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200cf0f: mov    DWORD PTR [rsp+0x4],0x1
    0x200cf17: lea    rsi,[rsp+0x4]
    0x200cf1c: mov    rdi,rbx
    0x200cf1f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200cf24: lea    rsi,[r14+0x170]
    0x200cf2b: mov    rdi,rbx
    0x200cf2e: call   1f50d50 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> const&)@plt>
    0x200cf33: add    rsp,0x8
    0x200cf37: pop    rbx
    0x200cf38: pop    r14
    0x200cf3a: ret
    */
    xp2::unimplemented(0x200cf00);
}

// Linux XP2 RVA 0x200e7c0
// Linux XP2 RVA 0x200e7f0
PurchasePlotContract::~PurchasePlotContract() = default;

} // namespace GameCore::AI::Control
