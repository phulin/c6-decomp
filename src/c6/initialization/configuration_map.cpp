#include "c6/initialization/configuration_map.hpp"
#include "c6/initialization/configuration_utility.hpp"
#include "c6/initialization/starting_grants.hpp"

#include <algorithm>
#include <codecvt>
#include <cwctype>
#include <cstring>
#include <locale>
#include <stdexcept>
#include <utility>

namespace c6::initialization {
namespace {
const auto root_key = MakeHash("MAP_ROOT");
const auto size_key = MakeHash("MAP_SIZE");
const auto script_key = MakeHash("MAP_SCRIPT");
const auto import_key = MakeHash("MAP_IMPORT_FILENAME");
const auto wrap_key = MakeHash("MAP_WRAP_ON");
const auto builder_key = MakeHash("MAP_IS_WORLD_BUILDER");
const auto seed_key = MakeHash("RANDOM_SEED");

// The Linux platform copy calls strlcpy. These accessors discard its status.
template<class Char>
void copy_path(Char* destination, Hash capacity, const Char* text) {
    if (!destination || !capacity) return;
    const auto n = std::min<std::size_t>(std::char_traits<Char>::length(text), capacity - 1);
    std::copy_n(text, n, destination);
    destination[n] = 0;
}

std::u16string wide_path(const plot_yield::Property& value) {
    std::u16string text(value.bytes.size() / sizeof(char16_t), 0);
    std::memcpy(text.data(), value.bytes.data(), text.size() * sizeof(char16_t));
    text.resize(std::char_traits<char16_t>::length(text.c_str()));
    return text;
}

bool narrow_path(const plot_yield::Property& value, char* output, Hash capacity) {
    if (const char* narrow = value.AsString()) {
        copy_path(output, capacity, narrow);
    } else if (value.type == 6 && value.IsArray() && !value.bytes.empty()) {
        const auto translated = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}
                                    .to_bytes(wide_path(value));
        copy_path(output, std::min(capacity, 260u), translated.c_str());
    } else {
        return false;
    }
    return true;
}

void set_path(plot_yield::PropertyMap& values, Hash key, const char16_t* path) {
    const auto n = path && *path ? std::char_traits<char16_t>::length(path) + 1 : 0;
    values.SetOwnedBuffer(key, Data::VariantValueType::dvt_char16, path, sizeof(char16_t), n);
}
} // namespace

// Linux XP2 RVA 0x28ea2c0
MapConfiguration::MapConfiguration() { Reset(); }

// Linux XP2 RVA 0x28ea300
void MapConfiguration::Initialize(plot_yield::PropertyMap& root) {
    parent = &root;
    auto [it, created] = parent->try_emplace(root_key);
    auto& entry = it->second;
    if (created) {
        entry.type = 10;
        entry.entries = std::make_shared<plot_yield::PropertyMap>();
    }
    if (!entry.AsMap()) throw std::invalid_argument("MAP_ROOT must hold a property map");
    values = entry.entries.get();
    BindEntries();
}

// Linux XP2 RVA 0x28ea2d0
void MapConfiguration::Reset() {
    if (!values) return;
    values->clear();
    BindEntries();
}

// Linux XP2 RVA 0x28ea3c0
void MapConfiguration::BindEntries() {
    ConfigurationUtility::SetDefaultValue(values, size_key, 0, false);
}

// Linux XP2 RVA 0x28ea400
bool MapConfiguration::HasScript() const {
    const auto& script = values->GetVariant(script_key);
    return (script.flags & 0x20000000) && script.GetElementCount() &&
           (script.type == 5 || script.type == 6);
}

// Linux XP2 RVA 0x28ea510
bool MapConfiguration::GetScript(wchar_t* output, Hash capacity) const {
    const auto& script = values->GetVariant(script_key);
    std::wstring text;
    if (script.bytes.empty()) return false;
    if (const auto* narrow = script.AsString()) {
        text = std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.from_bytes(narrow);
    } else if (script.type == 6 && (script.flags & 0x20000000)) {
        const auto* begin = script.bytes.data();
        text = std::wstring_convert<std::codecvt_utf16<wchar_t, 0x10ffff, std::little_endian>>{}
                   .from_bytes(begin, begin + script.bytes.size());
        text.resize(std::char_traits<wchar_t>::length(text.c_str()));
    } else {
        return false;
    }
    if (output && capacity) {
        const auto count = std::min<std::size_t>({text.size(), 259, capacity - 1});
        std::copy_n(text.data(), count, output);
        output[count] = 0;
    }
    return true;
}

// Linux XP2 RVA 0x28ea6e0
void MapConfiguration::SetScript(const char* path) {
    plot_yield::Property script;
    script.Set(path);
    (*values)[script_key] = std::move(script);
}

// Linux XP2 RVA 0x28ea800
void MapConfiguration::SetMapWorldWrap(bool wrap) { (*values)[wrap_key].Set(wrap); }

// Linux XP2 RVA 0x28ea9f0
void MapConfiguration::SetMapSize(Id size) { (*values)[size_key].Set(size); }

// The host supplies the seed property before map generation.
void MapConfiguration::SetSeedInput(Hash seed) { (*values)[seed_key].Set(seed); }

// Linux XP2 RVA 0x28ea7e0
bool MapConfiguration::GetMapWorldWrap() const { return bool(values->GetVariant(wrap_key)); }

// Linux XP2 RVA 0x28ea840
bool MapConfiguration::IsWorldBuilder() const {
    if (bool(values->GetVariant(builder_key))) return true;
    if (!HasScript()) return false;
    wchar_t path[260]{};
    GetScript(path, std::size(path));
    const std::wstring_view name(path);
    const auto dot = name.rfind(L'.');
    if (dot == name.npos) return false;
    return std::ranges::equal(name.substr(dot), std::wstring_view(L".civ6map"),
                              [](wchar_t c, wchar_t expected) { return std::towlower(c) == std::wint_t(expected); });
}

// Linux XP2 RVA 0x28ea9b0
void MapConfiguration::SetWorldBuilder(bool state) { (*values)[builder_key].Set(state); }

// Linux XP2 RVA 0x28ea9d0
Id MapConfiguration::GetMapSize() const { return values->GetVariant(size_key).AsInt(); }

// Linux XP2 RVA 0x28eaa10
Hash MapConfiguration::GetRandomSeed() const { return values->GetVariant(seed_key).AsUnsigned(); }

// Linux XP2 RVA 0x2973e40
const plot_yield::PropertyMap& MapConfiguration::GetValues() const { return *values; }

// Linux XP2 RVA 0x28eaa30
const MapConfiguration& map_configuration::GetInstance(const Configuration& configuration) {
    return configuration.GetMapConfiguration();
}

} // namespace c6::initialization

namespace c6::initialization {

// Linux XP2 RVA 0x28ea3e0
bool MapConfiguration::IsRandomMapScript() const {
    return bool(values->GetVariant(MakeHash("IS_RANDOM_MAP_SCRIPT")));
}

// Linux XP2 RVA 0x28ea460
bool MapConfiguration::GetScript(char16_t* output, Hash capacity) const {
    const auto& value = values->GetVariant(script_key);
    if (value.type == 6 && value.IsArray() && !value.bytes.empty()) {
        copy_path(output, capacity, wide_path(value).c_str());
    } else if (const char* narrow = value.AsString()) {
        const auto translated = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}
                                    .from_bytes(narrow);
        copy_path(output, std::min(capacity, 260u), translated.c_str());
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x28ea600
bool MapConfiguration::GetScript(char* output, Hash capacity) const {
    return narrow_path(values->GetVariant(script_key), output, capacity);
}

// Linux XP2 RVA 0x28ea6c0
void MapConfiguration::SetScript(const char16_t* path) {
    set_path(*values, script_key, path);
}

// Linux XP2 RVA 0x28ea700
bool MapConfiguration::GetMapImportFilename(char* output, Hash capacity) const {
    return narrow_path(values->GetVariant(import_key), output, capacity);
}

// Linux XP2 RVA 0x28ea7c0
void MapConfiguration::SetMapImportFilename(const char16_t* path) {
    set_path(*values, import_key, path);
}

// Linux XP2 RVA 0x28ea820
bool MapConfiguration::IsRandomMapSize() const {
    return bool(values->GetVariant(MakeHash("IS_RANDOM_MAP_SIZE")));
}

} // namespace c6::initialization
