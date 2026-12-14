// The offline XP2 check supplies the list of products from the function records.
#include "GameEffects/type_info.hpp"

#include <iostream>

void CheckName(const char* address, const char* name) {
    std::cout << address << '\t' << name << '\n';
}

void CheckInfo(const char* address, void (*populate)(GameEffects::TypeInfo&)) {
    for (bool prefill : {false, true}) {
        GameEffects::TypeInfo info;
        if (prefill) {
            info.CommonName("old").Description("old").Tag("old").GameCapability("old")
                .ContextInterface("old").SubjectInterface("old");
            info.Argument("Amount").DefaultValue("old");
        }
        populate(info);
        std::cout << address << '\t' << info.GetCommonName() << '\t' << info.GetDescription()
                  << '\t' << info.GetTags() << '\t' << info.GetGameCapabilities()
                  << '\t' << info.GetContextInterfaces() << '\t' << info.GetSubjectInterfaces();
        for (const auto& arg : info.GetArguments())
            std::cout << '\t' << arg.GetName() << '\t' << arg.GetCommonName() << '\t' << arg.GetDescription()
                      << '\t' << arg.GetArgumentType() << '\t' << arg.GetDefaultValue() << '\t' << arg.GetMinValue()
                      << '\t' << arg.GetMaxValue() << '\t' << arg.GetDatabaseKind() << '\t' << arg.GetIsRequired();
        std::cout << '\n';
    }
}
