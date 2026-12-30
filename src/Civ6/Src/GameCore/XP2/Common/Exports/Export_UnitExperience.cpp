#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitExperience.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitExperience_Reflection.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitExperience.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f60
UnitExperience::UnitExperience(GameCore::Unit::Experience * pkExperience)
    : m_pkExperience(pkExperience), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94000
void UnitExperience::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c93f40
void UnitExperience::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c93f50
void * UnitExperience::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c93fa0
void * UnitExperience::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitExperience1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitExperience1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c94010
void UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer) {
    GameCore::Cache::Unit::Experience::Fill(m_pkExperience, pkBuffer);
}

// Linux XP2 RVA 0x2c94020
void UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Unit::Experience::Fill(m_pkExperience, pkBuffer);
}

// Linux XP2 RVA 0x2c94040
void UnitExperience::GetPromotionList(bool * pkBuffer, uint uiBufferSize) {
    const auto promotionListSize = GetPromotionListSize();
    if ((promotionListSize > uiBufferSize ? uiBufferSize : promotionListSize) != 0) memcpy(pkBuffer, &m_pkExperience->m_abPromotionsEarned.front(), (promotionListSize > uiBufferSize ? uiBufferSize : promotionListSize));
}

// Linux XP2 RVA 0x2c94030
uint UnitExperience::GetPromotionListSize() {
    return m_pkExperience->m_uiPromotionArraySize;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

UnitExperience::~UnitExperience() = default;

} // namespace GameCore::Exports
