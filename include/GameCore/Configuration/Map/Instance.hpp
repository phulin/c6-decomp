#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/Plot/Yields.hpp"

namespace GameCore::Configuration::Map {

struct Instance {
    Instance();
    void Initialize(Simulation::PlotYield::PropertyMap&);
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
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetValues() const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditValues() { return *values; }

private:
    Simulation::PlotYield::PropertyMap* parent = nullptr;
    Simulation::PlotYield::PropertyMap* values = nullptr;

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

} // namespace GameCore::Configuration::Map

namespace GameCore::Configuration::Game { struct Instance; }

namespace Simulation::Initialization {
namespace MapConfiguration {
[[nodiscard]] const GameCore::Configuration::Map::Instance& GetInstance(const GameCore::Configuration::Game::Instance&);
} // namespace MapConfiguration
} // namespace Simulation::Initialization
