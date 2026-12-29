#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildDistrict.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d96940
bool BuildDistrict::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDistrictType;
    return true;
}

// Linux XP2 RVA 0x2d96980
bool BuildDistrict::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eDistrictType;
    return true;
}

// Linux XP2 RVA 0x2d969c0
bool BuildDistrict::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    if (const auto * district = kParameters.FindVariant(0x72206d37u))
        eDistrictType = GameCore::Types::GetIndex(static_cast<DistrictTypes>(district->GetValue().m_iValue));
    return true;
}

// Linux XP2 RVA 0x2d969f0
AutoVariableString BuildDistrict::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("district type: %d (%s), uiModifiers: %u", static_cast<int>(eDistrictType),
        GameCore::Types::GetName(eDistrictType), uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2d96bd0
void BuildDistrict::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    const auto districtType = GetParameters(kNode.pkParameters.get())->eDistrictType;
    if (GameCore::Types::GetIndex(districtType) == static_cast<DistrictTypes>(-1)) return;

    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto oldImprovement = pkUnit->GetPlot()->GetImprovementType();
    Context::Globals::EditMap()->GetImprovementBuilder().SetDistrictType(
        Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), districtType, pkUnit->GetOwner());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(),
        static_cast<int>(districtType));

    const bool visible = Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    if (visible) {
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xb164c04cu), pkUnit->GetComponentID());
    }

    auto * district = City::CManager::EditDistrictAt(pkUnit->GetLocation());
    if (district) {
        City::Manager::SetComplete(district, true, true);
        Reporting::Event::Send(0xc3183902u, district->GetComponentID(),
            district->GetLocation(), 100, 0);
        if (visible) {
            Reporting::Event::Send(0x28d6ebbeu, district->GetComponentID(), 2);
        }
    }

    if (oldImprovement != static_cast<ImprovementTypes>(-1)) {
        if (visible) {
            Reporting::Event::Send(0xf391d7b3u, pkUnit->GetLocation(), 0);
        }
        Reporting::Event::Send(0xb1a27578u, pkUnit->GetLocation());
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d968a0
void BuildDistrict::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d968d0
BuildDistrict * BuildDistrict::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildDistrict.cpp",
        42, 51, 0) BuildDistrict();
}

// Linux XP2 RVA 0x2d96910
UnitOperationTypes BuildDistrict::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d96a50
BuildDistrict::BuildDistrict() {
    m_uiOperationTypeHash = Types::TypeHash::INVALID;
}

// Linux XP2 RVA 0x2d96a70
bool BuildDistrict::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance * pkPlot, bool, ResultsType *) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (pkUnit->IsGreatPerson()) return false;
    if (!pkUnit->CanMove()) return false;

    const auto * district = Definitions::GetDistrictDefinitions().At(
        static_cast<uint>(GetParameters(kRequest.pkParameters.get())->eDistrictType));
    if (!district) return false;

    const auto * prereqTech = district->GetPrereqTechReference();
    if (prereqTech) {
        const auto owner = pkUnit->GetOwner();
        auto & player = Context::Globals::GetPlayer(owner);
        const auto tech = static_cast<TechTypes>(prereqTech->GetCollectionIndex());
        if (!player.GetTechs().HasTech(tech)) return false;
    }

    const auto * prereqCivic = district->GetPrereqCivicReference();
    if (prereqCivic) {
        const auto owner = pkUnit->GetOwner();
        auto & player = Context::Globals::GetPlayer(owner);
        const auto civic = static_cast<CivicTypes>(prereqCivic->GetCollectionIndex());
        if (!player.GetCulture().HasCivic(civic)) return false;
    }

    const auto & builder = Context::Globals::GetMap()->GetImprovementBuilder();
    const auto type = static_cast<DistrictTypes>(district->GetCollectionIndex());
    const auto owner = pkUnit->GetOwner();
    return builder.CanHaveDistrict(pkPlot, type, owner, false, false, false, false, nullptr);
}

// Linux XP2 RVA 0x2d96ef0
SharedParameters::InstanceRef BuildDistrict::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildDistrict.cpp",
        258, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

DistrictTypes BuildDistrict::GetRequestDistrictType(const SharedParameters::InstanceRef pkOperationRequest) {
    return static_cast<const ClassParameters *>(pkOperationRequest.get())->eDistrictType;
}

void BuildDistrict::SetAsRequestDistrictType(SharedParameters::InstanceRef pkOperationRequest, DistrictTypes eDistrictType) {
    static_cast<ClassParameters *>(pkOperationRequest.get())->eDistrictType = eDistrictType;
}

} // namespace GameCore::Unit::Operations
