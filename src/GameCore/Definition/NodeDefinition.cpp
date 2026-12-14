#include "GameCore/Definition/NodeDefinition.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204770
void NodeDefinition::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2204790
void NodeDefinition::SetNodeType(const char* nodeType) {
    m_NodeType = nodeType ? nodeType : "";
    m_NodeTypeHash = nodeType ? c6::initialization::MakeHash(nodeType) : 0;
}

// Linux XP2 RVA 0x2240fb0
NodeDefinition::NodeDefinition() = default;

// Linux XP2 RVA 0x227e6f0
// Linux XP2 RVA 0x227e720
NodeDefinition::~NodeDefinition() = default;

// XP2 pending 0x231d340
void NodeDefinition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d340: push   r14
    0x231d342: push   rbx
    0x231d343: push   rax
    0x231d344: mov    r14,rsi
    0x231d347: mov    rbx,rdi
    0x231d34a: call   1f4ef90 <GameCore::Definition::NodeDefinition::GetTypeName() const@plt>
    0x231d34f: mov    rdi,rbx
    0x231d352: mov    rsi,r14
    0x231d355: mov    rdx,rax
    0x231d358: add    rsp,0x8
    0x231d35c: pop    rbx
    0x231d35d: pop    r14
    0x231d35f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d340);
}

// Linux XP2 RVA 0x231d370
const char* NodeDefinition::GetTypeName() const {
    return m_NodeType.c_str();
}

// Linux XP2 RVA 0x26b8600
const char* NodeDefinition::GetNodeType() const {
    return m_NodeType.c_str();
}

} // namespace GameCore::Definition
