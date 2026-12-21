#include "GameCore/Unit/Operations/BuildDistrict.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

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
