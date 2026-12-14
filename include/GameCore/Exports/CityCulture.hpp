#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICityCulture1.hpp"

namespace GameCore::Exports {

class CityCulture : public GameCore::Interfaces::ICityCulture1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityCulture(GameCore::City::Culture * pkCulture);
    CityCulture(const GameCore::Cache::City::Culture * pkCulture);
    ~CityCulture();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7b6e0
    void FillCache(GameCore::CityCulture::Reflection::Constants1 * pkData) override;
    // XP2 declaration 0x2c7b6f0
    void FillCache(GameCore::CityCulture::Reflection::Variants1 * pkData, bool bOnlyChanged) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Culture * m_pkCulture;  // 0x8
    const GameCore::Cache::City::Culture * m_pkCacheCulture;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
