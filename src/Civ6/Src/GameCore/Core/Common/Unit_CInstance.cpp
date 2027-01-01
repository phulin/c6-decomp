#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c128b0
CInstance::CInstance()
    : IInstance(),
      m_eAutomation(AutoVariableString("m_eAutomation"), m_syncArchive),
      m_eActivity(AutoVariableString("m_eActivity"), m_syncArchive),
      m_eDomain(AutoVariableString("m_eDomain"), m_syncArchive),
      m_bEmbarked(AutoVariableString("m_bEmbarked"), m_syncArchive),
      m_bImmobile(AutoVariableString("m_bImmobile"), m_syncArchive),
      m_bDelayedDeath(AutoVariableString("m_bDelayedDeath"), m_syncArchive) {}

// Linux XP2 RVA 0x2c12b50
bool CInstance::Initialize(UnitTypes eUnitType) {
    const bool result = IInstance::Initialize(eUnitType);
    m_bEmbarked.edit() = false;
    m_bDelayedDeath.edit() = false;
    m_bImmobile.edit() = false;
    m_eAutomation.edit() = UnitAutomateTypes::NO_AUTOMATE;
    m_eActivity.edit() = UnitActivityTypes::ACTIVITY_AWAKE;
    InitializeDomain();
    return result;
}

// Linux XP2 RVA 0x2c12bc0
void CInstance::InitializeDomain() {
    const auto* const kUnitDefinition = GetDefinition();
    if (kUnitDefinition) {
        uint uiHash = kUnitDefinition->GetDomainHash();
        switch (uiHash) {
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_LAND): m_eDomain.edit() = DomainTypes::DOMAIN_LAND; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_SEA): m_eDomain.edit() = DomainTypes::DOMAIN_SEA; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_AIR): m_eDomain.edit() = DomainTypes::DOMAIN_AIR; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_IMMOBILE): m_eDomain.edit() = DomainTypes::DOMAIN_IMMOBILE; break;
        case static_cast<uint>(DomainTypes::HASH_DOMAIN_HOVER): m_eDomain.edit() = DomainTypes::DOMAIN_HOVER; break;
        default: m_eDomain.edit() = DomainTypes::NO_DOMAIN; break;
        }
    } else {
        m_eDomain.edit() = DomainTypes::NO_DOMAIN;
    }
}

// Linux XP2 RVA 0x2c12c50
bool CInstance::IsImmobile() const {
    if (GetDomain() == DomainTypes::DOMAIN_IMMOBILE) return true;
    return m_bImmobile.get();
}

// Linux XP2 RVA 0x2c12c70
FormationClassTypes CInstance::GetFormationClass() const {
    const auto definition = GetDefinition();
    if (definition) return Definition::Utility::NameToFormationClassType(
        static_cast<int>(definition->GetFormationClassHash()));
    return FormationClassTypes::NO_FORMATION_CLASS;
}

// Linux XP2 RVA 0x2c12ca0
bool CInstance::IsEmbarked() const {
    if (GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) return false;
    return m_bEmbarked.get();
}

// Linux XP2 RVA 0x2c12cc0
bool CInstance::IsWaiting() const {
    const auto activity = GetActivityType();
    return activity == UnitActivityTypes::ACTIVITY_HOLD ||
           activity == UnitActivityTypes::ACTIVITY_SLEEP ||
           activity == static_cast<UnitActivityTypes>(0xb29e7722u) ||
           activity == static_cast<UnitActivityTypes>(0xd0aed661) ||
           activity == UnitActivityTypes::ACTIVITY_INTERCEPT;
}

// Linux XP2 RVA 0x2c12d00
void CInstance::InitializePostLoad() {
    IInstance::InitializePostLoad();
    InitializeDomain();
}

CInstance::~CInstance() = default;

} // namespace GameCore::Unit
