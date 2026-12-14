#include "GameCore/Definition/MapTemperature.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22021f0
void MapTemperature::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2202210
void MapTemperature::SetMapTemperatureType(const char* mapTemperatureType) {
    m_MapTemperatureType = mapTemperatureType ? mapTemperatureType : "";
    m_MapTemperatureTypeHash = mapTemperatureType ? c6::initialization::MakeHash(mapTemperatureType) : 0;
}

// Linux XP2 RVA 0x2202250
void MapTemperature::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223e8d0
MapTemperature::MapTemperature() = default;

// Linux XP2 RVA 0x227de30
// Linux XP2 RVA 0x227de70
MapTemperature::~MapTemperature() = default;

// XP2 pending 0x231cea0
void MapTemperature::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cea0: push   r14
    0x231cea2: push   rbx
    0x231cea3: push   rax
    0x231cea4: mov    r14,rsi
    0x231cea7: mov    rbx,rdi
    0x231ceaa: call   1edbeb0 <GameCore::Definition::MapTemperature::GetTypeName() const@plt>
    0x231ceaf: mov    rdi,rbx
    0x231ceb2: mov    rsi,r14
    0x231ceb5: mov    rdx,rax
    0x231ceb8: add    rsp,0x8
    0x231cebc: pop    rbx
    0x231cebd: pop    r14
    0x231cebf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231cea0);
}

// Linux XP2 RVA 0x231ced0
const char* MapTemperature::GetTypeName() const {
    return m_MapTemperatureType.c_str();
}

} // namespace GameCore::Definition
