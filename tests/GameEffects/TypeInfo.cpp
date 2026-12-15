#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "GameCore/Player/Governors.hpp"

#include <stdexcept>
#include <string_view>

using namespace GameEffects;
using namespace Simulation::Modifiers::Events;
using namespace std::literals;

static void Check(bool valid, const char* name) {
    if (!valid) throw std::runtime_error(name);
}

static void CheckProductMetadata() {
    TypeInfo belief;
    Effects::AddBelief::GetTypeInfo(belief);
    Check(Effects::AddBelief::GetTypeName() == "EFFECT_ADD_BELIEF"sv &&
          belief.GetCommonName() == "AddBelief"sv && belief.GetGameCapabilities() == "CAPABILITY_RELIGION"sv,
          "belief effect metadata");

    TypeInfo pressure;
    pressure.Argument("Amount").DefaultValue("old");
    Effects::AdjustGovernorIdentityPressure::GetTypeInfo(pressure);
    const auto& args = pressure.GetArguments();
    // XP2 writes ForeignCities twice. The second description ends at "per".
    Check(args.size() == 3 && args[0].GetName() == "Amount"sv && !args[0].HasDefaultValue() &&
          args[1].GetName() == "DomesticCities"sv && args[2].GetName() == "ForeignCities"sv &&
          args[2].GetDefaultValue() == "false"sv &&
          args[2].GetDescription() == "If true, the effect will apply only once per"sv,
          "governor pressure argument order, reuse and null default");
}

int main() {
    CheckProductMetadata();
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
    {
        TypeInfo typed, direct;
        typed.ContextInterface<IBeliefInterface>();
        direct.ContextInterface(IBeliefInterface::GetInterfaceTypeId());
        Check(typed.GetContextInterfaces() == std::string_view(direct.GetContextInterfaces()), "ContextInterface<IBeliefInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IUnitInterface>();
        direct.SubjectInterface(IUnitInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IUnitInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<ICityInterface>();
        direct.SubjectInterface(ICityInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<ICityInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IPlotInterface>();
        direct.SubjectInterface(IPlotInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IPlotInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IGovernorInterface>();
        direct.SubjectInterface(IGovernorInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IGovernorInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IProposedCombatInterface>();
        direct.SubjectInterface(IProposedCombatInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IProposedCombatInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IGameInterface>();
        direct.SubjectInterface(IGameInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IGameInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.ContextInterface<IGameInterface>();
        direct.ContextInterface(IGameInterface::GetInterfaceTypeId());
        Check(typed.GetContextInterfaces() == std::string_view(direct.GetContextInterfaces()), "ContextInterface<IGameInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.ContextInterface<ITeamInterface>();
        direct.ContextInterface(ITeamInterface::GetInterfaceTypeId());
        Check(typed.GetContextInterfaces() == std::string_view(direct.GetContextInterfaces()), "ContextInterface<ITeamInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.ContextInterface<ICityInterface>();
        direct.ContextInterface(ICityInterface::GetInterfaceTypeId());
        Check(typed.GetContextInterfaces() == std::string_view(direct.GetContextInterfaces()), "ContextInterface<ICityInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.ContextInterface<IPlayerInterface>();
        direct.ContextInterface(IPlayerInterface::GetInterfaceTypeId());
        Check(typed.GetContextInterfaces() == std::string_view(direct.GetContextInterfaces()), "ContextInterface<IPlayerInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.ContextInterface<IUnitInterface>();
        direct.ContextInterface(IUnitInterface::GetInterfaceTypeId());
        Check(typed.GetContextInterfaces() == std::string_view(direct.GetContextInterfaces()), "ContextInterface<IUnitInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IPlotYieldsInterface>();
        direct.SubjectInterface(IPlotYieldsInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IPlotYieldsInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<ICombatResultsInterface>();
        direct.SubjectInterface(ICombatResultsInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<ICombatResultsInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<IPlayerInterface>();
        direct.SubjectInterface(IPlayerInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<IPlayerInterface>");
    }
    {
        TypeInfo typed, direct;
        typed.SubjectInterface<ITeamInterface>();
        direct.SubjectInterface(ITeamInterface::GetInterfaceTypeId());
        Check(typed.GetSubjectInterfaces() == std::string_view(direct.GetSubjectInterfaces()), "SubjectInterface<ITeamInterface>");
    }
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
    const ObjectTypeId id{{0x78, 0x56, 0x34, 0x12, 0xbc, 0x9a, 0xf0, 0xde, 1, 2, 3, 4, 5, 6, 7, 8}};
    TypeInfo formatted;
    formatted.SubjectInterface(id).ContextInterface(id);
    const auto expected = "{12345678-9ABC-DEF0-0102-030405060708}"sv;
    Check(formatted.GetSubjectInterfaces() == expected && formatted.GetContextInterfaces() == expected, "GUID");
}
