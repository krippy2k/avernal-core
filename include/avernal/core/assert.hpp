#pragma once

#include <source_location>
#include <string_view>
#include <utility>

namespace avernal {

inline constexpr bool asserts_enabled =
#if defined(NDEBUG)
    false;
#else
    true;
#endif

[[noreturn]] void panic(
    std::string_view message,
    std::source_location location = std::source_location::current());

namespace detail {

inline void consteval_assertion_failed() noexcept {}

}  // namespace detail

constexpr void check(
    bool condition,
    std::string_view message = {},
    std::source_location location = std::source_location::current()) {
    if (condition) {
        return;
    }

    if consteval {
        detail::consteval_assertion_failed();
    } else {
        panic(message.empty() ? "assertion failed" : message, location);
    }
}

[[noreturn]] constexpr void unreachable(
    std::string_view message = {},
    std::source_location location = std::source_location::current()) {
    if consteval {
        detail::consteval_assertion_failed();
    } else {
        if constexpr (asserts_enabled) {
            panic(message.empty() ? "unreachable code" : message, location);
        }
    }
    std::unreachable();
}

}  // namespace avernal

#if defined(NDEBUG)
#define AV_ASSERT(expr) [[assume(static_cast<bool>(expr))]]
#else
#define AV_ASSERT(expr) ::avernal::check(static_cast<bool>(expr), #expr)
#endif

#define AV_ENSURE(expr) ::avernal::check(static_cast<bool>(expr), #expr)
#define AV_UNREACHABLE(...) ::avernal::unreachable(__VA_ARGS__)
