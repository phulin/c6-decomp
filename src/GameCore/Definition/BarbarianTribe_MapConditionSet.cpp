#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eab00
void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char* mapConditionSetType) {
    m_MapConditionSetType = mapConditionSetType ? mapConditionSetType : "";
    m_MapConditionSetTypeHash = mapConditionSetType ? GameCore::Utilities::MakeHash(mapConditionSetType) : 0;
}

// Linux XP2 RVA 0x21eab40
void BarbarianTribe_MapConditionSet::SetTest(const char* test) {
    m_Test = test ? test : "";
    m_TestHash = test ? GameCore::Utilities::MakeHash(test) : 0;
}

// Linux XP2 RVA 0x21eab80
void BarbarianTribe_MapConditionSet::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? GameCore::Utilities::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x2222b50
BarbarianTribe_MapConditionSet::BarbarianTribe_MapConditionSet() = default;

// Linux XP2 RVA 0x2278a70
// Linux XP2 RVA 0x2278ab0
BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet() = default;

// Linux XP2 RVA 0x231ad80
void BarbarianTribe_MapConditionSet::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231adb0
const char* BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

} // namespace GameCore::Definition
