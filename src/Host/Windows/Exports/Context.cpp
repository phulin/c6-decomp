#include "Reconstruction/inc/AutoVariableBodies.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_ScriptSystemUtility.h"

namespace GameCore::XP2::Context {
extern ::Types::GUID CIV6_DLL_GUID;
extern const char* CIV6_DLL_VERSION;
extern uint CIV6_SERIALIZATION_MAJOR_VERSION;
extern uint CIV6_SERIALIZATION_MINOR_VERSION;
extern const char* CIV6_SERIALIZATION_EXTENDED_VERSION_INFO;
}

namespace GameCore::Exports {

::Types::GUID Context::GetDLLGUID() { return XP2::Context::CIV6_DLL_GUID; }

const char* Context::GetDLLVersion() { return XP2::Context::CIV6_DLL_VERSION; }

void Context::GetSerializationVersion(uint* major, uint* minor, const char** extended) const {
    if (major) *major = XP2::Context::CIV6_SERIALIZATION_MAJOR_VERSION;
    if (minor) *minor = XP2::Context::CIV6_SERIALIZATION_MINOR_VERSION;
    if (extended) *extended = XP2::Context::CIV6_SERIALIZATION_EXTENDED_VERSION_INFO;
}

Interfaces::IScriptSystemUtility1* Context::GetScriptSystemUtility() {
    static ScriptSystemUtility utility;
    return &utility;
}

} // namespace GameCore::Exports

#include <EASTL/vector.h>
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

extern "C" {
__declspec(dllimport) int __stdcall HeapDestroy(void*);
__declspec(dllimport) void* __stdcall HeapCreate(unsigned long, size_t, size_t);
__declspec(dllimport) int __stdcall HeapSetInformation(void*, int, void*, size_t);
__declspec(dllimport) void* __stdcall HeapAlloc(void*, unsigned long, size_t);
__declspec(dllimport) int __stdcall HeapFree(void*, unsigned long, void*);
}

namespace GameCore::Exports {

static void* s_hHeap = reinterpret_cast<void*>(-1);
static eastl::vector<Context*> ms_vInstances;

// Windows XP2 RVA 0x58fbc0
void* Context::Allocate(size_t bytes) {
    if (s_hHeap == reinterpret_cast<void*>(-1)) {
        s_hHeap = HeapCreate(0, 0, 0);
        unsigned long lowFragmentation = 2;
        HeapSetInformation(s_hHeap, 0, &lowFragmentation, sizeof(lowFragmentation));
    }
    return HeapAlloc(s_hHeap, 0, bytes);
}

// Windows XP2 RVA 0x58ff80
void Context::Free(void* p) {
    if (s_hHeap != reinterpret_cast<void*>(-1)) HeapFree(s_hHeap, 0, p);
}

void* Context::operator new(size_t bytes) {
    return Allocate(bytes);
}

void Context::operator delete(void* p) {
    Free(p);
}

// Windows XP2 RVA 0x58fc60
Context* Context::Create() {
    auto* context = new Context();
    ms_vInstances.push_back(context);
    return context;
}

Context::~Context() {
    if (m_pkContext && m_pkContext->IsInitialized()) m_pkContext->Uninitialize();
    delete m_pkContext;
    m_pkContext = nullptr;
}

static void DestroyHeap() {
    if (s_hHeap != reinterpret_cast<void*>(-1)) {
        HeapDestroy(s_hHeap);
        s_hHeap = reinterpret_cast<void*>(-1);
    }
}

// Windows XP2 RVA 0x58fd10
void Context::Destroy(Context* context) {
    if (!context) return;
    for (auto it = ms_vInstances.begin(); it != ms_vInstances.end(); ++it) {
        if (*it != context) continue;
        auto next = it + 1;
        if (next < ms_vInstances.end())
            eastl::copy(next, ms_vInstances.end(), it);
        ms_vInstances.pop_back();
        break;
    }
    delete context;
    if (!ms_vInstances.size()) DestroyHeap();
}

// Windows XP2 RVA 0x58fe00
void Context::DestroyAll() {
    while (ms_vInstances.size()) Destroy(ms_vInstances.front());
    DestroyHeap();
}

} // namespace GameCore::Exports
