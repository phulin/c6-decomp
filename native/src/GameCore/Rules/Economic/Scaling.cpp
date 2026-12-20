#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.inl"

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be3300
FixedPoint Instance::AdjustForGameSpeed(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    const int multiplier = speed == GameSpeedTypes::NO_GAMESPEED
        ? 100 : speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    return value.ScaleByPercentageClamped(FixedPoint(multiplier), nullptr);
}

// Linux XP2 RVA 0x2be38b0
int Instance::AdjustForGameSpeed(int value) {
    return AdjustForGameSpeed(FixedPoint(value)).AsInt();
}

// Linux XP2 RVA 0x2be3930
int Instance::AdjustForGameSpeedInverted(int value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    return multiplier > 0 ? Utilities::ScaleByPercentageInvertedClamped(value, multiplier) : value;
}

// Linux XP2 RVA 0x2be3980
int GameSpeedScalingMultiplier(int turns, GameSpeedTypes speed, GameSpeed_ScalingTypes type) {
    const auto* row = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed));
    for (const auto* scaling : row->GetGameSpeedScalingCollection()) {
        if (scaling->GetScalingTypeHash() != static_cast<uint>(type)) continue;
        for (const auto* duration : scaling->GetGameSpeedDurationCollection()) {
            if (duration->GetNumberOfTurnsOnStandard() == turns)
                return duration->GetNumberOfTurnsScaled();
        }
        return Utilities::ScaleByPercentageClamped(turns, scaling->GetDefaultCostMultiplier());
    }
    return 0;
}

// Linux XP2 RVA 0x2be3a70
int Instance::AdjustForGameSpeed(int value, GameSpeed_ScalingTypes type) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    int multiplier = 100;
    if (speed != GameSpeedTypes::NO_GAMESPEED) {
        if (int scaled = GameSpeedScalingMultiplier(value, speed, type)) return scaled;
        multiplier = speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    }
    return Utilities::ScaleByPercentageClamped(value, multiplier);
}

// Linux XP2 RVA 0x2be3af0
FixedPoint Instance::AdjustForGameSpeedInverted(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    if (multiplier > 0) return value.ScaleByPercentageInvertedClamped(FixedPoint(multiplier), nullptr);
    return value;
}

} // namespace GameCore::Rules::Economic
