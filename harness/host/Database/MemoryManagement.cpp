#include <sqlite3.h>

#include "Database/Database.hpp"
#include "Platform/Memory.hpp"

namespace Platform {
void* Realloc(void* data, std::size_t bytes, const char* file, int line, int pool, int tag);
std::size_t MemSize(void* data);
} // namespace Platform

namespace Database::MemoryManagement {

constexpr char File[] = "../../Public/Mac/../../../CivTech/Libs/Database/../../../CivTech/Libs/Database/source/Database_Memory.cpp";

DefaultAllocator _DefaultAllocator;
static IDatabaseMemoryAllocator* ms_pAllocator;
static void (*ms_pRelease)(void*);

// Linux Civ6 VA 0x395cfe4
int DummyInitialize(void*) { return SQLITE_OK; }

// Linux Civ6 VA 0x395cfe7
void DummyShutdown(void*) {}

// Linux Civ6 VA 0x395cfe8
void Initialize(IDatabaseMemoryAllocator* allocator, void (*release)(void*)) {
    static const sqlite3_mem_methods methods = {Allocate, Free, Reallocate, Size, Roundup, DummyInitialize, DummyShutdown, nullptr};
    if (!allocator) {
        allocator = &_DefaultAllocator;
        release = [](void*) {};
    }
    ms_pAllocator = allocator;
    ms_pRelease = release;
    sqlite3_config(SQLITE_CONFIG_MALLOC, &methods);
}

// Linux Civ6 VA 0x395d01f
void* Allocate(int bytes) { return ms_pAllocator->Allocate(bytes); }

// Linux Civ6 VA 0x395d033
void Free(void* data) { ms_pAllocator->Free(data); }

// Linux Civ6 VA 0x395d049
void* Reallocate(void* data, int bytes) { return ms_pAllocator->Reallocate(data, bytes); }

// Linux Civ6 VA 0x395d065
int Size(void* data) { return ms_pAllocator->GetSize(data); }

// Linux Civ6 VA 0x395d07b
int Roundup(int bytes) { return ms_pAllocator->RoundUp(bytes); }

// Linux Civ6 VA 0x395d08f
void Shutdown() {
    if (!ms_pAllocator) return;
    if (ms_pRelease) ms_pRelease(ms_pAllocator);
    else delete ms_pAllocator;
    ms_pAllocator = nullptr;
    ms_pRelease = nullptr;
}

// Linux Civ6 VA 0x395d0c4
void* DefaultAllocator::Allocate(int bytes) { return Platform::Malloc(bytes, File, 0x76, 54, 0); }

// Linux Civ6 VA 0x395d0e0
void* DefaultAllocator::Reallocate(void* data, int bytes) { return Platform::Realloc(data, bytes, File, 0x7b, 54, 0); }

// Linux Civ6 VA 0x395d104
void DefaultAllocator::Free(void* data) { Platform::Free(data); }

// Linux Civ6 VA 0x395d10c
int DefaultAllocator::GetSize(void* data) { return Platform::MemSize(data); }

// Linux Civ6 VA 0x395d114
int DefaultAllocator::RoundUp(int bytes) { return bytes; }

} // namespace Database::MemoryManagement
