#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitRockBand.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitRockBand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943d0
void UnitRockBand::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c943e0
void * UnitRockBand::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c943f0
UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94430
void * UnitRockBand::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitRockBand1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitRockBand1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c94490
void UnitRockBand::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

UnitRockBand::~UnitRockBand() = default;

// Linux XP2 RVA 0x2c944a0
int UnitRockBand::GetRockBandLevel() const {
    return m_pkRockBand->GetLevel();
}

// Linux XP2 RVA 0x2c944b0
int UnitRockBand::GetAlbumSales() const {
    return m_pkRockBand->GetAlbumSales();
}

// Linux XP2 RVA 0x2c944c0
bool UnitRockBand::IsMaxLevel() const {
    return m_pkRockBand->IsMaxLevel();
}

// Linux XP2 RVA 0x2c944d0
bool UnitRockBand::IsMaxPromotions() const {
    return m_pkRockBand->IsMaxPromotions();
}

// Linux XP2 RVA 0x2c944e0
void UnitRockBand::FillCache(GameCore::UnitRockBand::Reflection::Variants1* buffer) {
    Cache::Unit::RockBand::Fill(m_pkRockBand, buffer);
}

} // namespace GameCore::Exports
