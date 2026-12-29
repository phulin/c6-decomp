#pragma once
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.parts/Build.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
namespace GameCore::City::Operations {
inline GameCore::City::Operations::Build::ClassParameters * Build::EditParameters(
    GameCore::City::Operations::Operation & kOperation) {
    return static_cast<ClassParameters *>(kOperation.pkParameters.get());
}
}
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.parts/BuildParameters.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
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
