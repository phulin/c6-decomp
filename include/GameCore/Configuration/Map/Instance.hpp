#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/Plot/Yields.hpp"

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
    bool IsRandomMapScript() const;
    // DWARF: bool GetScript(char16 * pszBuffer, uint uiBufferLength) const;
    bool GetScript(char16_t* pszBuffer, unsigned int uiBufferLength) const;
    bool GetScript(char * pszBuffer, unsigned int uiBufferLength) const;
    // DWARF: void SetScript(const char16 * pszBuffer);
    void SetScript(const char16_t* pszBuffer);
    bool GetMapImportFilename(char * pszBuffer, unsigned int uiBufferLength) const;
    // DWARF: void SetMapImportFilename(const char16 * pszBuffer);
    void SetMapImportFilename(const char16_t* pszBuffer);
    bool IsRandomMapSize() const;
};

struct Configuration;
namespace map_configuration {
[[nodiscard]] const MapConfiguration& GetInstance(const Configuration&);
} // namespace map_configuration
} // namespace c6::initialization
