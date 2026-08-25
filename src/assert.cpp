#include <avernal/core/assert.hpp>

#include <cstdio>
#include <cstdlib>
#include <print>
#include <source_location>
#include <string_view>

static_assert([] {
    avernal::check(true);
    return true;
}());

namespace avernal {

[[noreturn]] void panic(std::string_view message, std::source_location location) {
    if (message.empty()) {
        std::println(stderr, "panic at {}:{} in {}", location.file_name(), location.line(),
            location.function_name());
    } else {
        std::println(stderr, "panic: {}", message);
        std::println(stderr, "  at {}:{} in {}", location.file_name(), location.line(),
            location.function_name());
    }

#if defined(_MSC_VER)
    __debugbreak();
#elif defined(__clang__) || defined(__GNUC__)
    __builtin_debugtrap();
#endif
    std::abort();
}

}  // namespace avernal
