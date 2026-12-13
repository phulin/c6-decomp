#pragma once

#include "c6/plot_yield.hpp"

namespace c6::initialization {

struct MapConfiguration {
    MapConfiguration();
    void Initialize(plot_yield::PropertyMap&);
    void Reset();
    void BindEntries();
    [[nodiscard]] bool HasScript() const;
    bool GetScript(wchar_t*, std::uint32_t capacity) const;
    void SetScript(const char*);
    void SetMapWorldWrap(bool);
    void SetMapSize(std::int32_t);
    void SetSeedInput(std::uint32_t);
    [[nodiscard]] bool GetMapWorldWrap() const;
    [[nodiscard]] bool IsWorldBuilder() const;
    void SetWorldBuilder(bool);
    [[nodiscard]] std::int32_t GetMapSize() const;
    [[nodiscard]] std::uint32_t GetRandomSeed() const;
    [[nodiscard]] const plot_yield::PropertyMap& GetValues() const;
    [[nodiscard]] plot_yield::PropertyMap& EditValues() { return *values; }

private:
    plot_yield::PropertyMap* parent = nullptr;
    plot_yield::PropertyMap* values = nullptr;
};

namespace map_configuration {
// The simulator supplies the current game configuration explicitly.
// Linux XP2 RVA 0x28eaa30
const MapConfiguration& GetInstance(const auto& configuration) {
    return configuration.GetMapConfiguration();
}
} // namespace map_configuration
} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Configuration::Map::Instance
namespace GameCore::Configuration::Map {
class Instance {
public:
    // XP2 declaration 0x28ea3e0
    bool IsRandomMapScript() const;
    // XP2 declaration 0x28ea460
    bool GetScript(char16 * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea600
    bool GetScript(char * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea6c0
    void SetScript(const char16 * pszBuffer);
    // XP2 declaration 0x28ea700
    bool GetMapImportFilename(char * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea7c0
    void SetMapImportFilename(const char16 * pszBuffer);
    // XP2 declaration 0x28ea820
    bool IsRandomMapSize() const;
    // No separate body
    Data::TypedVariantMap & EditValues() const;
protected:
    Data::TypedVariantMap * m_pkParent;  // offset 0x0
    Data::TypedVariantMap * m_pkVariants;  // offset 0x8
};
}
#endif // XP2 scaffold
