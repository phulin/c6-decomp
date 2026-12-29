#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_DoNothing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitGreatPeoplePointsPerKill.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreResourceMaintenance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <cassert>
#include <string_view>

using namespace GameEffects;
using namespace std::literals;

int main() {
    Effects::DoNothing effect;
    IModifierEffect& base = effect;
    assert(base.Apply({}, 9));
    assert(!base.SupportsRemove());
    assert(!base.Remove({}, 9));
    std::string value = "unchanged";
    assert(!base.GetMetaDataValue("unknown", {}, 9, value));
    assert(value == "unchanged");

    TypeInfo player, unit;
    player.SubjectInterface<IPlayerInterface>();
    unit.SubjectInterface<IUnitInterface>();

    TypeInfo belief;
    Effects::AddBelief::GetTypeInfo(belief);
    assert(belief.GetCommonName() == "AddBelief"sv);
    assert(belief.GetGameCapabilities() == "CAPABILITY_RELIGION"sv);
    assert(std::string_view(belief.GetSubjectInterfaces()) == player.GetSubjectInterfaces());
    assert(belief.GetArguments().empty());

    TypeInfo kill;
    Effects::AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(kill);
    assert(std::string_view(kill.GetSubjectInterfaces()) == unit.GetSubjectInterfaces());
    const auto& args = kill.GetArguments();
    assert(args.size() == 2);
    assert(args[0].GetName() == "Amount"sv && !args[0].GetIsRequired());
    assert(args[1].GetName() == "GreatPersonClassType"sv && args[1].GetIsRequired());
    assert(args[1].GetDatabaseKind() == "KIND_GREAT_PERSON_CLASS"sv);

    TypeInfo upkeep;
    Effects::AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(upkeep);
    assert(upkeep.GetArguments().size() == 1);
    assert(upkeep.GetArguments()[0].GetDefaultValue() == "false"sv);
    assert(upkeep.GetArguments()[0].GetArgumentType() == "bool"sv);
}
