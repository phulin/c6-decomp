#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include <cassert>
#include <malloc.h>

namespace {
class TestAllocator : public Platform::Allocator {
public:
    unsigned live = 0;
    bool fail = false;

    void* Allocate(size_t size, size_t alignment) override {
        if (fail) return nullptr;
        ++live;
        return _aligned_malloc(size, alignment);
    }
    void Free(void* bytes) override {
        if (bytes) --live;
        _aligned_free(bytes);
    }
};

unsigned callbacks;
size_t lastRead;
void received(Platform::MemoryBuffer& buffer) {
    ++callbacks;
    lastRead = buffer.GetOffset();
}
}

static void checkClear() {
    alignas(16) unsigned char data[576];
    for (size_t start = 16; start < 32; ++start) {
        for (size_t size = 0; size <= 528; ++size) {
            std::memset(data, 0xa5, sizeof(data));
            Platform::memclear_local(data + start, size);
            for (size_t i = 0; i < sizeof(data); ++i)
                assert(data[i] == (i >= start && i < start + size ? 0 : 0xa5));
        }
    }
}

int main() {
    checkClear();
    TestAllocator alloc;
    {
        Platform::MemoryBuffer bytes(&alloc, 2);
        bytes.Append("ab", 2);
        bytes.AppendZeros(1);
        assert(bytes.GetOffset() == 2);
        assert(bytes.GrowToFit(8));
        bytes.AppendZeros(2);
        assert(bytes.GetOffset() == 4 && !std::memcmp(bytes.GetBytes(), "ab\0", 4));

        auto* before = bytes.GetBytes();
        alloc.fail = true;
        assert(!bytes.GrowToFit(16) && !bytes.GrowToFit(16, 32));
        assert(bytes.GetBytes() == before && bytes.GetOffset() == 4);
        alloc.fail = false;
        assert(bytes.GrowToFit(16, 32));
        assert(reinterpret_cast<uintptr_t>(bytes.GetBytes()) % 32 == 0);
        assert(bytes.GetOffset() == 4 && !std::memcmp(bytes.GetBytes(), "ab\0", 4));

        Serialization::MemoryOStream out(alloc, 1);
        assert(out.IsOpen() && out.Write(bytes) == 0);
        out.SetOffset(2);
        assert(out.Write("cdef", 4) == 0);
        assert(out.GetOffset() == 6 && !std::memcmp(out.GetBytes(), "abcdef", 6));
        alloc.fail = true;
        assert(out.Write("ghi", 3) != 0 && out.GetOffset() == 6);
        alloc.fail = false;

        Serialization::MemoryIStream in;
        assert(!in.IsOpen());
        in.Open(out.GetBytes(), out.GetOffset());
        assert(in.IsOpen() && in.GetSize() == 6);
        Serialization::IStream::ReadRequest request(4, 0);
        request.m_Callback.bind(received);
        Platform::MemoryBuffer view;
        in.Read(request, view, false);
        assert(view.GetBytes() == out.GetBytes() && lastRead == 4);

        char copy[4] = {};
        in.Read(request, copy, sizeof(copy));
        assert(lastRead == 2 && !std::strcmp(copy, "ef"));
        assert(in.GetOffset() == 6);
        in.Read(request, alloc, true);
        assert(callbacks == 3 && lastRead == 0);

        request.m_uiStart = 1;
        request.m_uiAlignment = 32;
        Platform::MemoryBuffer aligned(&alloc, 0);
        in.Read(request, aligned, false);
        assert(lastRead == 4 && in.GetOffset() == 6);
        assert(aligned.GetBytes() != out.GetBytes() + 1);
        assert(reinterpret_cast<uintptr_t>(aligned.GetBytes()) % 32 == 0);
        assert(!std::memcmp(aligned.GetBytes(), "bcde", 4));
        bytes.Init(&alloc, 16);
        assert(bytes.GetOffset() == 0 && bytes.m_nCapacity == 16);
    }
    assert(alloc.live == 0);
}
