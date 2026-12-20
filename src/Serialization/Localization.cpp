#include "GameCore/City/Buildings.hpp"
#include "Localization/String.hpp"
#include "Serialization/StringStream.hpp"
#include "Serialization/SaveLabel.hpp"

#include <bit>
#include <string_view>

namespace {
Localization::String MakeLabel(std::string_view text) {
    using Localization::String;
    String label;
    if (!text.empty()) {
        auto& key = label.base;
        key.length = static_cast<unsigned>(text.size());
        key.bufferLength = key.length + 1;
        key.buffer.reset(new char[key.bufferLength], std::default_delete<char[]>{});
        std::copy_n(text.data(), key.length, key.buffer.get());
        key.buffer.get()[key.length] = 0;
    }
    return label;
}

} // namespace

namespace Localization {
String Lookup(const char* text) {
    return MakeLabel(text ? text : "");
}

String& operator<<(String& label, const char* value) {
    auto text = std::make_shared<String>(Lookup(value));
    auto& arg = label.arguments.emplace_back();
    arg.kind = 5;
    arg.text = std::move(text);
    label.composed = {};
    return label;
}

String& operator<<(String& label, int value) {
    auto& arg = label.arguments.emplace_back();
    arg.kind = 1;
    arg.integer = value;
    return label;
}

String& operator<<(String& label, float value) {
    auto& arg = label.arguments.emplace_back();
    arg.kind = 3;
    arg.single = value;
    return label;
}

} // namespace Localization

namespace Serialization {

// SavedText is the current XP2 wire representation also used by city names.
// Preserve argument bits, names and base text without composing the string.
Simulation::SavedText SaveLabel(const Localization::String& label, unsigned depth) {
    if (depth > 64 || label.arguments.size() > UINT8_MAX)
        throw std::invalid_argument("localized argument limit");
    Simulation::SavedText text;
    const auto& key = label.base;
    if (key.buffer && key.length) {
        if (key.offset > key.bufferLength || key.length > key.bufferLength - key.offset)
            throw std::invalid_argument("invalid localization buffer range");
        text.key.assign(key.buffer.get() + key.offset, key.length);
    }
    for (const auto& arg : label.arguments) {
        auto& saved = text.arguments.emplace_back();
        saved.name = arg.name;
        switch (arg.kind) {
        case 0: break;
        case 1: saved.value = arg.integer; break;
        case 2: saved.value = arg.longInteger; break;
        case 3: saved.value = std::bit_cast<std::uint32_t>(arg.single); break;
        case 4: saved.value = std::bit_cast<std::uint64_t>(arg.real); break;
        case 5:
            if (!arg.text) throw std::invalid_argument("missing nested label");
            saved.value = SaveLabel(*arg.text, depth + 1);
            break;
        default: saved.value = 0; break;
        }
    }
    return text;
}

namespace {
Localization::String LoadLabel(const Simulation::SavedText& text) {
    auto label = MakeLabel(text.key);
    for (const auto& saved : text.arguments) {
        auto& arg = label.arguments.emplace_back();
        arg.name = saved.name;
        arg.kind = static_cast<unsigned>(saved.value.index());
        switch (arg.kind) {
        case 1: arg.integer = std::get<int>(saved.value); break;
        case 2: arg.longInteger = std::get<long>(saved.value); break;
        case 3: arg.single = std::bit_cast<float>(std::get<std::uint32_t>(saved.value)); break;
        case 4: arg.real = std::bit_cast<double>(std::get<std::uint64_t>(saved.value)); break;
        case 5:
            arg.text = std::make_shared<Localization::String>(LoadLabel(std::get<Simulation::SavedText>(saved.value)));
            break;
        }
    }
    return label;
}

} // namespace

std::ostream& Write(std::ostream& out, const Localization::String& label) {
    return Simulation::MessageStream::WriteText(out, SaveLabel(label, 0));
}

std::istream& Read(std::istream& in, Localization::String& label) {
    Simulation::SavedText text;
    Simulation::MessageStream::ReadText(in, text);
    label = LoadLabel(text);
    return in;
}

} // namespace Serialization
