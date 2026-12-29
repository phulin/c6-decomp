#pragma once

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe4b40
inline const GameCore::City::Operations::Build::ClassParameters * Build::GetParameters(
    const GameCore::City::Operations::Operation & kOperation) {
    return static_cast<const ClassParameters *>(kOperation.pkParameters.get());
}

} // namespace GameCore::City::Operations

#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
namespace GameCore::City::Operations {
inline GameCore::City::Operations::Build::ClassParameters * Build::EditParameters(
    GameCore::City::Operations::Operation & kOperation) {
    return static_cast<ClassParameters *>(kOperation.pkParameters.get());
}
}

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe4b50
inline GameCore::UnitTypes Build::ClassParameters::GetUnitType() const { return eUnitType; }

// Linux XP2 RVA 0x270bb70
inline GameCore::BuildingTypes Build::ClassParameters::GetBuildingType() const { return eBuildingType; }

// Linux XP2 RVA 0x270bb80
inline GameCore::DistrictTypes Build::ClassParameters::GetDistrictType() const { return eDistrictType; }

// Linux XP2 RVA 0x2424f00
inline GameCore::ProjectTypes Build::ClassParameters::GetProjectType() const { return eProjectType; }

// Linux XP2 RVA 0x2775520
inline const GameCore::PlotCoord & Build::ClassParameters::GetLocation() const { return kLocation; }

// Linux XP2 RVA 0x2775510
inline GameCore::MilitaryFormationTypes Build::ClassParameters::GetMilitaryFormationType() const {
    return eMilitaryFormationType;
}

} // namespace GameCore::City::Operations

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::City::Operations {
inline GameCore::City::Operations::Build * Build::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_OPERATIONS("City_Operations_Build.cpp"),
        103, 51, 0) Build();
}
}
namespace GameCore::City::Operations {
inline GameCore::CityOperationTypes Build::GetOperationType() {
    const auto *pkHandler = Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u));
    return pkHandler ? pkHandler->GetType() : static_cast<GameCore::CityOperationTypes>(-1);
}
}
namespace GameCore::City::Operations {
inline Build::ClassParameters * Build::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::City::Operations {
inline const Build::ClassParameters * Build::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
