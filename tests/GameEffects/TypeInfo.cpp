#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include <stdexcept>
#include <string_view>

using namespace GameEffects;
using namespace std::literals;

static void Check(bool valid, const char* name) {
    if (!valid) throw std::runtime_error(name);
}

int main() {
    TypeInfo info;
    TypeInfoArgument arg(nullptr);
    Check(!arg.HasName() && arg.GetName() == ""sv, "initial Name");
    Check(&arg.Name("a").Name("b") == &arg && arg.HasName() &&
          arg.GetName() == "b"sv, "TypeInfoArgument Name");
    arg.Name(nullptr);
    Check(arg.GetName() == ""sv, "null Name");
    Check(!arg.HasCommonName() && arg.GetCommonName() == ""sv, "initial CommonName");
    Check(&arg.CommonName("a").CommonName("b") == &arg && arg.HasCommonName() &&
          arg.GetCommonName() == "b"sv, "TypeInfoArgument CommonName");
    arg.CommonName(nullptr);
    Check(arg.GetCommonName() == ""sv, "null CommonName");
    Check(!arg.HasDescription() && arg.GetDescription() == ""sv, "initial Description");
    Check(&arg.Description("a").Description("b") == &arg && arg.HasDescription() &&
          arg.GetDescription() == "b"sv, "TypeInfoArgument Description");
    arg.Description(nullptr);
    Check(arg.GetDescription() == ""sv, "null Description");
    Check(!arg.HasArgumentType() && arg.GetArgumentType() == ""sv, "initial ArgumentType");
    Check(&arg.ArgumentType("a").ArgumentType("b") == &arg && arg.HasArgumentType() &&
          arg.GetArgumentType() == "b"sv, "TypeInfoArgument ArgumentType");
    arg.ArgumentType(nullptr);
    Check(arg.GetArgumentType() == ""sv, "null ArgumentType");
    Check(!arg.HasDefaultValue() && arg.GetDefaultValue() == ""sv, "initial DefaultValue");
    Check(&arg.DefaultValue("a").DefaultValue("b") == &arg && arg.HasDefaultValue() &&
          arg.GetDefaultValue() == "b"sv, "TypeInfoArgument DefaultValue");
    arg.DefaultValue(nullptr);
    Check(arg.GetDefaultValue() == ""sv, "null DefaultValue");
    Check(!arg.HasMinValue() && arg.GetMinValue() == ""sv, "initial MinValue");
    Check(&arg.MinValue("a").MinValue("b") == &arg && arg.HasMinValue() &&
          arg.GetMinValue() == "b"sv, "TypeInfoArgument MinValue");
    arg.MinValue(nullptr);
    Check(arg.GetMinValue() == ""sv, "null MinValue");
    Check(!arg.HasMaxValue() && arg.GetMaxValue() == ""sv, "initial MaxValue");
    Check(&arg.MaxValue("a").MaxValue("b") == &arg && arg.HasMaxValue() &&
          arg.GetMaxValue() == "b"sv, "TypeInfoArgument MaxValue");
    arg.MaxValue(nullptr);
    Check(arg.GetMaxValue() == ""sv, "null MaxValue");
    Check(!arg.HasDatabaseKind() && arg.GetDatabaseKind() == ""sv, "initial DatabaseKind");
    Check(&arg.DatabaseKind("a").DatabaseKind("b") == &arg && arg.HasDatabaseKind() &&
          arg.GetDatabaseKind() == "b"sv, "TypeInfoArgument DatabaseKind");
    arg.DatabaseKind(nullptr);
    Check(arg.GetDatabaseKind() == ""sv, "null DatabaseKind");
    Check(!info.HasCommonName() && info.GetCommonName() == ""sv, "initial CommonName");
    Check(&info.CommonName("a").CommonName("b") == &info && info.HasCommonName() &&
          info.GetCommonName() == "b"sv, "TypeInfo CommonName");
    info.CommonName(nullptr);
    Check(info.GetCommonName() == ""sv, "null CommonName");
    Check(!info.HasDescription() && info.GetDescription() == ""sv, "initial Description");
    Check(&info.Description("a").Description("b") == &info && info.HasDescription() &&
          info.GetDescription() == "b"sv, "TypeInfo Description");
    info.Description(nullptr);
    Check(info.GetDescription() == ""sv, "null Description");
    Check(!info.HasTags() && info.GetTags() == ""sv, "initial Tags");
    Check(&info.Tag("a").Tag("b") == &info && info.HasTags() &&
          info.GetTags() == "a,b"sv, "TypeInfo Tag");
    info.Tag(nullptr);
    Check(info.GetTags() == "a,b"sv, "null Tag");
    Check(!info.HasGameCapabilities() && info.GetGameCapabilities() == ""sv, "initial GameCapabilities");
    Check(&info.GameCapability("a").GameCapability("b") == &info && info.HasGameCapabilities() &&
          info.GetGameCapabilities() == "a,b"sv, "TypeInfo GameCapability");
    info.GameCapability(nullptr);
    Check(info.GetGameCapabilities() == "a,b"sv, "null GameCapability");
    Check(!info.HasContextInterfaces() && info.GetContextInterfaces() == ""sv, "initial ContextInterfaces");
    Check(&info.ContextInterface("a").ContextInterface("b") == &info && info.HasContextInterfaces() &&
          info.GetContextInterfaces() == "a,b"sv, "TypeInfo ContextInterface");
    info.ContextInterface(nullptr);
    Check(info.GetContextInterfaces() == "a,b"sv, "null ContextInterface");
    Check(!info.HasSubjectInterfaces() && info.GetSubjectInterfaces() == ""sv, "initial SubjectInterfaces");
    Check(&info.SubjectInterface("a").SubjectInterface("b") == &info && info.HasSubjectInterfaces() &&
          info.GetSubjectInterfaces() == "a,b"sv, "TypeInfo SubjectInterface");
    info.SubjectInterface(nullptr);
    Check(info.GetSubjectInterfaces() == "a,b"sv, "null SubjectInterface");
    TypeInfo typed;
    typed.ContextInterface<IBeliefInterface>();
    typed.SubjectInterface<IUnitInterface>();
    typed.SubjectInterface<ICityInterface>();
    typed.SubjectInterface<IPlotInterface>();
    typed.SubjectInterface<IGovernorInterface>();
    typed.SubjectInterface<IProposedCombatInterface>();
    typed.SubjectInterface<IGameInterface>();
    typed.ContextInterface<IGameInterface>();
    typed.ContextInterface<ITeamInterface>();
    typed.ContextInterface<ICityInterface>();
    typed.ContextInterface<IPlayerInterface>();
    typed.ContextInterface<IUnitInterface>();
    typed.SubjectInterface<IPlotYieldsInterface>();
    typed.SubjectInterface<ICombatResultsInterface>();
    typed.SubjectInterface<IPlayerInterface>();
    typed.SubjectInterface<ITeamInterface>();
    Check(typed.GetContextInterfaces() ==
          "{DC58EE60-2B48-447D-B9DF-E623A67CA169},"
          "{8C5F89F4-5CF8-4DED-A5C4-DCBC1C2F514B},"
          "{211EBD46-7DBA-4F44-83D8-2CE4C700D569},"
          "{DE7BB784-1E7F-4245-95D5-517202F0CB64},"
          "{3BCA4C49-F422-44AE-8A10-857B3ECEFD3A},"
          "{B3DF7354-0054-4FA5-9423-324C7704DA9F}"sv, "Context interface IDs");
    Check(typed.GetSubjectInterfaces() ==
          "{B3DF7354-0054-4FA5-9423-324C7704DA9F},"
          "{DE7BB784-1E7F-4245-95D5-517202F0CB64},"
          "{B653A88B-121D-43AF-8917-2EADA2D39F84},"
          "{C58ED836-370A-4E08-8A5B-0323B631B4B6},"
          "{270E5F73-E94B-4A0E-BA2E-9C9752368FB9},"
          "{8C5F89F4-5CF8-4DED-A5C4-DCBC1C2F514B},"
          "{0F636A11-F075-48F6-8B64-54CE8110919C},"
          "{6258686F-6965-486D-8655-B29CB7906326},"
          "{3BCA4C49-F422-44AE-8A10-857B3ECEFD3A},"
          "{211EBD46-7DBA-4F44-83D8-2CE4C700D569}"sv, "Subject interface IDs");
    Check(!arg.GetIsRequired() && arg.IsRequired().GetIsRequired(), "required flag");
    auto* copy = new TypeInfoArgument(arg.Name("name").MinValue("2").DefaultValue("long enough to allocate outside small string storage"));
    arg.Name(nullptr).MinValue(nullptr).DefaultValue(nullptr);
    Check(copy->GetName() == "name"sv && copy->GetMinValue() == "2"sv &&
          copy->HasDefaultValue() && copy->GetIsRequired(), "argument copy");
    delete copy;
    Check(info.GetArguments().empty(), "empty arguments");
    auto& first = info.Argument("City").ArgumentType("ID");
    Check(&first == &info.Argument("City"), "reuse argument");
    info.Argument("city").IsRequired();
    Check(info.GetArguments().size() == 2 && info.GetArguments()[0].GetArgumentType() == "ID"sv &&
          info.GetArguments()[1].GetIsRequired(), "case-sensitive ordered arguments");
    const ModifierObjectTypeId id{0x12345678, 0x9abc, 0xdef0, {1, 2, 3, 4, 5, 6, 7, 8}};
    TypeInfo formatted;
    formatted.SubjectInterface(id).ContextInterface(id);
    const auto expected = "{12345678-9ABC-DEF0-0102-030405060708}"sv;
    Check(formatted.GetSubjectInterfaces() == expected && formatted.GetContextInterfaces() == expected, "GUID");
}
