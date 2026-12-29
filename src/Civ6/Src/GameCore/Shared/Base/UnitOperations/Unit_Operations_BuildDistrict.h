#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

namespace GameCore::Unit::Operations {

class BuildDistrict : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::DistrictTypes eDistrictType;
        // XP2 declaration 0x2d96980
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d96940
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d969c0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2d969f0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2d968a0
    static void Register();
    // XP2 declaration 0x2d968d0
    static GameCore::Unit::Operations::BuildDistrict * Create();
    // XP2 declaration 0x2d96f80
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d96910
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d96a50
    BuildDistrict();
    // XP2 declaration 0x2d96a70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d96bd0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d97060
    virtual GameCore::Unit::Operations::BuildDistrict::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d97070
    virtual const GameCore::Unit::Operations::BuildDistrict::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d96ef0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d96ed0
    static GameCore::DistrictTypes GetRequestDistrictType(const GameCore::SharedParameters::InstanceRef pkOperationRequest);
    // XP2 declaration 0x2d96ee0
    static void SetAsRequestDistrictType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::DistrictTypes eDistrictType);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d96f80
inline GameCore::Unit::Operations::Types::TypeHash BuildDistrict::GetOperationHash() {
    return Types::TypeHash::INVALID;
}

} // namespace GameCore::Unit::Operations

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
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
