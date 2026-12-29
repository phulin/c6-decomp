#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

struct Input final : Serialization::IStream {
    std::vector<uint> words;
    size_t cursor = 0;
    bool pending = false;
    Input(std::initializer_list<uint> data) : words(data) {}
    bool IsOpen() const override { return true; }
    size_t GetSize() const override { return words.size() * sizeof(uint); }
    size_t GetOffset() const override { return cursor * sizeof(uint); }
    void SetOffset(size_t value) override { cursor = value / sizeof(uint); }
    void Read(const ReadRequest&, Platform::Allocator&, bool) override { std::abort(); }
    void Read(const ReadRequest&, Platform::MemoryBuffer&, bool) override { std::abort(); }
    void Read(const ReadRequest& request, void* dest, size_t count) override {
        assert(!pending && count == sizeof(uint) && request.m_uiSize == count);
        assert(request.m_uiAlignment == 16 && request.m_uiStart == UINT32_MAX);
        std::memcpy(dest, &words.at(cursor++), count);
        pending = true;
    }
    void Block() override {
        assert(pending);
        pending = false;
    }
    void Recieve(unsigned int) override { std::abort(); }
    unsigned int OutstandingRequests() override { return pending ? 1 : 0; }
};

} // namespace
