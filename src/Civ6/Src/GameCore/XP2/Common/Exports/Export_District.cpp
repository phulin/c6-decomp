#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_District.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_District_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85770
District::District(GameCore::District::Instance * pkDistrict)
    : m_pkDistrict(pkDistrict), m_pkCacheDistrict(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c857b0
District::District(const GameCore::Cache::District::Instance * pkDistrict)
    : m_pkDistrict(nullptr), m_pkCacheDistrict(pkDistrict), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85860
void District::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c85750
void District::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c85760
void * District::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c85800
void * District::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IDistrict1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IDistrict1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c85a80
void District::FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    GameCore::Cache::District::Instance::Fill(m_pkDistrict, pkData, false);
}

// Linux XP2 RVA 0x2c85a70
void District::FillCache(GameCore::District::Reflection::Constants1 * pkData) const {
    GameCore::Cache::District::Instance::Fill(m_pkDistrict, pkData);
}

// Linux XP2 RVA 0x2c85870
uint District::GetID() const {
    if (m_pkDistrict) return m_pkDistrict->GetID();
    return m_pkCacheDistrict->GetID();
}

// Linux XP2 RVA 0x2c859e0
int District::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    if (m_pkDistrict) return m_pkDistrict->GetMaxDamage(eDefenseType);
    return m_pkCacheDistrict->GetMaxDamage(eDefenseType);
}

// Linux XP2 RVA 0x2c858c0
GameCore::PlayerTypes District::GetOwner() const {
    if (m_pkDistrict) return m_pkDistrict->GetOwner();
    return m_pkCacheDistrict->GetOwner();
}

// Linux XP2 RVA 0x2c85980
bool District::IsCityCenter() const {
    if (m_pkDistrict) return m_pkDistrict->IsCityCenter();
    return m_pkCacheDistrict->IsCityCenter();
}

// Linux XP2 RVA 0x2c859a0
bool District::IsComplete() const {
    if (m_pkDistrict) return m_pkDistrict->IsComplete();
    return m_pkCacheDistrict->IsComplete();
}

// Linux XP2 RVA 0x2c859c0
bool District::IsPillaged() const {
    if (m_pkDistrict) return m_pkDistrict->IsPillaged();
    return m_pkCacheDistrict->IsPillaged();
}

// Linux XP2 RVA 0x2c858e0
GameCore::Player::CityID District::GetCityID() const {
    if (m_pkDistrict) return GameCore::Player::CityID(m_pkDistrict->GetOwner(), static_cast<unsigned int>(m_pkDistrict->GetCityID()));
    return m_pkCacheDistrict->GetCityID();
}

// Linux XP2 RVA 0x2c85890
GameCore::Player::DistrictID District::GetComponentID() const {
    if (m_pkDistrict) return m_pkDistrict->GetComponentID();
    return m_pkCacheDistrict->GetComponentID();
}

// Linux XP2 RVA 0x2c85a00
GameCore::FixedPoint District::GetDefenseStrength() const {
    if (m_pkDistrict) return m_pkDistrict->GetDefenseStrength(false);
    return m_pkCacheDistrict->GetDefenseStrength();
}

// Linux XP2 RVA 0x2c85a30
GameCore::FixedPoint District::GetYield(GameCore::YieldTypes eYieldType) const {
    if (m_pkDistrict) return FixedPointT<8u>(m_pkDistrict->GetYield(eYieldType));
    return m_pkCacheDistrict->GetYield(eYieldType);
}

// Linux XP2 RVA 0x2c85a90
void District::Push(lua_State * L) const {
    GameCore::Cache::Lua::IDistrict::Push(L, const_cast<GameCore::Cache::District::Instance *>(m_pkCacheDistrict));
}

// Linux XP2 RVA 0x2c85950
GameCore::PlotCoord District::GetLocation() const {
    if (m_pkDistrict) return m_pkDistrict->GetLocation();
    return m_pkCacheDistrict->GetLocation();
}

// Linux XP2 RVA 0x2c85930
GameCore::DistrictTypes District::GetType() const {
    if (m_pkDistrict) return m_pkDistrict->GetType();
    return m_pkCacheDistrict->GetType();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

District::~District() = default;

} // namespace GameCore::Exports
