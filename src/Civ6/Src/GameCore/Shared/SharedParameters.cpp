#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.auto.inl"

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51cb0
Instance::Instance() : uiModifiers(0) {}

// Linux XP2 RVA 0x28199e0
bool Instance::Write(::Data::TypedVariantMap &) const { return false; }

} // namespace GameCore::SharedParameters

namespace GameCore::SharedParameters {
Instance::~Instance() = default;
}

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::SharedParameters {

static const int SingleLocation_CurrentVersion = 1;

// Linux XP2 RVA 0x2d51ce0
bool SingleLocation::Write(Serialization::OStream& saveTo) const {
    saveTo << SingleLocation_CurrentVersion;
    Serialization::operator<<(saveTo, kLocation0);
    saveTo << uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51d20
bool SingleLocation::Read(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    Serialization::operator>>(loadFrom, kLocation0);
    loadFrom >> uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51d60
bool SingleLocation::Read(const ::Data::TypedVariantMap& kParameters) {
    Read(kParameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    return true;
}

// Linux XP2 RVA 0x2d51d80
bool SingleLocation::Read(const ::Data::TypedVariantMap& kParameters,
                          uint uiXKey, uint uiYKey, GameCore::PlotCoord* pOut) {
    const ::Data::TypedVariant* pkX = kParameters.FindVariant(uiXKey);
    const ::Data::TypedVariant* pkY = kParameters.FindVariant(uiYKey);
    if (pkX && pkY) {
        pOut->x = pkX->GetValue().m_iValue;
        pOut->y = pkY->GetValue().m_iValue;
    } else {
        pOut->SetInvalid();
    }
    return true;
}

} // namespace GameCore::SharedParameters

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51df0
AutoVariableString SingleLocation::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("dest: %d, %d, uiModifiers: %u", kLocation0.x, kLocation0.y, uiModifiers);
    return result;
}

} // namespace GameCore::SharedParameters

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Unit0.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/SingleUnit.auto.inl"

namespace GameCore::SharedParameters {

static const int SingleUnit_CurrentVersion = 1;

// Linux XP2 RVA 0x2d51e50
bool SingleUnit::Write(::Serialization::OStream & saveTo) const {
    saveTo << SingleUnit_CurrentVersion;
    saveTo << kUnit0;
    saveTo << uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51e90
bool SingleUnit::Read(::Serialization::IStream & loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> kUnit0;
    loadFrom >> uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51fb0
bool SingleUnit::Read(const ::Data::TypedVariantMap & kParameters) {
    return Read(kParameters, 0xd6ee6f87, 0x438a2440, &kUnit0);
}

} // namespace GameCore::SharedParameters

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51f40
AutoVariableString SingleUnit::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("Unit ID: %d:%d, uiModifiers: %u", static_cast<int>(kUnit0.GetPlayer()), kUnit0.GetID(), uiModifiers);
    return result;
}

} // namespace GameCore::SharedParameters
