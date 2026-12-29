#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Bitfield.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/StringStreams.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

#include <cassert>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

struct Output final : Serialization::OStream {
    std::vector<uchar> bytes;
    std::vector<size_t> writes;
    bool IsOpen() const override { return true; }
    size_t GetOffset() const override { return bytes.size(); }
    void SetOffset(size_t) override { std::abort(); }
    int Write(const void* data, size_t size) override {
        writes.push_back(size);
        const auto* first = static_cast<const uchar*>(data);
        bytes.insert(bytes.end(), first, first + size);
        return 1;
    }
    int Write(const Platform::MemoryBuffer&) override { std::abort(); }
};

struct Input final : Serialization::IStream {
    explicit Input(const Output& output) : bytes(output.bytes) {}
    const std::vector<uchar>& bytes;
    size_t cursor = 0;
    std::vector<size_t> reads;
    unsigned blocks = 0;
    bool pending = false;
    bool IsOpen() const override { return true; }
    size_t GetSize() const override { return bytes.size(); }
    size_t GetOffset() const override { return cursor; }
    void SetOffset(size_t) override { std::abort(); }
    void Read(const ReadRequest&, Platform::Allocator&, bool) override { std::abort(); }
    void Read(const ReadRequest&, Platform::MemoryBuffer&, bool) override { std::abort(); }
    void Read(const ReadRequest& request, void* data, size_t size) override {
        assert(!pending && size && cursor + size <= bytes.size());
        assert(request.m_uiSize == size && request.m_uiAlignment == 16);
        assert(request.m_uiStart == UINT32_MAX);
        std::memcpy(data, bytes.data() + cursor, size);
        cursor += size;
        reads.push_back(size);
        pending = true;
    }
    void Block() override {
        pending = false;
        ++blocks;
    }
    void Recieve(unsigned int) override { std::abort(); }
    unsigned int OutstandingRequests() override { return pending ? 1 : 0; }
};

template<class T>
void Check(T first, T second, T third) {
    const T values[]{first, second, third};
    Output out;
    assert(Serialization::WriteArray(out, values, 3));
    assert(out.bytes.size() == sizeof(uint32) + sizeof(values));
    assert(std::memcmp(out.bytes.data() + sizeof(uint32), values, sizeof(values)) == 0);
    assert(Serialization::WriteArray(out, values, 0));
    assert((out.writes == std::vector<size_t>{sizeof(uint32), sizeof(values), sizeof(uint32)}));

    for (size_t capacity : {0u, 2u, 3u, 4u}) {
        Input in(out);
        T result[]{third, first, first, first};
        assert(Serialization::ReadArray(in, result, capacity) == 3);
        const size_t kept = capacity < 3 ? capacity : 3;
        for (size_t i = 0; i < kept; ++i) assert(result[i] == values[i]);
        assert(result[kept] == (kept ? first : third));
        std::vector<size_t> expected{sizeof(uint32)};
        if (kept) expected.push_back(kept * sizeof(T));
        expected.insert(expected.end(), (3 - kept) * sizeof(T), 1);
        assert(in.reads == expected && in.blocks == expected.size() + 1);
        assert(Serialization::ReadArray(in, result, capacity) == 0);
        assert(in.GetOffset() == in.GetSize() && !in.pending);
    }
}

template<String::Encoding E>
void CheckStrings() {
    using Text = String::BasicT<Platform::StaticHeapAllocator<5, 0>, E>;
    for (unsigned size : {0u, 1u, 2048u, 2049u}) {
        const std::string bytes(size, 'x');
        Text original(bytes.c_str());
        Output out;
        out << original;
        assert((out.writes == std::vector<size_t>{sizeof(unsigned), size}));
        assert(out.bytes.size() == sizeof(unsigned) + size);
        assert(std::memcmp(out.bytes.data(), &size, sizeof(size)) == 0);
        assert(std::memcmp(out.bytes.data() + sizeof(size), bytes.data(), size) == 0);

        Text result("previous");
        Input in(out);
        in >> result;
        assert(in.GetOffset() == in.GetSize() && !in.pending);
        // XP2 skips the assignment when the encoded length is zero.
        assert(std::strcmp(result.c_str(), size ? bytes.c_str() : "previous") == 0);
    }
}

void CheckSequences() {
    using Entry = eastl::pair<int, int>;
    const eastl::vector<Entry> original{{2, -7}, {11, 19}};
    Output out;
    out << original;
    const int expected[]{2, 2, -7, 11, 19};
    assert(out.bytes.size() == sizeof(expected));
    assert(std::memcmp(out.bytes.data(), expected, sizeof(expected)) == 0);
    out << eastl::vector<Entry>{};

    Input in(out);
    eastl::vector<Entry> result{{3, 4}};
    in >> result;
    assert(result == original);
    in >> result;
    assert(result.empty() && in.GetOffset() == in.GetSize());
}

void CheckRecycledIDs() {
    RecycledIDContainer<unsigned, 8, 16> slots;
    slots.Reserve(8);
    slots.AddAt(4);
    unsigned* object;
    assert(slots.Add(&object) == 0x10000);
    *object = 37;
    slots.Remove(4);
    Output out;
    out << slots;
    const unsigned expected[]{
        0x10001, 16, 8, 1, 0, 37, 0x10000, 7, 4, 7, 4, 1, 2, 3, 5, 6, 7
    };
    assert(out.bytes.size() == sizeof(expected));
    assert(std::memcmp(out.bytes.data(), expected, sizeof(expected)) == 0);

    RecycledIDContainer<unsigned, 8, 16> loaded;
    loaded.Reserve(16);
    Input in(out);
    in >> loaded;
    assert(in.GetOffset() == in.GetSize() && loaded.Capacity() == 8);
    assert(loaded.Size() == 1 && *loaded.Find(0) == 37);
    assert(loaded.Add(nullptr) == 0x20004 && loaded.Add(nullptr) == 0x30001);

    Output unversioned;
    unversioned << 1u << 2 << 41u;
    Input original(unversioned);
    RecycledIDContainer<unsigned, 8, 16> older;
    original >> older;
    assert(original.GetOffset() == original.GetSize() && *older.Find(2) == 41);

    Output versioned;
    versioned << 0x10000u << 16u << 0u << 0x30000u;
    Input intermediate(versioned);
    RecycledIDContainer<unsigned, 8, 16> empty;
    intermediate >> empty;
    assert(intermediate.GetOffset() == intermediate.GetSize());
    assert(empty.Add(nullptr) == 0x40000);
}

void CheckBitfield() {
    Serialization::Bitfield<24> flags;
    for (unsigned i = 0; i < 17; ++i) flags.Add(i == 0 || i == 7 || i == 16);
    Output saved;
    flags.Write(saved);
    assert((saved.bytes == std::vector<uchar>{0x81, 0, 1}));

    Input input(saved);
    flags.Read(input, 17);
    for (unsigned i = 0; i < 17; ++i)
        assert(flags.GetNext() == (i == 0 || i == 7 || i == 16));

    Input older(saved);
    flags.Read(older, 8);
    assert(older.GetOffset() == 1);
    for (unsigned i = 0; i < 24; ++i)
        assert(flags.GetNext() == (i == 0 || i == 7));

    Serialization::Bitfield<9> shortFlags;
    Input newer(saved);
    shortFlags.Read(newer, 17);
    assert(newer.GetOffset() == 3);
    Output truncated;
    shortFlags.Write(truncated);
    assert((truncated.bytes == std::vector<uchar>{0x81, 0}));
}

} // namespace

int main() {
    CheckStrings<String::ASCII>();
    CheckStrings<String::UTF8>();
    CheckSequences();
    CheckRecycledIDs();
    CheckBitfield();
    Check<uint32>(0xfedcba98u, 1, 0);
    Check<int32>(-9, 7, -11);
    Check<uint16>(65535, 21, 33000);
    Check<int16>(-1, -30000, 8);
    Check<bool>(true, false, false);
}
