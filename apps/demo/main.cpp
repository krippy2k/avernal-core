#include <avernal/core/assert.hpp>
#include <avernal/core/id.hpp>

#include <print>

struct EntityTag {};
struct AssetTag {};

using EntityId = avernal::Id<EntityTag>;
using AssetId = avernal::Id<AssetTag>;

int main() {
    constexpr EntityId none;
    constexpr EntityId player{1};
    constexpr EntityId enemy{2};
    constexpr AssetId texture{1};

    static_assert(!none.is_valid());
    static_assert(player);
    static_assert(player != enemy);
    static_assert(player < enemy);

    AV_ASSERT(player);
    AV_ENSURE(texture);

    std::println("player  = {}", player.value());
    std::println("enemy   = {}", enemy.value());
    std::println("texture = {}", texture.value());
    return 0;
}
