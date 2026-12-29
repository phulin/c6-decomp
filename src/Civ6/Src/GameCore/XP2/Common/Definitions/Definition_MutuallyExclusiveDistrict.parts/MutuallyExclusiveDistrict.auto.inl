#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::MutuallyExclusiveDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::MutuallyExclusiveDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
    } else {
        m_District.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict) {
    if (mutuallyExclusiveDistrict) {
        m_MutuallyExclusiveDistrict = mutuallyExclusiveDistrict;
    } else {
        m_MutuallyExclusiveDistrict.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = mutuallyExclusiveDistrictReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * MutuallyExclusiveDistrict::GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }
}
namespace GameCore::Definition {
}
