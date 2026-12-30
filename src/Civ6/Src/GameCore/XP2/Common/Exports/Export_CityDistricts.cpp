#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityDistricts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityDistricts_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b790
CityDistricts::CityDistricts(GameCore::City::Districts * pkCityDistricts)
    : m_pkCityDistricts(pkCityDistricts), m_pkCacheCityDistricts(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b7d0
CityDistricts::CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts)
    : m_pkCityDistricts(nullptr), m_pkCacheCityDistricts(pkCityDistricts), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b880
void CityDistricts::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b770
void CityDistricts::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b780
void * CityDistricts::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7b820
void * CityDistricts::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityDistricts1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityDistricts1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7b900
GameCore::DistrictTypes CityDistricts::GetDistrictAt(int iPlotIndex, bool bMustBeComplete) const {
    if (m_pkCityDistricts) {
        const GameCore::District::Instance * pkDistrict = m_pkCityDistricts->GetDistrictAt(iPlotIndex);
        if (!bMustBeComplete || pkDistrict->IsComplete()) return pkDistrict->GetType();
    } else {
        const GameCore::Cache::District::Instance * pkDistrict = m_pkCacheCityDistricts->GetDistrictAt(iPlotIndex);
        if (!bMustBeComplete || pkDistrict->IsComplete()) return pkDistrict->GetType();
    }
    return GameCore::DistrictTypes(-1);
}

// Linux XP2 RVA 0x2c7b890
bool CityDistricts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    return m_pkCityDistricts ? m_pkCityDistricts->HasDistrict(eDistrictType, bMustBeComplete, bAllowReplacements)
        : m_pkCacheCityDistricts->HasDistrict(eDistrictType, bMustBeComplete, bAllowReplacements);
}

// Linux XP2 RVA 0x2c7b8c0
int CityDistricts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const {
    return m_pkCityDistricts ? m_pkCityDistricts->GetNumDistricts(bIgnoreInternal, bMustBeComplete, bMustHavePopulationRequirement, bMustBeSpecialty, false)
        : m_pkCacheCityDistricts->GetNumDistricts(bIgnoreInternal, bMustBeComplete, bMustHavePopulationRequirement, bMustBeSpecialty);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Constants1 *) {}

void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Variants1 *, bool) {}

CityDistricts::~CityDistricts() = default;

} // namespace GameCore::Exports
