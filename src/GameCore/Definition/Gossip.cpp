#include "GameCore/Definition/Gossip.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa680
void Gossip::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21fa6e0
void Gossip::SetGossipType(const char* gossipType) {
    m_GossipType = gossipType ? gossipType : "";
    m_GossipTypeHash = gossipType ? c6::initialization::MakeHash(gossipType) : 0;
}

// Linux XP2 RVA 0x21fa720
void Gossip::SetGroupType(const char* groupType) {
    if (groupType) m_GroupType = groupType;
    else m_GroupType.reset();
    m_GroupTypeHash = groupType ? c6::initialization::MakeHash(groupType) : 0;
}

// Linux XP2 RVA 0x21fa7a0
void Gossip::SetMessage(const char* message) {
    m_Message = message ? message : "";
}

// Linux XP2 RVA 0x2235c10
Gossip::Gossip() = default;

// Linux XP2 RVA 0x227c460
// Linux XP2 RVA 0x227c4a0
Gossip::~Gossip() = default;

// XP2 pending 0x231c2c0
void Gossip::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c2c0: push   r14
    0x231c2c2: push   rbx
    0x231c2c3: push   rax
    0x231c2c4: mov    r14,rsi
    0x231c2c7: mov    rbx,rdi
    0x231c2ca: call   1f7cf00 <GameCore::Definition::Gossip::GetTypeName() const@plt>
    0x231c2cf: mov    rdi,rbx
    0x231c2d2: mov    rsi,r14
    0x231c2d5: mov    rdx,rax
    0x231c2d8: add    rsp,0x8
    0x231c2dc: pop    rbx
    0x231c2dd: pop    r14
    0x231c2df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c2c0);
}

// Linux XP2 RVA 0x231c2f0
const char* Gossip::GetTypeName() const {
    return m_GossipType.c_str();
}

// Linux XP2 RVA 0x295be30
const char* Gossip::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
