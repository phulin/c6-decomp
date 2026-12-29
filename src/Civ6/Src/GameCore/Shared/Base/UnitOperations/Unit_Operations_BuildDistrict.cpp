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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/BuildDistrict.cpp.h"

namespace GameCore::Unit::Operations {

static const int CurrentVersion_GameCore_Unit_Operations_BuildDistrict = 1;

// Linux XP2 RVA 0x2d96940
bool BuildDistrict::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion_GameCore_Unit_Operations_BuildDistrict;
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

} // namespace GameCore::Unit::Operations
