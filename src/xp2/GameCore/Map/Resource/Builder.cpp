#include "xp2/GameCore/Map/Resource/Builder.hpp"

namespace xp2::GameCore::Map::Resource {

// XP2 pending 0x2d0c760
bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d0c760: push   rbp
    0x2d0c761: push   r15
    0x2d0c763: push   r14
    0x2d0c765: push   rbx
    0x2d0c766: sub    rsp,0x18
    0x2d0c76a: mov    rbx,rsi
    0x2d0c76d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2d0c772: mov    r14,rax
    0x2d0c775: mov    rdi,rbx
    0x2d0c778: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d0c77d: cmp    eax,0xffffffff
    0x2d0c780: je     2d0c7a5
    0x2d0c782: mov    rdi,rbx
    0x2d0c785: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d0c78a: mov    ebp,eax
    0x2d0c78c: mov    rdi,rbx
    0x2d0c78f: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d0c794: mov    esi,0x3e8
    0x2d0c799: mov    rdi,r14
    0x2d0c79c: mov    edx,ebp
    0x2d0c79e: mov    ecx,eax
    0x2d0c7a0: call   1e3c210 <GameCore::Map::Player::Visibility::Manager::SetRevealedResourceType(GameCore::PlayerTypes, int, GameCore::ResourceTypes)@plt>
    0x2d0c7a5: mov    rdi,r14
    0x2d0c7a8: call   1e538a0 <GameCore::Map::Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const@plt>
    0x2d0c7ad: test   al,al
    0x2d0c7af: jne    2d0c850
    0x2d0c7b5: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x2d0c7ba: mov    ebp,eax
    0x2d0c7bc: mov    rdi,rbx
    0x2d0c7bf: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d0c7c4: mov    rdi,r14
    0x2d0c7c7: mov    esi,ebp
    0x2d0c7c9: mov    edx,eax
    0x2d0c7cb: call   1ea1080 <GameCore::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes, int) const@plt>
    0x2d0c7d0: cmp    eax,0xffffffff
    0x2d0c7d3: je     2d0c850
    0x2d0c7d5: lea    rdi,[rsp+0x10]
    0x2d0c7da: mov    esi,0x195088c7
    0x2d0c7df: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d0c7e4: lea    rbp,[rsp+0x8]
    0x2d0c7e9: mov    rdi,rbp
    0x2d0c7ec: mov    rsi,rbx
    0x2d0c7ef: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d0c7f4: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d0c7f9: mov    rsi,rbp
    0x2d0c7fc: call   1ed12f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&)@plt>
    0x2d0c801: mov    rdi,rsp
    0x2d0c804: mov    esi,0x9aea8529
    0x2d0c809: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d0c80e: lea    r15,[rsp+0x8]
    0x2d0c813: mov    rdi,r15
    0x2d0c816: mov    rsi,rbx
    0x2d0c819: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d0c81e: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x2d0c823: mov    rdi,r14
    0x2d0c826: mov    esi,eax
    0x2d0c828: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d0c82d: mov    rbp,rax
    0x2d0c830: mov    rdi,rbx
    0x2d0c833: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d0c838: mov    rdi,rbp
    0x2d0c83b: mov    esi,eax
    0x2d0c83d: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x2d0c842: mov    rdi,QWORD PTR [rsp]
    0x2d0c846: mov    rsi,r15
    0x2d0c849: mov    edx,eax
    0x2d0c84b: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2d0c850: mov    al,0x1
    0x2d0c852: add    rsp,0x18
    0x2d0c856: pop    rbx
    0x2d0c857: pop    r14
    0x2d0c859: pop    r15
    0x2d0c85b: pop    rbp
    0x2d0c85c: ret
    */
    xp2::unimplemented(0x2d0c760);
}

// XP2 pending 0x2d0c860
bool Builder::RestoreVisualState() {
    /* XP2 assembly
    0x2d0c860: push   rbp
    0x2d0c861: push   rbx
    0x2d0c862: push   rax
    0x2d0c863: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d0c868: mov    rbx,rax
    0x2d0c86b: mov    rdi,rbx
    0x2d0c86e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d0c873: test   eax,eax
    0x2d0c875: jle    2d0c8a2
    0x2d0c877: xor    ebp,ebp
    0x2d0c879: nop    DWORD PTR [rax+0x0]
    0x2d0c880: mov    rax,QWORD PTR [rbx]
    0x2d0c883: mov    rdi,rbx
    0x2d0c886: mov    esi,ebp
    0x2d0c888: call   QWORD PTR [rax+0x58]
    0x2d0c88b: mov    rsi,rax
    0x2d0c88e: call   1ed46f0 <GameCore::Map::Resource::Builder::RestoreVisualState(GameCore::Map::Plot::Instance const*)@plt>
    0x2d0c893: add    ebp,0x1
    0x2d0c896: mov    rdi,rbx
    0x2d0c899: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d0c89e: cmp    ebp,eax
    0x2d0c8a0: jl     2d0c880
    0x2d0c8a2: mov    al,0x1
    0x2d0c8a4: add    rsp,0x8
    0x2d0c8a8: pop    rbx
    0x2d0c8a9: pop    rbp
    0x2d0c8aa: ret
    */
    xp2::unimplemented(0x2d0c860);
}

} // namespace xp2::GameCore::Map::Resource
