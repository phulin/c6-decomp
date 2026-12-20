#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ArgumentDefinition.hpp"

#include <cctype>

namespace GameEffects {

// Linux XP2 RVA 0x2326130
ArgumentProcessor::ArgumentProcessor(const ArgumentList& arguments, const ModifierObjectReference& owner)
    : m_Arguments(&arguments), m_Owner(owner) {}

// Linux XP2 RVA 0x20dd310
// Linux XP2 RVA 0x20e0c60
ArgumentProcessor::~ArgumentProcessor() = default;

// Linux XP2 RVA 0x2326350
const ArgumentDefinition* ArgumentProcessor::FindArgument(ArgumentName name) const {
    for (const auto& arg : *m_Arguments)
        if (name == ArgumentName(arg.Name.c_str())) return &arg;
    return nullptr;
}

// Linux XP2 RVA 0x2326620
bool ArgumentProcessor::TryGetValue(ArgumentName name, ArgumentString& out_value) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    out_value = arg->Value;
    return true;
}

// Linux XP2 RVA 0x2326ea0
void ArgumentProcessor::Trim(std::string& text) const {
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) text.pop_back();
    const auto start = std::find_if_not(text.begin(), text.end(),
        [](unsigned char c) { return std::isspace(c); });
    text.erase(text.begin(), start);
}

// Linux XP2 RVA 0x23268a0
void ArgumentProcessor::Tokenize(const std::string& text, std::vector<std::string>& out) const {
    auto start = text.find_first_not_of(',');
    while (start != std::string::npos) {
        const auto end = text.find(',', start);
        auto token = text.substr(start, end - start);
        Trim(token);
        out.push_back(std::move(token));
        start = text.find_first_not_of(',', end);
    }
}

// Linux XP2 RVA 0x2326cd0
auto ArgumentProcessor::GetStringValues(ArgumentName name, ArgumentStringList& values) const
    -> ArgumentStringList::iterator {
    auto out = values.begin();
    if (const auto* arg = FindArgument(name)) {
        std::vector<std::string> tokens;
        tokens.reserve(MAX_ARGUMENT_ITEMS);
        Tokenize(arg->Value, tokens);
        for (const auto& token : tokens) {
            if (out == values.end()) break;
            *out++ = token;
        }
    }
    return out;
}

} // namespace GameEffects
