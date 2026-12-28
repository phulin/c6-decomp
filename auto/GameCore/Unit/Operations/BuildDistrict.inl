#pragma once
#include "GameCore/Unit/Operations/BuildDistrict.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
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
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline void BuildDistrict::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::Unit::Operations {
inline BuildDistrict * BuildDistrict::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildDistrict.cpp",
        42, 51, 0) BuildDistrict();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes BuildDistrict::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline BuildDistrict::BuildDistrict() {
    m_uiOperationTypeHash = Types::TypeHash::INVALID;
}
}
namespace GameCore::Unit::Operations {
inline bool BuildDistrict::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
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
}
namespace GameCore::Unit::Operations {
inline DistrictTypes BuildDistrict::GetRequestDistrictType(const SharedParameters::InstanceRef pkOperationRequest) {
    return static_cast<const ClassParameters *>(pkOperationRequest.get())->eDistrictType;
}
}
namespace GameCore::Unit::Operations {
inline void BuildDistrict::SetAsRequestDistrictType(SharedParameters::InstanceRef pkOperationRequest, DistrictTypes eDistrictType) {
    static_cast<ClassParameters *>(pkOperationRequest.get())->eDistrictType = eDistrictType;
}
}
namespace GameCore::Unit::Operations {
inline SharedParameters::InstanceRef BuildDistrict::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildDistrict.cpp",
        258, 51, 0) ClassParameters());
}
}
namespace GameCore::Unit::Operations {
inline BuildDistrict::ClassParameters * BuildDistrict::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const BuildDistrict::ClassParameters * BuildDistrict::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
