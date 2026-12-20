#include "String/BasicT.inl"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x223f420
void GameCore::Definition::MomentIllustration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e74d0
void GameCore::Definition::MomentIllustration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203180
void MomentIllustration::SetGameDataType(const char * gameDataType) {
    m_GameDataType = gameDataType ? gameDataType : "";
}

// Linux XP2 RVA 0x22031a0
void MomentIllustration::SetMomentDataType(const char * momentDataType) {
    m_MomentDataType = momentDataType ? momentDataType : "";
}

// Linux XP2 RVA 0x22031c0
void MomentIllustration::SetMomentIllustrationType(const char * momentIllustrationType) {
    m_MomentIllustrationType = momentIllustrationType ? momentIllustrationType : "";
}

// Linux XP2 RVA 0x22031e0
void MomentIllustration::SetTexture(const char * texture) {
    m_Texture = texture ? texture : "";
}

// Linux XP2 RVA 0x231d000
void MomentIllustration::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223f390
MomentIllustration::MomentIllustration() = default;

// Linux XP2 RVA 0x227e080
// Linux XP2 RVA 0x227e0c0
MomentIllustration::~MomentIllustration() = default;

} // namespace GameCore::Definition
