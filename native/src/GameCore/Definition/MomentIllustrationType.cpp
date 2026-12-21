#include "String/BasicT.inl"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223f470
void GameCore::Definition::MomentIllustrationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e77f0
void GameCore::Definition::MomentIllustrationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e7d20
uint32 GameCore::Definition::MomentIllustrationType::GetTypeHash() const {
    return m_MomentIllustrationTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203300
void MomentIllustrationType::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) {
        m_MomentIllustrationType = momentIllustrationType;
        m_MomentIllustrationTypeHash = GameCore::Utilities::MakeHash(momentIllustrationType);
    } else {
        m_MomentIllustrationType.Empty();
        m_MomentIllustrationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d030
void MomentIllustrationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d060
const char * MomentIllustrationType::GetTypeName() const {
    return m_MomentIllustrationType.c_str();
}

// Linux XP2 RVA 0x223f430
MomentIllustrationType::MomentIllustrationType() = default;

// Linux XP2 RVA 0x227e0e0
// Linux XP2 RVA 0x227e110
MomentIllustrationType::~MomentIllustrationType() = default;

} // namespace GameCore::Definition
