#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"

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

} // namespace Serialization
