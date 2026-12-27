#include "GameCore/Unit/Operations/BuildDistrict.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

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

// Linux XP2 RVA 0x2d96bd0
void BuildDistrict::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    const auto districtType = GetParameters(kNode.pkParameters.get())->eDistrictType;
    if (GameCore::Types::GetIndex(districtType) == static_cast<DistrictTypes>(-1)) return;

    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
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
        Reporting::Event::Send(Reporting::Event::Type(0xc3183902u), district->GetComponentID(),
            district->GetLocation(), 100, 0);
        if (visible) {
            Reporting::Event::Send(Reporting::Event::Type(0x28d6ebbeu), district->GetComponentID(), 2);
        }
    }

    if (oldImprovement != static_cast<ImprovementTypes>(-1)) {
        if (visible) {
            Reporting::Event::Send(Reporting::Event::Type(0xf391d7b3u), pkUnit->GetLocation(), 0);
        }
        Reporting::Event::Send(Reporting::Event::Type(0xb1a27578u), pkUnit->GetLocation());
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d96ed0
DistrictTypes BuildDistrict::GetRequestDistrictType(const SharedParameters::InstanceRef pkOperationRequest) {
    return static_cast<const ClassParameters *>(pkOperationRequest.get())->eDistrictType;
}

// Linux XP2 RVA 0x2d96ee0
void BuildDistrict::SetAsRequestDistrictType(SharedParameters::InstanceRef pkOperationRequest, DistrictTypes eDistrictType) {
    static_cast<ClassParameters *>(pkOperationRequest.get())->eDistrictType = eDistrictType;
}

// Linux XP2 RVA 0x2d96ef0
SharedParameters::InstanceRef BuildDistrict::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildDistrict.cpp",
        258, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d97060
BuildDistrict::ClassParameters * BuildDistrict::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d97070
const BuildDistrict::ClassParameters * BuildDistrict::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
