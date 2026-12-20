#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Configuration/Utility.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"

#include <algorithm>
#include <codecvt>
#include <cwctype>
#include <cstring>
#include <locale>
#include <stdexcept>
#include <utility>

namespace Simulation::Initialization {
namespace {
const auto root_key = GameCore::Utilities::MakeHash("MAP_ROOT");
const auto size_key = GameCore::Utilities::MakeHash("MAP_SIZE");
const auto script_key = GameCore::Utilities::MakeHash("MAP_SCRIPT");
const auto import_key = GameCore::Utilities::MakeHash("MAP_IMPORT_FILENAME");
const auto wrap_key = GameCore::Utilities::MakeHash("MAP_WRAP_ON");
const auto builder_key = GameCore::Utilities::MakeHash("MAP_IS_WORLD_BUILDER");
const auto seed_key = GameCore::Utilities::MakeHash("RANDOM_SEED");

// The Linux platform copy calls strlcpy. These accessors discard its status.
template<class Char>
void copy_path(Char* destination, Hash capacity, const Char* text) {
    if (!destination || !capacity) return;
    const auto n = std::min<std::size_t>(std::char_traits<Char>::length(text), capacity - 1);
    std::copy_n(text, n, destination);
    destination[n] = 0;
}

std::u16string wide_path(const PlotYield::Property& value) {
    const auto* data = static_cast<const char16_t*>(value);
    if (!data) return {};
    const auto count = value.bytes.empty() ? value.GetElementCount() : value.bytes.size() / sizeof(char16_t);
    std::u16string text(count, 0);
    std::memcpy(text.data(), data, text.size() * sizeof(char16_t));
    text.resize(std::char_traits<char16_t>::length(text.c_str()));
    return text;
}

bool narrow_path(const PlotYield::Property& value, char* output, Hash capacity) {
    if (const char* narrow = value.AsString()) {
        copy_path(output, capacity, narrow);
    } else if (static_cast<const char16_t*>(value)) {
        const auto translated = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}
                                    .to_bytes(wide_path(value));
        copy_path(output, std::min(capacity, 260u), translated.c_str());
    } else {
        return false;
    }
    return true;
}

void set_path(PlotYield::PropertyMap& values, Hash key, const char16_t* path) {
    const auto n = path && *path ? std::char_traits<char16_t>::length(path) + 1 : 0;
    values.SetOwnedBuffer(key, Data::VariantValueType::dvt_char16, path, sizeof(char16_t), n);
}
} // namespace

}

namespace GameCore::Configuration::Map {

Simulation::PlotYield::PropertyMap& Instance::EditValues() { return *values; }

// Linux XP2 RVA 0x28ea2c0
Instance::Instance() { Reset(); }

// Linux XP2 RVA 0x28ea300
void Instance::Initialize(Simulation::PlotYield::PropertyMap& root) {
    parent = &root;
    auto [it, created] = parent->try_emplace(Simulation::Initialization::root_key);
    auto& entry = it->second;
    if (created) {
        entry.type = 10;
        entry.entries = std::make_shared<Simulation::PlotYield::PropertyMap>();
    }
    if (!entry.AsMap()) throw std::invalid_argument("MAP_ROOT must hold a property map");
    values = entry.entries.get();
    BindEntries();
}

// Linux XP2 RVA 0x28ea2d0
void Instance::Reset() {
    if (!values) return;
    values->clear();
    BindEntries();
}

// Linux XP2 RVA 0x28ea3c0
void Instance::BindEntries() {
    GameCore::Configuration::Utility::SetDefaultValue(values, Simulation::Initialization::size_key, 0, false);
}

// Linux XP2 RVA 0x28ea400
bool Instance::HasScript() const {
    const auto& script = values->GetVariant(Simulation::Initialization::script_key);
    return (script.flags & 0x20000000) && script.GetElementCount() &&
           (script.type == 5 || script.type == 6);
}

// Linux XP2 RVA 0x28ea510
bool Instance::GetScript(wchar_t* output, Simulation::Initialization::Hash capacity) const {
    const auto& script = values->GetVariant(Simulation::Initialization::script_key);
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
void Instance::SetScript(const char* path) {
    Simulation::PlotYield::Property script;
    script.Set(path);
    (*values)[Simulation::Initialization::script_key] = std::move(script);
}

// Linux XP2 RVA 0x28ea800
void Instance::SetMapWorldWrap(bool wrap) { (*values)[Simulation::Initialization::wrap_key].Set(wrap); }

// Linux XP2 RVA 0x28ea9f0
void Instance::SetMapSize(Simulation::Initialization::Id size) { (*values)[Simulation::Initialization::size_key].Set(size); }

// The host supplies the seed property before map generation.
void Instance::SetSeedInput(Simulation::Initialization::Hash seed) { (*values)[Simulation::Initialization::seed_key].Set(seed); }

// Linux XP2 RVA 0x28ea7e0
bool Instance::GetMapWorldWrap() const { return bool(values->GetVariant(Simulation::Initialization::wrap_key)); }

// Linux XP2 RVA 0x28ea840
bool Instance::IsWorldBuilder() const {
    if (bool(values->GetVariant(Simulation::Initialization::builder_key))) return true;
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
void Instance::SetWorldBuilder(bool state) { (*values)[Simulation::Initialization::builder_key].Set(state); }

// Linux XP2 RVA 0x28ea9d0
Simulation::Initialization::Id Instance::GetMapSize() const { return values->GetVariant(Simulation::Initialization::size_key).AsInt(); }

// Linux XP2 RVA 0x28eaa10
Simulation::Initialization::Hash Instance::GetRandomSeed() const { return values->GetVariant(Simulation::Initialization::seed_key).AsUnsigned(); }

// Linux XP2 RVA 0x2973e40
const Simulation::PlotYield::PropertyMap& Instance::GetValues() const { return *values; }

} // namespace GameCore::Configuration::Map

namespace Simulation::Initialization {

// Linux XP2 RVA 0x28eaa30
const GameCore::Configuration::Map::Instance& MapConfiguration::GetInstance(const GameCore::Configuration::Game::Instance& configuration) {
    return configuration.GetMapConfiguration();
}

} // namespace Simulation::Initialization

namespace GameCore::Configuration::Map {

// Linux XP2 RVA 0x28ea3e0
bool Instance::IsRandomMapScript() const {
    return bool(values->GetVariant(GameCore::Utilities::MakeHash("IS_RANDOM_MAP_SCRIPT")));
}

// Linux XP2 RVA 0x28ea460
bool Instance::GetScript(char16_t* output, Simulation::Initialization::Hash capacity) const {
    const auto& value = values->GetVariant(Simulation::Initialization::script_key);
    if (static_cast<const char16_t*>(value)) {
        Simulation::Initialization::copy_path(output, capacity, Simulation::Initialization::wide_path(value).c_str());
    } else if (const char* narrow = value.AsString()) {
        const auto translated = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}
                                    .from_bytes(narrow);
        Simulation::Initialization::copy_path(output, std::min(capacity, 260u), translated.c_str());
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x28ea600
bool Instance::GetScript(char* output, Simulation::Initialization::Hash capacity) const {
    return Simulation::Initialization::narrow_path(values->GetVariant(Simulation::Initialization::script_key), output, capacity);
}

// Linux XP2 RVA 0x28ea6c0
void Instance::SetScript(const char16_t* path) {
    Simulation::Initialization::set_path(*values, Simulation::Initialization::script_key, path);
}

// Linux XP2 RVA 0x28ea700
bool Instance::GetMapImportFilename(char* output, Simulation::Initialization::Hash capacity) const {
    return Simulation::Initialization::narrow_path(values->GetVariant(Simulation::Initialization::import_key), output, capacity);
}

// Linux XP2 RVA 0x28ea7c0
void Instance::SetMapImportFilename(const char16_t* path) {
    Simulation::Initialization::set_path(*values, Simulation::Initialization::import_key, path);
}

// Linux XP2 RVA 0x28ea820
bool Instance::IsRandomMapSize() const {
    return bool(values->GetVariant(GameCore::Utilities::MakeHash("IS_RANDOM_MAP_SIZE")));
}

} // namespace GameCore::Configuration::Map
