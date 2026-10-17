#pragma once

#include <new>
#include <type_traits>

#include <error.h>


template <typename T>
class Singleton {
    Singleton(const Singleton&) = delete;
    Singleton(Singleton&&) = delete;

    Singleton& operator=(const Singleton&) = delete;
    Singleton& operator=(Singleton&&) = delete;

    static bool IsInited()
    {
        return isInited;
    }

protected:
    Singleton() = default;
    ~Singleton() = default;

    template <typename ARGS...>
    static void New(ARGS... args)
    {
        SANITY_CHECK(!IsInited);
        new (&storage) T(std::forward<ARGS>(args)...);
        isInited = true;
    }

    static void Delete()
    {
        Instance().~T();
        isInited = false;
    }

    static T& Instance()
    {
        SANITY_CHECK(IsInited());
        return *std::launder(reinterpret_cast<T*>(&storage));
    }

private:
    inline static bool isInited = false;
    static std::byte storage[];
};

template <typename T>
alignas(T) std::byte Singleton<T>::storage[sizeof(T)];
