#pragma once

#include "xp2/types.hpp"

#include "c6/plot_yield/plot_yield.hpp"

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

public:
    // XP2 declaration 0x28ea3e0
    bool IsRandomMapScript() const;
    // XP2 declaration 0x28ea460
    // DWARF: bool GetScript(char16 * pszBuffer, uint uiBufferLength) const;
    bool GetScript(::xp2::Type<"char16"> * pszBuffer, unsigned int uiBufferLength) const;
    // XP2 declaration 0x28ea600
    bool GetScript(char * pszBuffer, unsigned int uiBufferLength) const;
    // XP2 declaration 0x28ea6c0
    // DWARF: void SetScript(const char16 * pszBuffer);
    void SetScript(const ::xp2::Type<"char16"> * pszBuffer);
    // XP2 declaration 0x28ea700
    bool GetMapImportFilename(char * pszBuffer, unsigned int uiBufferLength) const;
    // XP2 declaration 0x28ea7c0
    // DWARF: void SetMapImportFilename(const char16 * pszBuffer);
    void SetMapImportFilename(const ::xp2::Type<"char16"> * pszBuffer);
    // XP2 declaration 0x28ea820
    bool IsRandomMapSize() const;
};

struct Configuration;
namespace map_configuration {
[[nodiscard]] const MapConfiguration& GetInstance(const Configuration&);
} // namespace map_configuration
} // namespace c6::initialization
