#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"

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

// Linux XP2 RVA 0x2c12cc0
bool CInstance::IsWaiting() const {
    switch (GetActivityType()) {
    case UnitActivityTypes::ACTIVITY_SLEEP:
    case UnitActivityTypes::ACTIVITY_HOLD:
    case UnitActivityTypes::ACTIVITY_INTERCEPT:
    case static_cast<UnitActivityTypes>(0xb29e7722u): // ACTIVITY_HEAL
    case static_cast<UnitActivityTypes>(0xd0aed661u): // ACTIVITY_SENTRY
        return true;
    default:
        return false;
    }
}

// Linux XP2 RVA 0x2c12d00
void CInstance::InitializePostLoad() {
    IInstance::InitializePostLoad();
    InitializeDomain();
}

// Linux XP2 RVA 0x2c12ca0
bool CInstance::IsEmbarked() const {
    if (GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) return false;
    return m_bEmbarked.get();
}

} // namespace GameCore::Unit

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Unit {
CInstance::~CInstance() = default;
}
