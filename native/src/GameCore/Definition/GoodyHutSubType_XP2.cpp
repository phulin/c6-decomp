#include "String/BasicT.inl"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2235be0
void GameCore::Definition::GoodyHutSubType_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2235bf0
void GameCore::Definition::GoodyHutSubType_XP2::SetIsCityState(bool cityState) {
    this->m_CityState = cityState;
}

// Linux XP2 RVA 0x2235c00
void GameCore::Definition::GoodyHutSubType_XP2::SetIsStrategicResources(bool strategicResources) {
    this->m_StrategicResources = strategicResources;
}

// Linux XP2 RVA 0x22d0470
void GameCore::Definition::GoodyHutSubType_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d09a0
uint32 GameCore::Definition::GoodyHutSubType_XP2::GetTypeHash() const {
    return m_SubTypeGoodyHutHash;
}

// Linux XP2 RVA 0x2b07c60
bool GameCore::Definition::GoodyHutSubType_XP2::IsCityState() const {
    return m_CityState;
}

// Linux XP2 RVA 0x2b07c70
bool GameCore::Definition::GoodyHutSubType_XP2::IsStrategicResources() const {
    return m_StrategicResources;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa560
void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    if (subTypeGoodyHut) {
        m_SubTypeGoodyHut = subTypeGoodyHut;
        m_SubTypeGoodyHutHash = GameCore::Utilities::MakeHash(subTypeGoodyHut);
    } else {
        m_SubTypeGoodyHut.Empty();
        m_SubTypeGoodyHutHash = 0;
    }
}

// Linux XP2 RVA 0x231c260
void GoodyHutSubType_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c290
const char * GoodyHutSubType_XP2::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

// Linux XP2 RVA 0x2235ba0
GoodyHutSubType_XP2::GoodyHutSubType_XP2() = default;

// Linux XP2 RVA 0x227c410
// Linux XP2 RVA 0x227c440
GoodyHutSubType_XP2::~GoodyHutSubType_XP2() = default;

} // namespace GameCore::Definition
