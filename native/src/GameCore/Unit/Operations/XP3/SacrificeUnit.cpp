#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2dab700
void SacrificeUnit::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dab730
XP3::SacrificeUnit * SacrificeUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.cpp",
        43, 51, 0) SacrificeUnit();
}

// Linux XP2 RVA 0x2dab7a0
SacrificeUnit::SacrificeUnit() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dac010
SharedParameters::InstanceRef SacrificeUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.cpp",
        227, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dac3a0
XP3::SacrificeUnit::ClassParameters * SacrificeUnit::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dac3b0
const XP3::SacrificeUnit::ClassParameters * SacrificeUnit::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations::XP3
