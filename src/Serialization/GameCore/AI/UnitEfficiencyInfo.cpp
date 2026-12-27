#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/UnitEfficiencyInfo.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21bc9e0
OStream& operator<<(OStream& stream, const GameCore::AI::UnitEfficiencyInfo& value) {
    const int version = 4;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.UnitType),
                     GameCore::Definitions::GetUnitDefinitions());
    stream << value.MaxDamage;
    stream << value.IsObsolete;
    stream << value.IsRanged;
    stream << value.IsNaval;
    stream << value.HasZoneOfControl;
    stream << value.CivUnique;
    stream << value.ExcludeFromEfficiencyCalculation;
    stream << value.CanBuild;
    stream << value.Speed;
    stream << value.Range;
    stream << value.MainCombatStrength;
    stream << value.Defense;
    stream << value.NumInUse;
    stream << value.EfficiencyAgainstAllEnemies;
    stream << value.EfficiencyAgainstEveryone;
    stream << value.EfficiencyAgainstPlayer;
    stream << value.RawEfficiency;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.MaintenainceResource),
                     GameCore::Definitions::GetResourceDefinitions());
    stream << value.NumResourceNeeded;
    return stream;
}

// Linux XP2 RVA 0x21bcb20
IStream& operator>>(IStream& stream, GameCore::AI::UnitEfficiencyInfo& value) {
    int version;
    stream >> version;
    value.UnitType = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    stream >> value.MaxDamage;
    stream >> value.IsObsolete;
    stream >> value.IsRanged;
    stream >> value.IsNaval;
    stream >> value.HasZoneOfControl;
    stream >> value.CivUnique;
    ReadVersioned(stream, value.ExcludeFromEfficiencyCalculation, version, 2, false);
    stream >> value.CanBuild;
    stream >> value.Speed;
    stream >> value.Range;
    stream >> value.MainCombatStrength;
    stream >> value.Defense;
    stream >> value.NumInUse;
    stream >> value.EfficiencyAgainstAllEnemies;
    stream >> value.EfficiencyAgainstEveryone;
    value.EfficiencyAgainstPlayer.assign(64, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.EfficiencyAgainstPlayer, version, 3, value.EfficiencyAgainstPlayer);
    stream >> value.RawEfficiency;
    value.MaintenainceResource = static_cast<GameCore::ResourceTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetResourceDefinitions(), version, 4, -1));
    ReadVersioned(stream, value.NumResourceNeeded, version, 4, 0);
    return stream;
}

} // namespace Serialization
