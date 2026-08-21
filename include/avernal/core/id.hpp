#pragma once

#include <compare>
#include <concepts>
#include <cstdint>
#include <functional>

namespace avernal {

template<typename Tag, typename T = std::uint32_t>
    requires std::unsigned_integral<T>
class Id {
public:
    using tag_type = Tag;
    using value_type = T;

    constexpr Id() noexcept = default;
    constexpr explicit Id(T value) noexcept : value_(value) {}

    [[nodiscard]] static constexpr Id invalid() noexcept { return Id{}; }

    [[nodiscard]] constexpr T value() const noexcept { return value_; }
    [[nodiscard]] constexpr bool is_valid() const noexcept { return value_ != T{}; }
    [[nodiscard]] constexpr explicit operator bool() const noexcept { return is_valid(); }

    [[nodiscard]] constexpr auto operator<=>(const Id&) const noexcept = default;
    [[nodiscard]] constexpr bool operator==(const Id&) const noexcept = default;

private:
    T value_{};
};

}  // namespace avernal

template<typename Tag, typename T>
struct std::hash<avernal::Id<Tag, T>> {
    [[nodiscard]] constexpr std::size_t operator()(const avernal::Id<Tag, T>& id) const noexcept {
        return std::hash<T>{}(id.value());
    }
};
