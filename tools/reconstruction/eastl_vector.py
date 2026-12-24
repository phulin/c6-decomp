"""Adapt the pinned EASTL headers to the vector helpers emitted in XP2."""


def _replace(header, replacements):
    original = text = header.read_text()
    for before, after in replacements:
        if text.count(after) == 1:
            continue
        if text.count(before) != 1:
            raise ValueError(f"Unexpected EASTL {header.name} fragment: {before!r}")
        text = text.replace(before, after)
    if text != original:
        header.write_text(text)


def _allocation(root):
    # allocate_memory (0x1fcf210) and deallocate_memory (0x1fd11e0) both
    # dispatch to the aligned overload above eight bytes. The open-source
    # DLL allocator already saves the original pointer for both paths.
    _replace(root / "internal/config.h", [
        ("#define EASTL_ALLOCATOR_MIN_ALIGNMENT (EA_PLATFORM_PTR_SIZE * 2)",
         "#define EASTL_ALLOCATOR_MIN_ALIGNMENT EA_PLATFORM_PTR_SIZE"),
    ])
    _replace(root / "allocator.h", [
        ("void  deallocate(void* p, size_t n);", """void  deallocate(void* p, size_t n);
        void  deallocate(void* p, size_t n, size_t, size_t) { deallocate(p, n); }"""),
        ("void  deallocate(void*, size_t)                 { }", """void  deallocate(void*, size_t)                 { }
        void  deallocate(void*, size_t, size_t, size_t) { }"""),
        ("void* allocate_memory(Allocator& a, size_t n, size_t alignment, size_t alignmentOffset);",
         """void* allocate_memory(Allocator& a, size_t n, size_t alignment, size_t alignmentOffset);

    template <typename Allocator>
    inline void deallocate_memory(Allocator& a, void* p, size_t n, size_t alignment, size_t offset)
    {
        if (alignment <= EASTL_ALLOCATOR_MIN_ALIGNMENT)
            a.deallocate(p, n);
        else
            a.deallocate(p, n, alignment, offset);
    }"""),
    ])
    # Both fixed-vector paths (0x2a82360, 0x2a82370) exclude the local
    # buffer and call the two-argument overflow allocator.
    _replace(root / "internal/fixed_pool.h", [
        (signature, "void deallocate(void* p, size_t n, size_t, size_t) { deallocate(p, n); }\n\t\t" + signature)
        for signature in ("void deallocate(void* p, size_t n)", "void deallocate(void* /*p*/, size_t /*n*/)")
    ])
    _replace(root / "vector.h", [
        (f"EASTLFree(mAllocator, {args});",
         f"deallocate_memory(mAllocator, {args}, EASTL_ALIGN_OF(T), 0);")
        for args in ("mpBegin, (mpCapacity - mpBegin) * sizeof(T)", "p, n * sizeof(T)")
    ])


# 0x29fb410 -> 0x29fb4f0 -> 0x29fb500 -> 0x29fb510. XP2 uses memmove
# for scalar pointers (int at 0x2045590), but moves even trivially
# copyable class elements individually. 0x264e570 calls move assignment.
_MOVE_BACKWARD = """template<bool CanMemmove, class Category>
    struct move_backward_impl
    {
        template<class Input, class Output>
        static Output do_move(Input first, Input last, Output dest)
        {
            while (first != last)
                *--dest = EASTL_MOVE_INLINE(*--last);
            return dest;
        }
    };

    template<>
    struct move_backward_impl<true, std::random_access_iterator_tag>
    {
        template<class T>
        static T* do_move(const T* first, const T* last, T* dest)
        {
            dest -= last - first;
            memmove(dest, first, (last - first) * sizeof(T));
            return dest;
        }
    };

    template<class Input, class Output>
    inline Output move_backward_chooser(Input first, Input last, Output dest)
    {
        using T = typename iterator_traits<Input>::value_type;
        using U = typename iterator_traits<Output>::value_type;
        using Category = typename std::iterator_traits<Input>::iterator_category;
        constexpr bool canMemmove = is_pointer<Input>::value && is_pointer<Output>::value &&
                                    is_same<T, U>::value && is_scalar<T>::value;
        return move_backward_impl<canMemmove, Category>::do_move(first, last, dest);
    }

    template<bool InputWrapped, bool OutputWrapped>
    struct move_backward_generic_iterator
    {
        template<class Input, class Output>
        static Output do_move(Input first, Input last, Output dest)
        {
            if constexpr (InputWrapped || OutputWrapped)
                return Output(eastl::move_backward_chooser(eastl::unwrap_generic_iterator(first),
                    eastl::unwrap_generic_iterator(last), eastl::unwrap_generic_iterator(dest)));
            else
                return eastl::move_backward_chooser(first, last, dest);
        }
    };

    """


# 0x29fb460 wraps all three pointers. Even the int specialization
# (0x203f650) uses the element loop. 0x26ad239 invokes String(String&&).
_MOVE_START = """template<bool Trivial, class Category>
        struct uninitialized_move_impl
        {
            template<class Input, class Output>
            static Output do_move_start(Input first, Input last, Output dest)
            {
                using T = typename iterator_traits<Output>::value_type;
                for (; first != last; ++first, ++dest)
                    ::new((void*)&*dest) T(EASTL_MOVE_INLINE(*first));
                return dest;
            }
        };

        template<class Input, class Output>
        inline Output uninitialized_move_start(Input first, Input last, Output dest)
        {
            using Category = typename std::iterator_traits<typename Input::iterator_type>::iterator_category;
            constexpr bool trivial = is_pointer<Input>::value && is_pointer<Output>::value &&
                                     is_scalar<typename iterator_traits<Input>::value_type>::value;
            return uninitialized_move_impl<trivial, Category>::do_move_start(first, last, dest);
        }

        template<class First, class Last, class Result>
        inline Result uninitialized_move_ptr(First first, Last last, Result dest)
        {
            const generic_iterator<Result, void> i(eastl::uninitialized_move_start(
                generic_iterator<First, void>(first), generic_iterator<Last, void>(last),
                generic_iterator<Result, void>(dest)));
            return i.base();
        }
"""


def _moves(root):
    # Use libc++'s pointer category just for the XP2 move dispatch.
    _replace(root / "algorithm.h", [
        ("#include <EASTL/internal/generic_iterator.h>", "#include <EASTL/internal/generic_iterator.h>\n#include <iterator>"),
        ("/// move_backward\n", _MOVE_BACKWARD + "/// move_backward\n"),
        ("return eastl::move_and_copy_backward_unwrapper<true>(eastl::unwrap_iterator(first), "
         "eastl::unwrap_iterator(last), resultEnd);",
         """return move_backward_generic_iterator<is_generic_iterator<BidirectionalIterator1>::value,
            is_generic_iterator<BidirectionalIterator2>::value>::do_move(first, last, resultEnd);"""),
    ])
    # Retain the upstream exception-enabled implementation with its rollback.
    implementation = ("namespace Internal\n\t\t{\n\t\t\ttemplate <typename InputIterator, typename ForwardIterator>"
                      "\n\t\t\tinline ForwardIterator uninitialized_move_impl")
    _replace(root / "memory.h", [
        ("#if EASTL_MOVE_SEMANTICS_ENABLED\n\t\t" + implementation,
         "#if EASTL_MOVE_SEMANTICS_ENABLED && !EASTL_EXCEPTIONS_ENABLED\n\t\t" + _MOVE_START +
         "\t#elif EASTL_MOVE_SEMANTICS_ENABLED\n\t\t" + implementation),
    ])


def _insertion(header):
    # The nonlocal destructor (0x2036d00) calls DoDestroyValues. The
    # forward loop at 0x2168410 disappears for trivial local elements.
    _replace(header, [
        ("void DoClearCapacity();", """void DoClearCapacity();

        void DoDestroyValues(iterator first, iterator last)
        {
            for (; first < last; ++first)
                first->~value_type();
        }"""),
        ("// Call destructor for the values. Parent class will free the memory.\n\t\teastl::destruct(mpBegin, mpEnd);",
         "// Call destructor for the values. Parent class will free the memory.\n\t\tDoDestroyValues(mpBegin, mpEnd);"),
    ])
    # Both typed overloads (0x2045450, 0x26acf40) move the prefix before
    # constructing the inserted value, then move the suffix and destroy
    # the old range. For nontrivial moves retain EASTL's construction
    # order instead: value can refer to an element in the prefix and
    # moving it first can invalidate the argument (e.g. vector<vector<int>>).
    # Keep the separate variadic and exception paths.
    original = text = header.read_text()
    for signature, value in (("value_type&& value", "EASTL_MOVE_INLINE(value)"), ("const value_type& value", "value")):
        start = text.index(f"void vector<T, Allocator>::DoInsertValue(iterator position, {signature})")
        end = text.index("DoFree(mpBegin,", start)
        body = text[start:end]
        if "DoDestroyValues(mpBegin, mpEnd);" in body:
            continue
        body = body.replace("eastl::move(*(mpEnd - 1))", "EASTL_MOVE_INLINE(*(mpEnd - 1))")
        body = body.replace("eastl::move(*pValue)", "EASTL_MOVE_INLINE(*pValue)")
        branch = body.index("#else", body.index("#if EASTL_EXCEPTIONS_ENABLED"))
        if body[branch:].count("uninitialized_move_ptr_if_noexcept(") != 2:
            raise ValueError("Unexpected EASTL vector insertion growth")
        indent = body[body.rindex("\n", 0, branch) + 1:branch]
        body = body[:branch] + f"""#else
{indent}    if constexpr (!eastl::is_trivially_move_constructible<value_type>::value)
{indent}        ::new((void*)(pNewData + nPosSize)) value_type({value});
{indent}    pointer pNewEnd = eastl::uninitialized_move_ptr(mpBegin, destPosition, pNewData);
{indent}    if constexpr (eastl::is_trivially_move_constructible<value_type>::value)
{indent}        ::new((void*)pNewEnd) value_type({value});
{indent}    pNewEnd = eastl::uninitialized_move_ptr(destPosition, mpEnd, ++pNewEnd);
{indent}#endif

{indent}DoDestroyValues(mpBegin, mpEnd);
{indent}"""
        text = text[:start] + body + text[end:]
    if text != original:
        header.write_text(text)


def _fixed_push_back(root):
    # XP2 calls vector::push_back directly for fixed vectors with overflow
    # (0x2a75543, 0x28e5d70). Keep the non-growing case from instantiating
    # DoInsertValue, which would require even non-growing T to be assignable.
    header = root / "fixed_vector.h"
    text = header.read_text()
    if "using base_type::push_back;" not in text:
        start = text.index("void      push_back(const value_type& value);")
        end = text.index("// OverflowAllocator", start)
        text = text[:start] + "using base_type::push_back;\n\t\treference push_back();\n\n\t\t" + text[end:]
        start = text.index("void      DoPushBack(true_type, const value_type& value);")
        end = text.index("reference DoPushBack(false_type);", start)
        text = text[:start] + text[end:]
        template = "template <typename T, size_t nodeCount, bool bEnableOverflow, typename OverflowAllocator>"
        for signature, following in (("::push_back(const value_type& value)", "::push_back()"),
                                     ("::push_back(value_type&& value)", "::get_overflow_allocator() const")):
            start = text.rindex(template, 0, text.index(signature))
            if "&&" in signature:
                start = text.rindex("#if EASTL_MOVE_SEMANTICS_ENABLED", 0, start)
            end = text.rindex(template, 0, text.index(following, start))
            text = text[:start] + text[end:]
        header.write_text(text)
    _replace(header, [
        ("/// fixed_vector\n", """template<size_t Size, size_t Count, size_t Alignment, size_t Offset, class Allocator>
    struct vector_can_grow<fixed_vector_allocator<Size, Count, Alignment, Offset, false, Allocator>> : false_type {};

    /// fixed_vector
"""),
    ])
    _replace(root / "vector.h", [
        ("template <typename T, typename Allocator>\n\tinline void vector<T, Allocator>::push_back(const value_type& value)",
         """template<class Allocator>
    struct vector_can_grow : true_type {};

    template <typename T, typename Allocator>
    inline void vector<T, Allocator>::push_back(const value_type& value)"""),
        ("else\n\t\t\tDoInsertValue(mpEnd, value);",
         """else if constexpr (vector_can_grow<Allocator>::value)
            DoInsertValue(mpEnd, value);
        else
            EASTL_FAIL_MSG("fixed_vector capacity exceeded");"""),
        ("::new((void*)mpEnd++) value_type(eastl::move(value));\n\t\t\telse\n\t\t\t\tDoInsertValue(mpEnd, eastl::move(value));",
         """::new((void*)mpEnd++) value_type(EASTL_MOVE_INLINE(value));
            else if constexpr (vector_can_grow<Allocator>::value)
                DoInsertValue(mpEnd, EASTL_MOVE_INLINE(value));
            else
                EASTL_FAIL_MSG("fixed_vector capacity exceeded");"""),
    ])


def xp2_vector_helpers(include):
    root = include / "EASTL"
    _allocation(root)
    _moves(root)
    _insertion(root / "vector.h")
    _fixed_push_back(root)
